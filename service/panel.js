'use strict';
/*
 * The settings panel, a page at a time, as lines of fields split by "|":
 *
 *   page|title
 *   item|page, choice, switch, number, text, do or info|id|title|value shown|value|min|max|1 where it can't be changed now|description
 *   opt|value|label, for the choice above it
 *
 * and set(), which takes { id, value } back. The TV's own settings are tv.js.
 */
const luna = require('./luna');
const apps = require('./apps');
const sources = require('./sources');
const store = require('./store');
const scene = require('./scene');
const shows = require('./shows');
const weather = require('./weather');
const saver = require('./saver');
const tv = require('./tv');

const line = scene.line;
const POWER = 'com.webos.service.tvpower/power/', SLEEP = 'com.webos.service.tvReservationAgent/timer/sleep/';
const ICONS = [['auto', 'Automatic'], ['console', 'Games console'], ['handheld', 'Handheld console'], ['stream', 'Streaming box'], ['tv', 'TV box'], ['pc', 'Computer'], ['audio', 'Sound system'], ['disc', 'Disc player'], ['plug', 'HDMI plug']];
const LG = { lg: 'com.palm.app.settings', channels: 'com.webos.app.channelsetting', remote: 'com.webos.app.remotesetting', guide: 'com.webos.app.tvuserguide' };
const OK = { ok: true }, no = (error) => ({ ok: false, error });

const link = (id, title, desc) => line(['item', 'page', id, title, '', '', '', '', '', desc]);
const action = (id, title, desc) => line(['item', 'do', id, title, '', '', '', '', '', desc]);
const toggle = (id, title, on, desc, off) => line(['item', 'switch', id, title, '', on ? 'on' : 'off', '', '', off ? 1 : '', desc]);
const input = (id, title, value, shown, desc) => line(['item', 'text', id, title, shown, value, '', '', '', desc]);
const info = (title, value) => line(['item', 'info', '', title, value, '', '', '', '', '']);
function choice(id, title, value, options, desc, off) {
  const now = options.find((o) => o.value === value);
  return [line(['item', 'choice', id, title, now ? now.label : value, value, '', '', off ? 1 : '', desc])].concat(options.map((o) => line(['opt', o.value, o.label]))).join('\n');
}
const pairs = (list) => list.map((o) => ({ value: o[0], label: o[1] }));
function tvItem(it) {
  if (it.type === 'switch') return toggle(it.id, it.title, it.on, it.desc, it.off);
  if (it.type === 'choice') return choice(it.id, it.title, it.value, it.options, it.desc, it.off);
  return line(['item', 'number', it.id, it.title, it.value, it.value, it.min, it.max, it.off ? 1 : '', it.desc]);
}
const tvPage = (title, name, more) => (cb) => tv.page(name, (items) => cb(title, items.map(tvItem).concat(more || [])));

const st = () => store.get();
const all = () => sources.all(st());
const docked = () => scene.dock(apps.all(), all(), st()).map((d) => d.key);
const dockSwitch = (key, title, now) => toggle('dock:' + key, title, now.indexOf(key) >= 0, 'One switched on goes to the end of the dock');

