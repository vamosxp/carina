'use strict';
// The weather of the place chosen, from Open-Meteo (CC BY 4.0, no key).
const web = require('./web');

const API = 'https://api.open-meteo.com/v1/forecast';
const FIND = 'https://geocoding-api.open-meteo.com/v1/search';
const FRESH_MS = 20 * 60 * 1000, RETRY_MS = 2 * 60 * 1000;
// WMO weather codes, up to and including each.
const SKY = [[0, 'Clear'], [1, 'Mostly clear'], [2, 'Partly cloudy'], [3, 'Cloudy'], [48, 'Fog'], [57, 'Drizzle'], [67, 'Rain'], [77, 'Snow'], [82, 'Showers'], [86, 'Snow showers'], [99, 'Thunderstorm']];
let now = null, asked = 0, asking = false, forPlace = '';

function sky(code, day) {
  const s = SKY.find((k) => code <= k[0]);
  return !s ? '' : code === 0 && day ? 'Sunny' : s[1];
}
function read(r, ms) {
  const c = r && r.current, h = r && r.hourly, d = r && r.daily;
  if (!c || typeof c.temperature_2m !== 'number') return null;
  const hours = [];
  ((h && h.time) || []).forEach((at, i) => {
    if (at * 1000 > ms && hours.length < 5) hours.push({ at: at * 1000, temp: h.temperature_2m[i], rain: (h.precipitation_probability || [])[i] });
  });
  const first = (k) => (d && d[k] ? d[k][0] : null);
  return { temp: c.temperature_2m, feels: c.apparent_temperature, sky: sky(c.weather_code, c.is_day), hours,
    high: first('temperature_2m_max'), low: first('temperature_2m_min'), rain: first('precipitation_probability_max') };
}
// The last known, at once; a stale one is asked for again meanwhile.
function get(place) {
  if (!place) return null;
  const key = place.lat + ',' + place.lon, ms = Date.now();
  if (key !== forPlace) { forPlace = key; now = null; asked = 0; asking = false; }
  if (!asking && ms - asked > (now ? FRESH_MS : RETRY_MS)) {
    asking = true; asked = ms;
    web.json(API + '?latitude=' + place.lat + '&longitude=' + place.lon + '&timezone=auto&timeformat=unixtime&forecast_days=2' +
      '&current=temperature_2m,apparent_temperature,weather_code,is_day&hourly=temperature_2m,precipitation_probability&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max',
    1 << 18, (err, r) => {
      if (key !== forPlace) return;
      asking = false;
      const got = err ? null : read(r, Date.now());
      if (got) now = got;
      else { asked = Date.now() - FRESH_MS + RETRY_MS; console.log('weather: ' + (err ? err.message : 'no reading')); }
    });
  }
  return now && Object.assign({ name: place.name }, now);
}
function find(name, cb) {
  web.json(FIND + '?count=1&name=' + encodeURIComponent(name), 1 << 16, (err, r) => {
    const p = !err && r && r.results && r.results[0];
    cb(p ? { name: String(p.name), lat: p.latitude, lon: p.longitude } : null, err);
  });
}
module.exports = { get, find, read };
