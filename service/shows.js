'use strict';
/*
 * The "New on ..." rows: series with an episode out in the last week on each
 * streaming app the TV has, by the app's name, from TVmaze (CC BY-SA, no key).
 * Whole days are asked for, so TVmaze learns nothing of the TV's apps.
 * It seldom has three for JioHotstar, ZEE5 or SonyLIV: shows-known.json holds
 * those services' best known, read from TVmaze on 29 December 2026.
 */
const fs = require('fs');
const path = require('path');
const web = require('./web');
const KNOWN = require('./shows-known.json');

const DAY = 86400000, DAYS = 7, MOST = 12;
const LEAST = 3;                          // a row of one or two looks broken
const FRESH_MS = 12 * 3600000, RETRY_MS = 5 * 60000;
const IMAGE = /^https:\/\/static\.tvmaze\.com\/[\w/.-]+\.(jpg|png)$/i;
const OPEN = ['youtube'];                 // anyone can publish there, so its list says little
let services = {}, until = 0, loading = false, dir = '';
const images = {}, queue = [];

const plain = (s) => String(s || '').toLowerCase().replace(/\+/g, 'plus').replace(/[^a-z0-9]/g, '');
const words = (html) => String(html || '').replace(/<[^>]*>/g, '').replace(/&amp;/g, '&').replace(/&quot;/g, '"').replace(/&#39;/g, "'").replace(/\s+/g, ' ').trim().slice(0, 600);

function read(episodes) {
  const found = {};
  episodes.forEach((e) => {
    const s = e && e._embedded && e._embedded.show, on = s && s.webChannel && plain(s.webChannel.name);
    if (!on || OPEN.indexOf(on) !== -1 || !(s.id > 0) || typeof s.name !== 'string' || !s.image || !IMAGE.test(s.image.medium)) return;
    found[s.id] = { on, weight: Number(s.weight) || 0, show: { id: String(s.id), title: s.name, year: parseInt(s.premiered, 10) || null, text: words(s.summary), image: s.image.medium } };
  });
  const by = {};
  Object.keys(found).map((id) => found[id]).sort((a, b) => b.weight - a.weight).forEach((f) => (by[f.on] = by[f.on] || []).push(f.show));
  return by;
}
// In the background, a day at a time, as each is up to 400 KB.
function load() {
  if (loading || Date.now() < until) return;
  loading = true;
  const all = [];
  let ok = false;
  (function day(n) {
    if (n === DAYS) {
      loading = false; until = Date.now() + (ok ? FRESH_MS : RETRY_MS);
      if (ok) services = read(all);
      return;
    }
    web.json('https://api.tvmaze.com/schedule/web?date=' + new Date(Date.now() - n * DAY).toISOString().slice(0, 10), 4 << 20, (err, list) => {
      if (!err && Array.isArray(list)) { ok = true; list.forEach((e) => all.push(e)); } else console.log('shows: ' + (err ? err.message : 'not a list'));
      day(n + 1);
    });
  })(0);
}
// [{ app, title, known, shows }] for the apps given, in their order, from what has been read.
function rows(apps) {
  load();
  return apps.map((a) => {
    const name = plain(a.title), fresh = services[name] || services[name + 'plus'] || [];
    const known = fresh.length < LEAST && KNOWN.hasOwnProperty(name), shows = (known ? KNOWN[name] : fresh).slice(0, MOST);
    shows.forEach((s) => { images[s.id] = s.image; });
    return { app: a.id, title: a.title, known, shows };
  }).filter((r) => r.shows.length >= LEAST);
}
// A show's picture, kept on the TV: only of a show in the rows, and one fetched at a time.
function poster(id, cb) {
  if (!Object.prototype.hasOwnProperty.call(images, id) || !IMAGE.test(images[id])) return cb(null);
  const file = path.join(dir, id + '.img');
  fs.readFile(file, (err, kept) => {
    if (!err) return cb(kept);
    queue.push(() => web.get(images[id], 1 << 20, (e, d) => {
      if (!e) { try { fs.writeFileSync(file + '.new', d); fs.renameSync(file + '.new', file); } catch (x) { console.log('poster: ' + x.message); } }
      cb(e ? null : d);
      queue.shift();
      if (queue.length) queue[0]();
    }));
    if (queue.length === 1) queue[0]();
  });
}
// Pictures not looked at for a month go.
function start(data) {
  dir = path.join(data, 'posters');
  try { fs.mkdirSync(dir); } catch (e) { /* there already */ }
  fs.readdirSync(dir).forEach((f) => { const at = path.join(dir, f); if (Date.now() - fs.statSync(at).mtimeMs > 30 * DAY) fs.unlinkSync(at); });
  load();
}
module.exports = { rows, poster, start, read, plain };
