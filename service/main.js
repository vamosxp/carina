'use strict';
/*
 * Carina's service: on the TV as root, for the app and the overlay, on
 * 127.0.0.1 alone. The overlay is a web page and so has an Origin, as any page
 * in the TV's browser would: it must give the key written beside it.
 */
const crypto = require('crypto');
const fs = require('fs');
const http = require('http');
const path = require('path');
const { URL } = require('url');
const config = require('./config');
const luna = require('./luna');
const store = require('./store');
const apps = require('./apps');
const sources = require('./sources');
const shows = require('./shows');
const weather = require('./weather');
const scene = require('./scene');
const panel = require('./panel');
const saver = require('./saver');
const keyfilter = require('./keyfilter');
const mode = require('./mode');

const CARDS = path.join(config.DATA, 'cards'), HOSTS = ['127.0.0.1:' + config.PORT, 'localhost:' + config.PORT];
let key = '', listed = 0, front = '', waiting = null;

function readApps(cb) {
  if (Date.now() - listed < 15000 && apps.all().length) return cb();
  apps.refresh(() => { listed = Date.now(); cb(); });
}
function drawn() {
  const st = store.get(), all = apps.all();
  return scene.text(all, sources.all(st), shows.rows(scene.shownApps(all, st)), weather.get(st.place), st, new Date().getHours());
}
function picked() {
  const st = store.get();
  return scene.shownSources(sources.all(st), st).filter((d) => d.plugged || !st.hideUnused).map((d) => ({ id: d.id, app: d.app, name: d.name, about: scene.about(d), kind: d.kind }));
}
function open(body, cb) {
  if (body.kind === 'app' && apps.all().some((a) => a.id === body.id)) return apps.launch(body.id, null, cb);
  const d = body.kind === 'dev' && sources.all(store.get()).find((o) => o.id === body.id);
  return d ? sources.open(d, cb) : cb({ ok: false, error: 'It is not on this TV any more' });
}

/*
 * Home draws Sources and Settings itself, and asks /wait for the word: one
 * request held open, as nothing can call the app. False where Home isn't there.
 */
function tell(what) {
  if (!waiting || (what && front !== config.APP)) return false;
  const res = waiting;
  waiting = null;
  answer(res, what, TEXT);
  return true;
}
function wait(q, res) {
  tell('');
  waiting = res;
  const timer = setTimeout(() => { if (waiting === res) tell(''); }, 20000);
  res.on('close', () => { clearTimeout(timer); if (waiting === res) waiting = null; });
  res.on('finish', () => clearTimeout(timer));
}

