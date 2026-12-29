'use strict';
// GETs from the web, whole and up to a size. Certificates are checked.
const https = require('https');

function get(url, max, cb, hops) {
  let done = false;
  const end = (err, body) => { if (!done) { done = true; cb(err, body); } };
  const u = require('url').parse(url);
  if (u.protocol !== 'https:') return end(new Error('not https'));
  // Node 8 offers one curve unless told, and some sites use another.
  const req = https.get({ host: u.host, path: u.path, ecdhCurve: 'auto', headers: { 'User-Agent': 'Carina', Accept: '*/*' } }, (res) => {
    if (res.statusCode > 300 && res.statusCode < 400 && res.headers.location && (hops || 0) < 3) {
      res.resume();
      return get(require('url').resolve(url, res.headers.location), max, end, (hops || 0) + 1);
    }
    if (res.statusCode !== 200) { res.resume(); return end(new Error('HTTP ' + res.statusCode)); }
    const parts = [];
    let size = 0;
    res.on('data', (d) => { size += d.length; if (size > max) { req.abort(); end(new Error('too big')); } else parts.push(d); });
    res.on('end', () => end(null, Buffer.concat(parts)));
    res.on('error', end);
  });
  req.setTimeout(15000, () => { req.abort(); end(new Error('timed out')); });
  req.on('error', end);
}
function json(url, max, cb) {
  get(url, max, (err, body) => {
    if (err) return cb(err);
    let v;
    try { v = JSON.parse(body.toString('utf8')); } catch (e) { return cb(e); }
    cb(null, v);
  });
}
module.exports = { get, json };