const PAGES = {
  root: (cb) => cb('Settings', [
    link('picture', 'Picture', 'Picture mode, brightness, colour, motion'), link('sound', 'Sound', 'Sound output, sound mode, Dolby Atmos, equaliser'),
    link('sources', 'Sources', 'Names, icons, what is connected, HDMI settings'), link('power', 'Power and timers', 'Sleep timer, screen off, turn off'),
    link('saver', 'Screen saver', 'LG’s pictures, the galaxy or the TV’s own'), link('home', 'Home screen', 'The dock, the apps shown, the clock and weather'),
    link('access', 'Accessibility and subtitles', 'Audio guidance, high contrast, subtitles'), link('system', 'System', 'Pointer, privacy, network, channels')]),
  picture: tvPage('Picture', 'picture', [link('colour', 'Colour', ''), link('clarity', 'Clarity', ''), link('motion', 'Motion and aspect ratio', '')]),
  colour: tvPage('Colour', 'colour'), clarity: tvPage('Clarity', 'clarity'), motion: tvPage('Motion and aspect ratio', 'motion'),
  sound: tvPage('Sound', 'sound', [link('equaliser', 'Equaliser', ''), link('avsync', 'AV sync', '')]),
  equaliser: tvPage('Equaliser', 'equaliser'), avsync: tvPage('AV sync', 'avsync'), hdmi: tvPage('HDMI settings', 'hdmi'),
  access: tvPage('Accessibility and subtitles', 'access'), privacy: tvPage('Privacy', 'privacy'),
  sources: (cb) => cb('Sources', scene.ordered(all(), st().order.dev).map((d) => link('source:' + d.id, d.name, scene.about(d))).concat([
    toggle('hideUnused', 'Hide unused sources', st().hideUnused, 'Leaves out one with nothing connected'),
    toggle('popup', 'Show Sources when one is connected', st().popup, 'With the new one selected. OK switches to it'),
    link('hdmi', 'HDMI settings', 'Deep Colour, sound format, devices over HDMI')])),
  power: (cb) => luna.call(SLEEP + 'getRemainTime', {}, (r) => {
    const left = Math.ceil((Number(r.sleepTimeSecond) || 0) / 60);
    const near = left ? [10, 30, 60, 90, 120].find((n) => left <= n) || 120 : 0;
    tv.page('timers', (items) => cb('Power and timers', [
      choice('sleep', 'Sleep timer', String(near), [0, 10, 30, 60, 90, 120].map((n) => ({ value: String(n), label: n ? n + ' minutes' : 'Off' })), 'Turns the TV off after a while'),
      action('screenOff', 'Screen off', 'The sound plays on. Any key brings the picture back'), action('powerOff', 'Turn off the TV', '')].concat(items.map(tvItem))));
  }),
  saver: (cb) => cb('Screen saver', [
    choice('saver', 'Screen saver', st().saver.what, pairs(saver.CHOICES), 'LG’s pictures are those its Gallery and No Signal screen show'),
    choice('saverSeconds', 'Each picture stays', String(st().saver.seconds), [15, 30, 60, 300].map((n) => ({ value: String(n), label: n < 60 ? n + ' seconds' : n === 60 ? '1 minute' : n / 60 + ' minutes' })), ''),
    action('saverNow', 'Show it now', '')]),
  home: (cb) => cb('Home screen', [
    link('dock', 'Dock', 'Which apps and sources live in the dock. The rest are in rows below it'), link('apps', 'Apps shown', ''), link('sources', 'Sources', ''),
    link('shows', 'What’s new rows', 'The rows of shows at the bottom, for each app or none'),
    input('place', 'Weather for', st().place ? st().place.name : '', st().place ? st().place.name : 'Not set', 'Press OK to type a town. Left empty, there is no weather'),
    toggle('hour24', '24-hour clock', st().hour24, '')]),
  dock: (cb) => { const now = docked(); cb('Dock', [link('dockSources', 'Sources', 'Any source can be in the dock too')].concat(scene.shownApps(apps.all(), st()).map((a) => dockSwitch(a.id, a.title, now)))); },
  dockSources: (cb) => { const now = docked(); cb('Sources in the dock', all().map((d) => dockSwitch('dev:' + d.id, d.name, now))); },
  apps: (cb) => cb('Apps shown', scene.ordered(apps.all(), st().order.app).map((a) => toggle('app:' + a.id, a.title, st().hidden.app.indexOf(a.id) < 0, ''))),
  shows: (cb) => {
    const on = st().hiddenShows.indexOf('*') < 0;
    cb('What’s new rows', [toggle('shows:*', 'Show these rows', on, 'From TVmaze')].concat(on ? shows.rows(scene.shownApps(apps.all(), st())).map((r) => toggle('shows:' + r.app, r.title, st().hiddenShows.indexOf(r.app) < 0, '')) : []));
  },
  system: tvPage('System', 'pointer', [link('privacy', 'Privacy', 'Ads, tips and what broadcasters are told'), action('open:lg', 'Network, language and LG’s other settings', 'Opens LG’s Settings, for what only it can change'),
    action('open:channels', 'Channel tuning', ''), action('open:remote', 'Remote control setup', ''), action('open:guide', 'User guide', '')])
};
function source(id, cb) {
  const d = all().find((o) => o.id === id);
  if (!d) return cb(null);
  cb(d.name, [input('name:' + id, 'Name', d.name, d.name, 'Press OK to type a name. Left empty, the TV’s own comes back'),
    choice('icon:' + id, 'Icon', st().icons[id] || 'auto', pairs(ICONS), 'Automatic goes by the name'),
    toggle('dev:' + id, 'Show on Home', st().hidden.dev.indexOf(id) < 0, ''), dockSwitch('dev:' + id, 'In the dock', docked()), action('go:' + id, 'Switch to it', '')]
    .concat(d.port ? [info('Port', 'HDMI ' + d.port), info('Device', d.own)] : [], d.always ? [] : info('Picture', !d.plugged ? 'Nothing connected' : d.picture ? 'On' : 'No signal')));
}
// cb(text), or cb(null) where there is no such page.
function page(name, cb) {
  const known = Object.prototype.hasOwnProperty.call(PAGES, name);
  if (!known && name.indexOf('source:')) return cb(null);
  (known ? PAGES[name] : source.bind(null, name.slice(7)))((title, items) => cb(title === null ? null
    : [line(['page', title])].concat(items.length ? items : info('Nothing to change here now', '')).join('\n') + '\n'));
}

