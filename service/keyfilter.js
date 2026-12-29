'use strict';
// Puts keys.js first among the compositor's key filters, or takes it out.
const fs = require('fs');
const path = require('path');
const luna = require('./luna');
const { APP, OVERLAY, DATA, HERE } = require('./config');

const LIST = 'com.webos.surfacemanager.keyFilters', FILE = path.join(DATA, 'keys.js');
function apply(on, cb) {
  // Kept in DATA, which stays when the app is removed: LG's own keys then open again, as keys.js falls back to them.
  if (on) fs.writeFileSync(FILE, fs.readFileSync(path.join(HERE, 'keys.js'), 'utf8').replace(/@OVERLAY@/g, OVERLAY).replace(/@APP@/g, APP));
  luna.call('com.webos.service.config/getConfigs', { configNames: [LIST] }, (r) => {
    const was = r.configs && r.configs[LIST];
    if (!Array.isArray(was) || !was.length) return cb(false);
    const others = was.filter((f) => f.file !== FILE), to = on ? [{ handler: 'handleCarinaKeys', file: FILE }].concat(others) : others;
    // Any change has the compositor load every filter again, so none is made without need.
    if (JSON.stringify(was) === JSON.stringify(to)) return cb(true);
    luna.call('com.webos.service.config/setConfigs', { configs: { [LIST]: to } }, (a) => cb(!!a.returnValue));
  });
}
module.exports = { apply };
if (require.main === module) apply(process.argv[2] !== 'off', (ok) => { console.log(ok ? 'keys: done' : 'keys: the TV refused it'); process.exit(ok ? 0 : 1); });
