'use strict';
/*
 * The TV's screen saver is an app in its read-only firmware. Ours is laid over
 * it with a bind mount, which a restart takes away again: use() puts it back.
 */
const fs = require('fs');
const path = require('path');
const { execFile } = require('child_process');
const luna = require('./luna');
const { DATA, ROOT } = require('./config');

const APP = 'com.webos.app.screensaver', AT = '/usr/palm/applications/' + APP, OURS = path.join(DATA, 'saver');
// Where a CX (webOS 5.6) has the pictures of LG's Gallery and No Signal screen, 3840 × 2160.
const PICTURES = ['/usr/palm/applications/com.webos.app.igallery/assets/artgallery1', '/mnt/lg/appstore/preload/igallery/files/data/artgallery', '/mnt/lg/appstore/preload/igallery/files/data/artphotos'];
const CHOICES = [['tv', 'The TV’s own'], ['lg', 'LG’s pictures'], ['galaxy', 'Galaxy']];

function pictures(what) {
  if (what === 'galaxy') return [path.join(OURS, 'qml', 'galaxy.jpg')];
  const found = [];
  PICTURES.forEach((dir) => {
    let names = [];
    try { names = fs.readdirSync(dir); } catch (e) { return; }
    names.filter((n) => /\.(jpe?g|png)$/i.test(n)).forEach((n) => found.push(path.join(dir, n)));
  });
  return found;
}
const isOurs = () => { try { return JSON.parse(fs.readFileSync(AT + '/appinfo.json', 'utf8')).vendor === 'Carina'; } catch (e) { return false; } };
function use(choice, cb) {
  // One showing now would keep the old files.
  const done = () => luna.call('com.webos.applicationManager/closeByAppId', { id: APP }, () => cb({ ok: true }));
  if (choice.what === 'tv') return isOurs() ? execFile('umount', [AT], (e) => (e ? cb({ ok: false, error: 'It is showing now' }) : done())) : cb({ ok: true });
  const list = pictures(choice.what);
  if (!list.length) return cb({ ok: false, error: 'This TV has none of LG’s pictures' });
  try {
    const qml = path.join(OURS, 'qml');
    [OURS, qml].forEach((d) => { try { fs.mkdirSync(d); } catch (e) { if (e.code !== 'EEXIST') throw e; } });
    fs.writeFileSync(path.join(OURS, 'appinfo.json'), JSON.stringify({ id: APP, version: '2.0.0', vendor: 'Carina', type: 'qml', main: 'qml/main.qml', title: 'Screen Saver', icon: '',
      noSplashOnLaunch: true, visible: false, supportRollingScreenMode: true, defaultWindowType: 'screenSaver' }));
    fs.writeFileSync(path.join(qml, 'Picture.qml'), fs.readFileSync(path.join(ROOT, 'saver', 'Picture.qml')));
    if (choice.what === 'galaxy') fs.writeFileSync(path.join(qml, 'galaxy.jpg'), fs.readFileSync(path.join(ROOT, 'sky.jpg')));
    fs.writeFileSync(path.join(qml, 'main.qml'), fs.readFileSync(path.join(ROOT, 'saver', 'saver.qml'), 'utf8')
      .replace('/*PICTURES*/[]', JSON.stringify(list.map((f) => 'file://' + f))).replace('/*SECONDS*/30', String(choice.seconds)).replace('/*WIDE*/false', String(choice.what === 'galaxy')));
  } catch (e) { return cb({ ok: false, error: e.message }); }
  if (isOurs()) return done();
  execFile('mount', ['--bind', OURS, AT], (e) => (e ? cb({ ok: false, error: 'The TV refused it' }) : done()));
}
module.exports = { use, CHOICES, pictures };
