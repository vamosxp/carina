'use strict';
// node test/run.js: the service off the TV, with the apps and sources made up here.
const assert = require('assert');
const fs = require('fs');
const http = require('http');
const os = require('os');
const path = require('path');

const DIR = fs.mkdtempSync(path.join(os.tmpdir(), 'carina-'));
process.env.CARINA_DATA = DIR;
const luna = require('../service/luna'), sent = [];
luna.call = (to, params, cb) => { sent.push([to, params]); if (cb) cb({ returnValue: true }); };
luna.watch = () => {};
const apps = require('../service/apps'), sources = require('../service/sources');
const APPS = ['a', 'b', 'c', 'd'].map((id) => ({ id, title: id.toUpperCase() }));
apps.all = () => APPS;
apps.refresh = (cb) => cb && cb();
sources.all = (st) => [{ id: 'HDMI_1', app: 'com.webos.app.hdmi1', name: st.names.HDMI_1 || 'Console', own: 'Console', port: 1, plugged: true, picture: true, kind: 'console' }];
const store = require('../service/store'), panel = require('../service/panel'), scene = require('../service/scene'), main = require('../service/main'), { PORT } = require('../service/config');
const set = (id, value) => { let r; panel.set(id, value, (x) => { r = x; }); return r.ok; };
const st = store.load(DIR);

// A field can't break its line.
assert.strictEqual(scene.line(['a|b', 'c\nd', null]), 'a b|c d|');

// The dock and the order.
st.dock = ['a', 'b'];
assert(set('move:app:c', 'dock:0')); assert.deepStrictEqual(store.get().dock, ['c', 'a', 'b']);
assert(set('move:app:a', 'row:1')); assert.deepStrictEqual(store.get().dock, ['c', 'b']);
assert(set('dock:dev:HDMI_1', 'on')); assert.deepStrictEqual(store.get().dock, ['c', 'b', 'dev:HDMI_1']);
assert(!set('move:app:nope', 'dock:0')); assert(!set('move:app:a', 'dock:x'));

// Names, and what is refused.
assert(set('name:HDMI_1', ' Games ')); assert.strictEqual(store.get().names.HDMI_1, 'Games');
assert(set('name:HDMI_1', '')); assert(!('HDMI_1' in store.get().names));
assert(!set('name:HDMI_9', 'x')); assert(!set('icon:HDMI_1', '../x')); assert(!set('sleep', '7')); assert(!set('open:constructor', 'on')); assert(!set('nothing', 'on'));
assert(set('sleep', '30')); assert.deepStrictEqual(sent.pop()[1], { sleepTimeMinute: '30' });

// Kept on disk; a file that can't be read is put aside.
assert.deepStrictEqual(store.load(DIR).dock, ['c', 'b', 'dev:HDMI_1']);
fs.writeFileSync(path.join(DIR, 'state.json'), '{'); assert.strictEqual(store.load(DIR).dock, null); assert(fs.existsSync(path.join(DIR, 'state.json.bad')));

panel.page('constructor', (t) => assert.strictEqual(t, null));
panel.page('root', (t) => assert(/^page\|Settings\nitem\|page\|picture\|/.test(t)));

// A web page can't reach the service without the key, nor through another name.
main.setKey('k');
const server = http.createServer(main.serve).listen(0, '127.0.0.1', () => {
  const ask = (p, headers) => new Promise((ok) => http.get({ port: server.address().port, path: p, headers: Object.assign({ Host: '127.0.0.1:' + PORT }, headers) }, (r) => { r.resume(); ok(r.statusCode); }));
  Promise.all([ask('/settings?page=root'), ask('/settings?page=root', { Origin: 'http://x' }), ask('/settings?page=root&key=k', { Origin: 'null' }), ask('/settings?page=root', { Host: 'x.example' }), ask('/constructor')]).then((r) => {
    assert.deepStrictEqual(r, [200, 403, 200, 403, 404]);
    server.close(); console.log('all passed'); process.exit(0);
  }).catch((e) => { console.error(e); process.exit(1); });
});
