'use strict';
/*
 * The owner's picture mode, brought back on Home. With FILMMAKER MODE auto start
 * on, the TV turns it on for an app that asks (Prime Video), and leaves it on.
 * Only that is undone, as Home comes to the front; any other mode is the owner's,
 * and so is one set in LG's Settings.
 */
const luna = require('./luna');
const store = require('./store');
const { APP } = require('./config');

const S = 'com.webos.settingsservice/', SETTLE_MS = 8000, LGS = 'com.palm.app.settings';
let home = false, since = 0, before = '';

function seen(r) {
  const mode = r && r.settings && r.settings.pictureMode, range = r && r.dimension && r.dimension.dynamicRange, st = store.get();
  if (!home || typeof mode !== 'string' || !mode || (range && range !== 'sdr') || /hdr|dolby/i.test(mode)) return;
  if (mode === 'filmMaker' && st.mode !== 'filmMaker' && before !== LGS && Date.now() - since < SETTLE_MS) {
    if (st.mode) luna.call(S + 'setSystemSettings', { category: 'picture', settings: { pictureMode: st.mode } });
    return;
  }
  chosen(mode);
}
function chosen(mode) { if (store.get().mode !== mode) { store.get().mode = mode; store.save(); } }
const read = () => luna.call(S + 'getSystemSettings', { category: 'picture', keys: ['pictureMode'] }, seen);
function front(id) {
  const now = id === APP;
  if (now && !home) { since = Date.now(); [0, 1500, 4000].forEach((ms) => setTimeout(read, ms)); }
  if (!now) before = id;
  home = now;
}
const start = () => luna.watch(S + 'getSystemSettings', { category: 'picture', keys: ['pictureMode'] }, seen);
module.exports = { start, front, seen, chosen };