const without = (list, v) => list.filter((x) => x !== v);
const flip = (list, v, inIt) => (inIt ? without(list, v).concat(v) : without(list, v));
/*
 * A tile dragged on Home: rest is app:<id> or dev:<id>, to dock:<n> or row:<n>,
 * n its place among those shown there. A row's tiles keep their place in the
 * whole order, which has the hidden ones too.
 */
function move(rest, to) {
  const m = /^(dock|row):(\d{1,3})$/.exec(to), kind = rest.slice(0, 3), id = rest.slice(4), s = st();
  const whole = kind === 'app' ? apps.all() : kind === 'dev' ? all() : [];
  if (!m || !whole.some((it) => it.id === id)) return false;
  const pre = kind === 'dev' ? 'dev:' : '', was = docked(), dock = without(was, pre + id), n = Number(m[2]);
  if (m[1] === 'dock') { dock.splice(n, 0, pre + id); s.dock = dock; return true; }
  const seen = (kind === 'app' ? scene.shownApps(whole, s) : scene.shownSources(whole, s)).map((it) => it.id).filter((i) => i !== id && dock.indexOf(pre + i) < 0);
  const order = without(scene.ordered(whole, s.order[kind]).map((it) => it.id), id);
  order.splice(n < seen.length ? order.indexOf(seen[n]) : seen.length ? order.indexOf(seen[seen.length - 1]) + 1 : order.length, 0, id);
  s.order[kind] = order;
  // A source moved along its own row leaves a dock nobody has chosen as it is.
  if (kind === 'app' || dock.length !== was.length) s.dock = dock;
  return true;
}
const said = (cb) => (r) => cb(r.returnValue ? OK : no(r.errorText || 'The TV refused it'));

function set(id, value, cb) {
  const at = id.indexOf(':'), kind = id.slice(0, at), rest = id.slice(at + 1), on = value === 'on', s = st();
  const known = () => all().some((d) => d.id === rest);
  const keep = (yes) => { if (!yes) return cb(no('Unknown setting')); store.save(); cb(OK); };
  switch (at < 0 ? id : kind) {
    case 'tv': return tv.set(id, value, cb);
    case 'app': s.hidden.app = flip(s.hidden.app, rest, !on); return keep(true);
    case 'dev': s.hidden.dev = flip(s.hidden.dev, rest, !on); return keep(known());
    case 'dock':
      s.dock = flip(docked(), rest, on);
      if (on && rest.indexOf('dev:') === 0) s.hidden.dev = without(s.hidden.dev, rest.slice(4));
      return keep(true);
    case 'shows': s.hiddenShows = flip(s.hiddenShows, rest, !on); return keep(true);
    case 'move': return keep(move(rest, value));
    case 'name':
      if (!known()) return keep(false);
      if (value.trim()) s.names[rest] = value.trim().slice(0, 60); else delete s.names[rest];
      return keep(true);
    case 'icon':
      if (!known() || !ICONS.some((i) => i[0] === value)) return keep(false);
      if (value === 'auto') delete s.icons[rest]; else s.icons[rest] = value;
      return keep(true);
    case 'go': return known() ? sources.open(all().find((d) => d.id === rest), cb) : keep(false);
    case 'open': return Object.prototype.hasOwnProperty.call(LG, rest) ? apps.launch(LG[rest], null, cb) : keep(false);
    case 'hideUnused': case 'popup': case 'hour24': s[id] = on; return keep(true);
    case 'place':
      if (!value.trim()) { s.place = null; return keep(true); }
      return weather.find(value.trim(), (p, err) => { if (!p) return cb(no(err ? 'The TV could not look it up' : 'No such place was found')); s.place = p; keep(true); });
    case 'sleep':
      if (!/^(0|10|30|60|90|120)$/.test(value)) return keep(false);
      return luna.call(SLEEP + 'add', { sleepTimeMinute: value }, said(cb));
    case 'screenOff': return luna.call(POWER + 'turnOffScreen', {}, said(cb));
    case 'powerOff': return luna.call(POWER + 'powerOff', { reason: 'remoteKey' }, said(cb));
    case 'saver':
      if (!saver.CHOICES.some((c) => c[0] === value)) return keep(false);
      return saver.use(Object.assign({}, s.saver, { what: value }), (r) => { if (!r.ok) return cb(r); s.saver.what = value; keep(true); });
    case 'saverSeconds':
      if (!/^(15|30|60|300)$/.test(value)) return keep(false);
      return saver.use(Object.assign({}, s.saver, { seconds: Number(value) }), (r) => { if (!r.ok) return cb(r); s.saver.seconds = Number(value); keep(true); });
    case 'saverNow': return luna.call(POWER + 'turnOnScreenSaver', {}, said(cb));
    default: return keep(false);
  }
}
module.exports = { page, set, move };
