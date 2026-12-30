'use strict';
/*
 * The TV's own settings, through LG's settings service, which says of each what
 * it can be and whether it can be changed now. Only what is in PAGES is ever
 * read out or written. A setting the TV lacks is left out.
 */
const luna = require('./luna');
const mode = require('./mode');

const S = 'com.webos.settingsservice/';
const eq = (at, name) => ['sound', 'userEqualizerValues', name, '', at];
const PORTS = [1, 2, 3, 4];
// [category, key, title, description, place in a list]
const PAGES = {
  picture: [['picture', 'pictureMode', 'Picture mode'], ['picture', 'filmMakerMode', 'FILMMAKER MODE auto start'], ['picture', 'backlight', 'Panel brightness'],
    ['picture', 'contrast', 'Contrast'], ['picture', 'brightness', 'Black level'], ['picture', 'peakBrightness', 'Peak brightness'],
    ['picture', 'dynamicContrast', 'Auto dynamic contrast'], ['picture', 'gamma', 'Gamma'], ['picture', 'energySaving', 'Energy saving']],
  colour: [['picture', 'color', 'Colour depth'], ['picture', 'tint', 'Tint'], ['picture', 'colorTemperature', 'Colour temperature'], ['picture', 'colorGamut', 'Colour gamut'],
    ['picture', 'dynamicColor', 'Dynamic colour'], ['picture', 'eyeComfortMode', 'Reduce blue light'], ['picture', 'skinColor', 'Skin colour'],
    ['picture', 'skyColor', 'Sky colour'], ['picture', 'grassColor', 'Grass colour']],
  clarity: [['picture', 'sharpness', 'Sharpness'], ['picture', 'superResolution', 'Super resolution'], ['picture', 'noiseReduction', 'Noise reduction'],
    ['picture', 'mpegNoiseReduction', 'MPEG noise reduction'], ['picture', 'smoothGradation', 'Smooth gradation']],
  motion: [['picture', 'truMotionMode', 'TruMotion'], ['picture', 'truMotionJudder', 'De-judder'], ['picture', 'truMotionBlur', 'De-blur'],
    ['picture', 'realCinema', 'Real Cinema'], ['picture', 'motionProOLED', 'OLED Motion'], ['aspectRatio', 'arcPerApp', 'Aspect ratio'], ['aspectRatio', 'justScan', 'Just Scan'],
    ['picture', 'screenShift', 'Screen shift', 'Moves the picture a little now and then, against burn-in']],
  sound: [['sound', 'soundOutput', 'Sound output'], ['sound', 'soundMode', 'Sound mode'], ['sound', 'clearVoice', 'Clear voice'], ['sound', 'soundOutputDigital', 'Digital sound output'],
    ['sound', 'supportATMOS', 'Dolby Atmos'], ['sound', 'audioBalance', 'Balance'], ['sound', 'autoVolume', 'Automatic volume'], ['sound', 'btSpeakerMode', 'Bluetooth speaker mode'],
    ['sound', 'eArcSupport', 'eARC']],
  equaliser: [eq(0, '100 Hz'), eq(1, '300 Hz'), eq(2, '1 kHz'), eq(3, '3 kHz'), eq(4, '10 kHz')],
  avsync: [['sound', 'avSync', 'Adjust AV sync'], ['sound', 'avSyncSpeaker', 'TV speaker'], ['sound', 'avSyncSpdif', 'External speaker'], ['sound', 'avSyncBtSurround', 'Bluetooth'],
    ['sound', 'avSyncBypass', 'Bypass']],
  hdmi: [['other', 'simplinkEnable', 'SimpLink', 'Devices and the TV control each other over HDMI'], ['other', 'simplinkAutoPowerOn', 'Devices switch the TV on'],
    ['general', 'noSignalScreenSaver', 'Pictures on No Signal', 'LG’s framed pictures, on an input with nothing coming in']]
    .concat(PORTS.map((n) => ['other', 'uhdDeepColorHDMI' + n, 'HDMI ' + n + ' Deep Colour']), PORTS.map((n) => ['sound', 'inputAudioFormatHDMI' + n, 'HDMI ' + n + ' sound'])),
  timers: [['time', 'autoOff15Min', 'Switch off with no signal', 'After 15 minutes'], ['time', 'autoOff2HourOnTimer', 'Switch off again after the On Timer', 'After 2 hours'],
    ['option', 'quickStartMode', 'Quick Start+'], ['option', 'standByLight', 'Standby light'], ['option', 'logoLight', 'Logo light']],
  access: [['option', 'audioGuidance', 'Audio guidance'], ['option', 'audioGuidanceSpeed', 'Audio guidance speed'], ['option', 'audioGuidancePitch', 'Audio guidance pitch'],
    ['option', 'audioGuidanceVolume', 'Audio guidance volume'], ['sound', 'audioDescription', 'Audio description'], ['sound', 'audioDescriptionVolume', 'Audio description volume'],
    ['option', 'highContrast', 'High contrast'], ['caption', 'captionEnable', 'Subtitles'], ['caption', 'hardOfHearing', 'Hard of hearing'],
    ['option', 'subtitleLanguageFirst', 'Subtitle language'], ['option', 'subtitleLanguageSecond', 'Second subtitle language']],
  privacy: [['general', 'screenSaverAd', 'Screen saver ads'], ['general', 'homePromotion', 'Sponsored tiles on LG’s Home'], ['option', 'livePromotion', 'Ads while watching'],
    ['general', 'aiNudge', 'Smart tips'], ['option', 'hbbTV', 'Broadcasters’ online services'], ['option', 'hbbTvDnt', 'Ask broadcasters not to track'],
    ['option', 'hbbTvDeviceId', 'Give broadcasters an ID for this TV']],
  pointer: [['option', 'pointerSpeed', 'Pointer speed'], ['option', 'pointerSize', 'Pointer size']]
};
const SAYS = {
  normal: 'Standard', cinema: 'Cinema', expert1: 'Expert (bright room)', expert2: 'Expert (dark room)', filmMaker: 'FILMMAKER MODE', hdrEffect: 'HDR effect', eco: 'APS', hdrStandard: 'Standard',
  hdrCinemaBright: 'Cinema Home', hdrCinema: 'Cinema', hdrGame: 'Game', hdrVivid: 'Vivid', hdrFilmMaker: 'FILMMAKER MODE',
  tv_speaker: 'TV speaker', external_optical: 'Optical', external_arc: 'HDMI ARC', bt_soundbar: 'Bluetooth', wisa_speaker: 'WiSA speakers', mobile_phone: 'Mobile phone', lineout: 'Line out',
  tv_speakerbar: 'TV speaker bar', builtin_soundbar: 'Built-in sound bar', headphone: 'Headphones', bt_audio: 'Bluetooth audio', tv_external_speaker: 'TV and optical',
  tv_speaker_headphone: 'TV and headphones', tv_speaker_bluetooth: 'TV and Bluetooth', tv_speaker_optical_arc: 'TV and optical or ARC', lgSoundSync: 'LG Sound Sync',
  aiSoundPlus: 'AI Sound Pro', aiSound: 'AI Sound', movie: 'Cinema', news: 'Clear Voice', game: 'Game', pcm: 'PCM', bitstream: 'Bitstream', passThrough: 'Pass through',
  high1: 'High 1 (2.4)', high2: 'High 2 (BT.1886)', min: 'Minimum', med: 'Medium', max: 'Maximum', cinemaClear: 'Cinematic Movement', '16x9': '16:9', '4x3': '4:3', '14x9': '14:9',
  eng: 'English', hin: 'Hindi', fre: 'French', deu: 'German', heb: 'Hebrew', ita: 'Italian', jpn: 'Japanese', kor: 'Korean', cmn: 'Mandarin', yue: 'Cantonese', mao: 'Maori', per: 'Persian', rus: 'Russian',
  spa: 'Spanish', vie: 'Vietnamese', chi: 'Chinese', may: 'Malay', tha: 'Thai', tam: 'Tamil', ara: 'Arabic', mul: 'All'
};
const say = (v) => SAYS[v] || (v = String(v).replace(/_/g, ' ').replace(/([a-z])([A-Z])/g, '$1 $2').toLowerCase()).charAt(0).toUpperCase() + v.slice(1);

