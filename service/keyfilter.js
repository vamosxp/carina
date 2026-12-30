'use strict';
// Puts keys.js first among the compositor's key filters, or takes it out.
const fs = require('fs');
const path = require('path');
const luna = require('./luna');
const { APP, OVERLAY, PORT, DATA, HERE } = require('./config');

const LIST = 'com.webos.surfacemanager.keyFilters', FILE = path.join(DATA, 'keys.js');
let stale = false; // the compositor still runs an older keys.js
function apply(on, cb) {
  // Kept in DATA, which stays when the app is removed: LG's own keys then open again, as keys.js falls back to them.
  if (on) {
    const text = fs.readFileSync(path.join(HERE, 'keys.js'), 'utf8').replace(/@OVERLAY@/g, OVERLAY).replace(/@APP@/g, APP).replace(/@PORT@/g, PORT);
    let old = '';
    try { old = fs.readFileSync(FILE, 'utf8'); } catch (e) { /* the first time */ }
    if (old !== text) stale = true;
    fs.writeFileSync(FILE, text);
  }
  luna.call('com.webos.service.config/getConfigs', { configNames: [LIST] }, (r) => {
    const was = r.configs && r.configs[LIST];
    if (!Array.isArray(was) || !was.length) return cb(false);
    const others = was.filter((f) => f.file !== FILE), to = on ? [{ handler: 'handleCarinaKeys', file: FILE }].concat(others) : others;
    // Any change has the compositor load every filter again, so none is made without need.
    const same = JSON.stringify(was) === JSON.stringify(to), put = (list, then) => luna.call('com.webos.service.config/setConfigs', { configs: { [LIST]: list } }, (a) => then(!!a.returnValue));
    if (same && !stale) return cb(true);
    const last = () => put(to, (ok) => { if (ok) stale = false; cb(ok); });
    // The list names only the file, so a new version of it is read once the list has been without it.
    if (same && others.length) put(others, (ok) => (ok ? last() : cb(false))); else last();
  });
}
module.exports = { apply };
if (require.main === module) apply(process.argv[2] !== 'off', (ok) => { console.log(ok ? 'keys: done' : 'keys: the TV refused it'); process.exit(ok ? 0 : 1); });