const TEXT = 'text/plain; charset=utf-8';
function answer(res, body, type) {
  const found = body !== null && body !== undefined;
  const data = !found ? 'not found' : typeof body === 'string' || Buffer.isBuffer(body) ? body : JSON.stringify(body);
  res.writeHead(found ? 200 : 404, { 'Content-Type': type || 'application/json; charset=utf-8', 'Content-Length': Buffer.byteLength(data), 'Cache-Control': 'no-store', 'X-Content-Type-Options': 'nosniff' });
  res.end(data);
}
const GET = {
  '/wait': wait,
  '/scene': (q, res) => readApps(() => answer(res, drawn(), TEXT)),
  '/settings': (q, res) => readApps(() => panel.page(q.get('page') || 'root', (t) => answer(res, t, TEXT))),
  '/sources': (q, res) => apps.front((app) => answer(res, { front: app, sources: picked() })),
  '/icon': (q, res) => readApps(() => apps.picture(q.get('id') || '', CARDS, (d) => answer(res, d, 'image/png'))),
  '/poster': (q, res) => shows.poster(q.get('id') || '', (d) => answer(res, d, 'image/jpeg'))
};
const preload = () => luna.call('com.webos.applicationManager/launch', { id: config.OVERLAY, preload: 'full', params: { show: '' } });
const POST = {
  '/press': (b, cb) => {
    if (b.what !== 'sources' && b.what !== 'settings') return cb({ ok: false, error: 'Not understood' });
    if (tell(b.what)) return cb({ ok: true });
    apps.launch(config.OVERLAY, { show: b.what }, cb);
  },
  '/closed': (b, cb) => { setTimeout(preload, 1200); cb({ ok: true }); },
  '/open': (b, cb) => readApps(() => open(b, cb)),
  '/settings': (b, cb) => panel.set(String(b.id || ''), b.value === undefined || b.value === null ? '' : String(b.value), cb)
};
function allowed(req, u) {
  if (HOSTS.indexOf(req.headers.host) < 0) return false;
  return req.headers.origin === undefined || u.searchParams.get('key') === key;
}
function serve(req, res) {
  let u;
  try { u = new URL(req.url, 'http://127.0.0.1'); } catch (e) { res.writeHead(400); return res.end(); }
  if (!allowed(req, u)) { res.writeHead(403); return res.end(); }
  if (req.headers.origin !== undefined) res.setHeader('Access-Control-Allow-Origin', '*');
  const table = req.method === 'GET' ? GET : req.method === 'POST' ? POST : {};
  if (!Object.prototype.hasOwnProperty.call(table, u.pathname)) return answer(res, null);
  if (req.method === 'GET') return GET[u.pathname](u.searchParams, res);
  let body = '';
  req.setEncoding('utf8');
  req.on('data', (d) => { body += d; if (body.length > 8192) req.destroy(); });
  req.on('end', () => {
    let b;
    try { b = JSON.parse(body); } catch (e) { b = null; }
    if (!b || typeof b !== 'object') return answer(res, { ok: false, error: 'Not understood' });
    POST[u.pathname](b, (r) => answer(res, r));
  });
}

// Asked again: with all that starts at once, a call can go unanswered.
function keys(left) {
  keyfilter.apply(true, (ok) => {
    if (ok) return;
    console.log('keys: not taken, ' + left + ' tries left');
    if (left) setTimeout(keys, 5000, left - 1);
  });
}
function start() {
  [config.DATA, CARDS].forEach((d) => { try { fs.mkdirSync(d); } catch (e) { if (e.code !== 'EEXIST') throw e; } });
  store.load(config.DATA);
  key = crypto.randomBytes(16).toString('hex');
  // An uninstalled overlay leaves the rest working.
  try { fs.writeFileSync(path.join(config.APPS, config.OVERLAY, 'key.js'), 'var KEY = "' + key + '", SERVICE = "http://127.0.0.1:' + config.PORT + '";\n'); } catch (e) { console.log('overlay: ' + e.message); }
  const server = http.createServer(serve);
  server.on('error', (e) => { console.log(e.message); process.exit(1); });
  server.listen(config.PORT, '127.0.0.1', () => {
    console.log('ready on ' + config.PORT);
    apps.refresh();
    shows.start(config.DATA);
    weather.get(store.get().place);
    let on = true, asleep = false;
    // With the picture off, as in standby, a new source lights nothing up.
    sources.start((d) => { if (!asleep && store.get().popup && !tell('new|' + d.id)) apps.launch(config.OVERLAY, { show: 'new', id: d.id }); });
    keys(5);
    if (store.get().saver.what !== 'tv') saver.use(store.get().saver, (r) => { if (!r.ok) console.log('saver: ' + r.error); });
    mode.start();
    luna.watch('com.webos.applicationManager/getForegroundAppInfo', {}, (r) => { if (typeof r.appId === 'string') { front = r.appId; mode.front(front); } });
    // Loaded ahead, so that it opens at once.
    preload();
    // What is plugged in is found again as the TV wakes.
    luna.watch('com.webos.service.tvpower/power/getPowerState', {}, (r) => { const now = r.state === 'Active'; if (now && !on) sources.quiet(); on = now; asleep = /standby|suspend|off/i.test(r.state || ''); });
  });
}
module.exports = { POST, serve, allowed, tell, setFront: (id) => { front = id; }, setKey: (k) => { key = k; } };
if (require.main === module) start();
