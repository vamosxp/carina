'use strict';
// webOS's message bus, through luna-send: call() asks once, watch() keeps asking.
const { execFile, spawn } = require('child_process');

function call(address, params, cb) {
  execFile('/usr/bin/luna-send', ['-n', '1', 'luna://' + address, JSON.stringify(params || {})], { timeout: 10000, maxBuffer: 16 << 20 }, (err, out) => {
    let reply = null;
    try { reply = JSON.parse(out); } catch (e) { /* no answer */ }
    if (cb) cb(reply || { returnValue: false, errorText: 'no answer' });
  });
}

// One reply a line, for as long as the TV gives them; asked again if it stops.
function watch(address, params, cb) {
  let left = '';
  const child = spawn('/usr/bin/luna-send', ['-i', 'luna://' + address, JSON.stringify(Object.assign({ subscribe: true }, params))], { stdio: ['ignore', 'pipe', 'ignore'] });
  child.stdout.setEncoding('utf8');
  child.stdout.on('data', (d) => {
    const lines = (left + d).split('\n');
    left = lines.pop();
    for (const line of lines) {
      let reply;
      try { reply = JSON.parse(line); } catch (e) { continue; }
      cb(reply);
    }
  });
  child.on('error', () => {});
  child.on('close', () => setTimeout(watch, 5000, address, params, cb));
}

module.exports = { call, watch };