const idOf = (r) => 'tv:' + r[1] + (r[4] === undefined ? '' : ':' + r[4]);
const BY = {};
Object.keys(PAGES).forEach((p) => PAGES[p].forEach((r) => { BY[idOf(r)] = r; }));

// One setting as the panel shows it, or null: a value and LG's description of it.
function item(r, all, desc) {
  let value = all[r[1]], values = (desc && desc.values) || {}, ui = (desc && desc.ui) || {};
  if (r[4] !== undefined) value = Array.isArray(value) ? value[r[4]] : undefined;
  if (value === undefined || value === null || typeof value === 'object' || !desc || ui.visible === false) return null;
  const it = { id: idOf(r), title: r[2], desc: r[3] || '', value: String(value), off: ui.active === false };
  if (it.off) it.desc = 'The TV can’t change this now';
  if (values.range) return Object.assign(it, { type: 'number', min: Number(values.range.min), max: Number(values.range.max) });
  const list = (values.arrayExt ? values.arrayExt.filter((o) => o.visible !== false && (o.active !== false || String(o.value) === it.value)).map((o) => o.value) : values.array || []).map(String);
  const yes = list.indexOf('on') >= 0 ? 'on' : 'true', no = yes === 'on' ? 'off' : 'false';
  if (list.length && list.every((v) => v === yes || v === no)) return Object.assign(it, { type: 'switch', on: it.value === yes });
  if (list.length < 2) return null;
  if (list.indexOf(it.value) < 0) list.unshift(it.value);
  return Object.assign(it, { type: 'choice', options: list.map((v) => ({ value: v, label: say(v) })) });
}
// cb(the items of a page, in its order)
function page(name, cb) {
  const rows = PAGES[name], cats = rows.map((r) => r[0]).filter((c, i, a) => a.indexOf(c) === i), got = {};
  let left = cats.length;
  cats.forEach((category) => {
    const keys = rows.filter((r) => r[0] === category).map((r) => r[1]).filter((k, i, a) => a.indexOf(k) === i);
    readCategory(category, keys, (values, descs) => {
      got[category] = { values, descs };
      if (!--left) cb(rows.map((r) => item(r, got[r[0]].values, got[r[0]].descs[r[1]])).filter(Boolean));
    });
  });
}
function readCategory(category, keys, cb) {
  // Asked for one it lacks, the TV refuses them all: then each is asked for by itself.
  const ask = (list, done) => luna.call(S + 'getSystemSettings', { category, keys: list }, (r) => done(r.returnValue !== false && r.settings));
  luna.call(S + 'getSystemSettingDesc', { category, keys }, (d) => {
    const descs = {};
    (d.results || []).forEach((r) => { descs[r.key] = r; });
    ask(keys, (all) => {
      if (all) return cb(all, descs);
      const values = {};
      let left = keys.length;
      keys.forEach((k) => ask([k], (one) => { Object.assign(values, one || {}); if (!--left) cb(values, descs); }));
    });
  });
}
// Written as the kind of value the TV gave, as it has both "10" and 10, after a check against what it allows.
function set(id, value, cb) {
  const r = Object.prototype.hasOwnProperty.call(BY, id) && BY[id];
  if (!r) return cb({ ok: false, error: 'Unknown setting' });
  readCategory(r[0], [r[1]], (all, descs) => {
    const it = item(r, all, descs[r[1]]);
    if (!it || it.off) return cb({ ok: false, error: 'The TV can’t change this now' });
    const n = Number(value);
    if (it.type === 'number' ? !(value !== '' && n >= it.min && n <= it.max && n % 1 === 0) : it.type === 'switch' ? value !== 'on' && value !== 'off' : !it.options.some((o) => o.value === value)) {
      return cb({ ok: false, error: 'Not a value this setting takes' });
    }
    const was = r[4] === undefined ? all[r[1]] : all[r[1]][r[4]];
    let to = it.type === 'switch' && typeof was === 'boolean' ? value === 'on' : it.type === 'switch' && (was === 'true' || was === 'false') ? String(value === 'on') : typeof was === 'number' ? n : value;
    if (r[4] !== undefined) { const list = all[r[1]].slice(); list[r[4]] = to; to = list; }
    luna.call(S + 'setSystemSettings', { category: r[0], settings: { [r[1]]: to } }, (a) => {
      if (a.returnValue && r[1] === 'pictureMode') mode.chosen(to);
      cb(a.returnValue ? { ok: true } : { ok: false, error: a.errorText || 'The TV refused it' });
    });
  });
}
module.exports = { page, set, item, say, PAGES };
