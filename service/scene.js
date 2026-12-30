'use strict';
/*
 * What Home draws, as lines of fields split by "|", so that the app needs no JSON:
 *
 *   clock|12 or 24
 *   weather|31°|Lisbon|Sunny · Feels like 31°|High 31° · Low 19°
 *   hour|16:30|31°|8%
 *   words|how to arrange tiles|Space|Delete|Done
 *   chip|dev|id|name|what it is|its picture|the name cut to fit
 *   row|app, input or show|title
 *   tile|app, dev or settings|id|title|subtitle|picture's address, or icon: and one of the app's own|text
 */
const PER_ROW = 8, TEXT = 170, CHIPS = 4, CHIP_NAME = 18;

const line = (parts) => parts.map((v) => String(v === null || v === undefined ? '' : v).replace(/[|\s]+/g, ' ').trim()).join('|');
const deg = (v) => Math.round(v) + '°';
const isNumber = (v) => typeof v === 'number';
const cut = (s) => (s.length <= TEXT ? s : s.slice(0, TEXT).replace(/\s+\S*$/, '') + '…');

// A list in the owner's order, with what they have not placed after it.
function ordered(list, order) {
  const at = (it) => { const i = order.indexOf(it.id); return i < 0 ? order.length + list.indexOf(it) : i; };
  return list.slice().sort((a, b) => at(a) - at(b));
}
const shownApps = (apps, st) => ordered(apps, st.order.app).filter((a) => st.hidden.app.indexOf(a.id) < 0);
const shownSources = (sources, st) => ordered(sources, st.order.dev).filter((d) => st.hidden.dev.indexOf(d.id) < 0);
/*
 * The dock as [{ key, dev, it }]: the owner's, or the first apps until chosen.
 * An app's key is its id, a source's dev: and its id.
 */
function dock(apps, sources, st) {
  const by = {}, shown = shownApps(apps, st);
  shown.forEach((a) => { by[a.id] = { key: a.id, dev: false, it: a }; });
  shownSources(sources, st).forEach((d) => { by['dev:' + d.id] = { key: 'dev:' + d.id, dev: true, it: d }; });
  return (st.dock || shown.slice(0, PER_ROW).map((a) => a.id)).filter((k) => Object.prototype.hasOwnProperty.call(by, k)).map((k) => by[k]);
}
function about(d) {
  if (d.id === 'airplay') return 'From an iPhone, iPad or Mac';
  if (d.always) return 'Live channels';
  const port = d.port ? 'HDMI ' + d.port : '';
  return [port === d.name ? '' : port, !d.plugged ? 'Nothing connected' : d.picture ? '' : 'No signal'].filter(Boolean).join(' · ');
}
function weatherLines(w, h24) {
  if (!w) return [];
  const range = [isNumber(w.high) && 'High ' + deg(w.high), isNumber(w.low) && 'Low ' + deg(w.low), isNumber(w.rain) && 'Rain ' + w.rain + '%'].filter(Boolean);
  return [line(['weather', deg(w.temp), w.name, [w.sky, isNumber(w.feels) && 'Feels like ' + deg(w.feels)].filter(Boolean).join(' · '), range.join(' · ')])]
    .concat(w.hours.map((h) => {
      const at = new Date(h.at), hh = at.getHours(), mm = ('0' + at.getMinutes()).slice(-2);
      return line(['hour', (h24 ? ('0' + hh).slice(-2) : hh % 12 || 12) + ':' + mm, isNumber(h.temp) ? deg(h.temp) : '', isNumber(h.rain) ? h.rain + '%' : '']);
    }));
}
function greeting(hour) { return hour >= 5 && hour < 12 ? 'Good morning' : hour >= 12 && hour < 17 ? 'Good afternoon' : 'Good evening'; }

function text(apps, sources, shows, w, st, hour) {
  const out = [line(['clock', st.hour24 ? 24 : 12])].concat(weatherLines(w, st.hour24), line(['words', 'The arrows move it. OK puts it down', 'Space', 'Delete', 'Done']));
  const on = {};
  shows.forEach((r) => { on[r.app] = (r.known ? 'Popular: ' : 'New: ') + r.shows.slice(0, 3).map((s) => s.title).join(' · '); });
  const app = (a) => out.push(line(['tile', 'app', a.id, a.title, on[a.id], '/icon?id=' + encodeURIComponent(a.id), '']));
  const source = (d) => ['dev', d.id, d.name, about(d), 'icon:' + d.kind];
  const docked = dock(apps, sources, st), keys = docked.map((d) => d.key);
  out.push(line(['row', 'app', greeting(hour)]), line(['tile', 'settings', '', 'Settings', 'Picture, sound, sources, timers and Home', 'icon:settings', '']));
  docked.forEach((d) => (d.dev ? out.push(line(['tile'].concat(source(d.it), ''))) : app(d.it)));
  const rest = shownApps(apps, st).filter((a) => keys.indexOf(a.id) < 0);
  for (let i = 0; i < rest.length; i += PER_ROW) {
    out.push(line(['row', 'app', i ? 'More apps' : 'Your apps']));
    rest.slice(i, i + PER_ROW).forEach(app);
  }
  const seen = shownSources(sources, st).filter((d) => d.plugged || !st.hideUnused), inputs = seen.filter((d) => keys.indexOf('dev:' + d.id) < 0);
  if (inputs.length) out.push(line(['row', 'input', 'Sources']));
  inputs.forEach((d) => out.push(line(['tile'].concat(source(d), ''))));
  seen.slice(0, 8).forEach((d) => out.push(line(['source'].concat(source(d), ''))));
  seen.filter((d) => d.plugged && !d.always).slice(0, CHIPS).forEach((d) => out.push(line(['chip'].concat(source(d), d.name.length > CHIP_NAME ? d.name.slice(0, CHIP_NAME - 1) + '…' : d.name))));
  if (st.hiddenShows.indexOf('*') < 0) {
    shows.filter((r) => st.hiddenShows.indexOf(r.app) < 0).forEach((r) => {
      out.push(line(['row', 'show', (r.known ? 'Popular on ' : 'New on ') + r.title]));
      r.shows.forEach((s) => out.push(line(['tile', 'app', r.app, s.title, (s.year ? s.year + ' · ' : '') + r.title, '/poster?id=' + s.id, cut(s.text)])));
    });
  }
  return out.join('\n') + '\n';
}
module.exports = { text, line, dock, shownApps, shownSources, ordered, about };
