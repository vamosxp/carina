'use strict';
/*
 * What can be plugged into the TV, as its input manager reports it on every
 * change, with AirPlay and Live TV beside them. A plug going in is told to
 * onNew once the device has had time to name itself.
 */
const luna = require('./luna');
const apps = require('./apps');

const CALM_MS = 2500;          // a plug gives several reports; the name comes in a later one
const AFTER_START_MS = 20000;  // what is plugged in is found again after switching on
// First match wins, on the name and maker a device gives.
const KINDS = [
  [/play ?station|ps[345]\b|xbox|nintendo|\bwii|scei/i, 'console'], [/steam ?deck|rog ally|legion go|handheld/i, 'handheld'],
  [/chromecast|fire ?(tv|stick)|roku|shield|google tv|apple tv|stream/i, 'stream'], [/\bpc\b|laptop|macbook|desktop|geforce|computer/i, 'pc'],
  [/sound ?bar|receiver|\bavr\b|sonos|audio|denon|marantz|yamaha/i, 'audio'], [/blu-?ray|dvd|disc/i, 'disc'], [/set.?top|sky|tivo|cable|satellite|\bstb\b/i, 'tv']
];
let list = [], was = null, onNew = null, quietUntil = 0;
const timers = {}, extra = [];

const kindOf = (words) => (KINDS.find((k) => k[0].test(words)) || [0, 'plug'])[1];
function read(reply) {
  return ((reply && reply.devices) || []).filter((d) => d && /^(HDMI|AV|COMP)_\d$/.test(d.id)).map((d) => {
    const hdmi = d.id.indexOf('HDMI') === 0, cec = (d.subList || []).find((s) => s && s.osdName);
    const plugged = hdmi && typeof d.hdmiPlugIn === 'boolean' ? d.hdmiPlugIn : !!d.connected;
    const name = (cec && cec.osdName) || d.label || d.id.replace('_', ' ');
    return { id: d.id, app: d.appId, name, own: name, port: hdmi ? d.port : 0, plugged, picture: !!d.activate,
      kind: hdmi ? kindOf([name, d.label, d.spdProductDescription, d.spdVendorName].join(' ')) : d.id.indexOf('AV') === 0 ? 'av' : 'component' };
  });
}
function changed(reply) {
  const now = read(reply);
  if (!now.length) return;
  now.forEach((d) => {
    const before = was && was.find((o) => o.id === d.id);
    if (!d.plugged) clearTimeout(timers[d.id]);
    else if (before && !before.plugged && Date.now() > quietUntil) {
      clearTimeout(timers[d.id]);
      timers[d.id] = setTimeout(() => {
        const s = list.find((o) => o.id === d.id);
        // The TV may have gone there by itself, for a device that asks.
        if (s && s.plugged && onNew) apps.front((id) => { if (id !== s.app) onNew(s); });
      }, module.exports.calmMs);
    }
  });
  list = was = now;
}
const quiet = () => { quietUntil = Date.now() + AFTER_START_MS; };
function start(cb) {
  onNew = cb; quiet();
  luna.watch('com.webos.service.eim/getAllInputStatus', {}, changed);
  [['airplay', 'AirPlay', 'airplay'], ['com.webos.app.livetv', 'Live TV', 'tv']].forEach((a, i) => apps.has(a[0], (yes) => {
    if (yes) extra[i] = { id: a[0], app: a[0], name: a[1], own: a[1], port: 0, plugged: true, picture: true, kind: a[2], always: true };
  }));
}
// With the owner's names and icons over the TV's.
function all(state) {
  return list.concat(extra.filter(Boolean)).map((d) => Object.assign({}, d, { name: state.names[d.id] || d.own, kind: state.icons[d.id] || d.kind }));
}
function open(d, cb) {
  if (d.id !== 'airplay') return apps.launch(d.app, null, cb);
  luna.call('airplay.service/showAirplayPage', {}, (r) => (r.returnValue ? cb({ ok: true }) : apps.launch(d.app, null, cb)));
}
module.exports = { start, all, open, quiet, read, changed, kindOf, calmMs: CALM_MS };
