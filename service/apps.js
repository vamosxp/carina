'use strict';
// The apps the TV has, as its own launcher lists them, and opening one.
const fs = require('fs');
const luna = require('./luna');
const { APP, OVERLAY } = require('./config');

const APPS = 'com.webos.applicationManager/';
let list = [];

function read(reply) {
  const seen = {};
  return ((reply && reply.launchPoints) || []).filter((a) => {
    if (!a || !a.id || a.id === APP || a.id === OVERLAY || a.unlaunchable || seen[a.id]) return false;
    return (seen[a.id] = true);
  }).map((a) => ({ id: a.id, title: a.title || a.id, icon: a.largeIcon || a.icon || '' }));
}
function refresh(cb) {
  luna.call(APPS + 'listLaunchPoints', {}, (r) => {
    if (r.returnValue) list = read(r);
    if (cb) cb(list);
  });
}
function launch(id, params, cb) {
  luna.call(APPS + 'launch', params ? { id, params } : { id }, (r) => {
    if (cb) cb(r.returnValue ? { ok: true } : { ok: false, error: r.errorText || 'The TV did not open it' });
  });
}
const has = (id, cb) => luna.call(APPS + 'getAppInfo', { id }, (r) => cb(!!r.returnValue));
const front = (cb) => luna.call(APPS + 'getForegroundAppInfo', {}, (r) => cb(r.appId || ''));
// The picture for a tile: the owner's own for this app, if there is one, or the app's icon.
function picture(id, cards, cb) {
  const app = list.find((a) => a.id === id);
  if (!app) return cb(null);
  fs.readFile(cards + '/' + app.id.replace(/[^\w.-]/g, '_') + '.png', (err, own) => {
    if (!err) return cb(own);
    fs.readFile(app.icon.replace(/^file:\/\//, ''), (e, d) => cb(e ? null : d));
  });
}
module.exports = { refresh, launch, has, front, picture, read, all: () => list };
