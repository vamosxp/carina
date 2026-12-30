'use strict';
// What the owner has chosen, in DATA/state.json: written whole beside it, then moved over it.
const fs = require('fs');
const path = require('path');

const FRESH = {
  dock: null,                        // keys in order, or null: the first apps
  order: { app: [], dev: [] },
  hidden: { app: [], dev: [] },
  names: {}, icons: {},              // of sources, by id
  hiddenShows: [],                   // app ids, or '*' for all
  hideUnused: true, popup: true, hour24: false,
  mode: '',                          // the owner's picture mode, for mode.js
  place: null,                       // { name, lat, lon }
  saver: { what: 'tv', seconds: 30 }
};
let file = '';
let state = null;

function merge(from) {
  const out = JSON.parse(JSON.stringify(FRESH));
  Object.keys(out).forEach((k) => {
    const v = from[k], was = out[k];
    if (v === undefined || v === null) return;
    if (was === null) out[k] = v;
    else if (Array.isArray(was) ? Array.isArray(v) : typeof v === typeof was && !Array.isArray(v)) out[k] = typeof was === 'object' && !Array.isArray(was) ? Object.assign(was, v) : v;
  });
  return out;
}
function load(dir) {
  file = path.join(dir, 'state.json');
  let read = {};
  try { read = JSON.parse(fs.readFileSync(file, 'utf8')) || {}; } catch (e) {
    // One that can't be read is kept aside, not written over.
    if (e.code !== 'ENOENT') { try { fs.renameSync(file, file + '.bad'); } catch (x) { /* nothing to keep */ } }
  }
  state = merge(read);
  return state;
}
function save() {
  // With the disk full the choice still holds until the service stops, and the last file is whole.
  try {
    fs.writeFileSync(file + '.new', JSON.stringify(state, null, 1), { mode: 0o600 });
    fs.renameSync(file + '.new', file);
  } catch (e) { console.log('state: ' + e.message); }
}
module.exports = { load, save, get: () => state };
