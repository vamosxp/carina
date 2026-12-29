/*
 * What opens over a picture: Sources, for the Source key or a source just
 * plugged in, and Settings, for the Settings key. An overlay window, as the
 * app's own window can't lie over HDMI. The service keeps it loaded ahead.
 * The panel's pages are service/panel.js's lines, as the app reads them.
 */
(function () {
  'use strict';
  var sys = window.webOSSystem || window.PalmSystem || {};
  var $ = function (id) { return document.getElementById(id); };
  var mode = '', idle = 0, turn = 0;
  var IDLE = { sources: 8000, new: 12000, settings: 90000 };

  // fn(reply) is called only while the same window is open.
  function ask(path, body, fn) {
    var r = new XMLHttpRequest(), mine = turn;
    r.open(body ? 'POST' : 'GET', SERVICE + path + (path.indexOf('?') < 0 ? '?' : '&') + 'key=' + KEY);
    r.timeout = 15000;
    r.onloadend = function () { if (mine === turn && fn) fn(r.status === 200 ? r.responseText : null); };
    r.send(body ? JSON.stringify(body) : null);
  }
  function parsed(t) { try { return JSON.parse(t); } catch (e) { return null; } }
  function make(tag, name, text) { var e = document.createElement(tag); if (name) e.className = name; if (text !== undefined) e.textContent = text; return e; }

  function stay() { clearTimeout(idle); idle = setTimeout(close, IDLE[mode] || 8000); }
  function show(what) {
    turn++; mode = what;
    $('sources').classList.toggle('on', what !== 'settings');
    $('panel').classList.toggle('on', what === 'settings');
    if (sys.activate) sys.activate();
    stay();
  }
  function close() {
    var mine = ++turn;
    clearTimeout(idle); send(); mode = '';
    $('sources').classList.remove('on'); $('panel').classList.remove('on');
    // Closed, not hidden: a hidden window keeps the keys, and Home its rows away. The service loads it again.
    ask('/closed', {});
    setTimeout(function () { if (mine === turn) window.close(); }, 260);
  }

  /* Sources */
  var list = [], at = 0;
  function drawSources(front) {
    var box = $('sources');
    box.textContent = '';
    list.forEach(function (d, i) {
      var t = make('div', 'tile' + (i === at ? ' lit' : '') + (d.app === front ? ' now' : '')), img = make('img');
      t.setAttribute('role', 'option'); t.setAttribute('aria-selected', i === at);
      img.src = 'icon/' + d.kind + '.png'; img.alt = '';
      t.appendChild(img); t.appendChild(make('b', '', d.name)); t.appendChild(make('span', '', d.about));
      t.onmouseenter = function () { if (at !== i) aim(i); };
      t.onclick = function () { at = i; choose(); };
      box.appendChild(t);
    });
  }
  function aim(i) {
    var tiles = $('sources').children;
    if (!list.length) return;
    i = (i + list.length) % list.length;
    if (tiles[at]) { tiles[at].classList.remove('lit'); tiles[at].setAttribute('aria-selected', false); }
    at = i; tiles[i].classList.add('lit'); tiles[i].setAttribute('aria-selected', true); stay();
  }
  // wanted: the source just plugged in, or none.
  function openSources(wanted) {
    show(wanted ? 'new' : 'sources');
    ask('/sources', null, function (t) {
      var r = parsed(t), want;
      if (!r || !r.sources.length) return close();
      list = r.sources;
      // The one on screen is where a look begins; the one beside it is what is wanted.
      want = list.findIndex(function (d) { return wanted ? d.id === wanted : d.app === r.front; });
      if (wanted && want < 0) return close();
      at = Math.max(0, want); drawSources(r.front);
    });
  }
  function choose() {
    var d = list[at];
    if (d) ask('/open', { kind: 'dev', id: d.id });
    close();
  }

  /* Settings */
  var ROW = 82, ROOM = 674;
  var way = [], items = [], sel = 0, owner = null, pending = null, sending = 0, field = null;
  function said(t) { $('about').textContent = t; }
  function readPage(text) {
    items = [];
    var title = '';
    text.split('\n').forEach(function (l) {
      var p = l.split('|');
      if (p[0] === 'page') title = p[1];
      else if (p[0] === 'item') items.push({ type: p[1], id: p[2], title: p[3], shown: p[4], value: p[5], min: Number(p[6]), max: Number(p[7]), off: !!p[8], desc: p[9] || '', opts: [] });
      else if (p[0] === 'opt' && items.length) items[items.length - 1].opts.push({ value: p[1], label: p[2] });
    });
    drawPage(title);
  }
  function drawPage(title) {
    var box = $('items'), lens = $('lens');
    $('head').textContent = title;
    box.textContent = ''; box.appendChild(lens); lens.className = 'lit';
    items.forEach(function (it, i) {
      it.el = make('div'); drawItem(it);
      it.el.onmouseenter = function () { if (sel !== i && !field) select(i); };
      it.el.onclick = function () { if (!field) { sel = i; act(); } };
      box.appendChild(it.el);
    });
    box.classList.remove('busy');
    select(Math.min(way[way.length - 1].at, items.length - 1));
  }
  function drawItem(it) {
    var e = it.el, s;
    e.className = 'item ' + it.type + (it.off ? ' off' : ''); e.textContent = '';
    e.appendChild(make('b', '', it.title));
    if (it.type === 'switch') e.appendChild(make('div', 'switch' + (it.value === 'on' ? ' yes' : '')));
    else if (it.type === 'page') e.appendChild(make('i', '', '›'));
    else if (it.type === 'pick') e.appendChild(make('i', '', it.value === 'on' ? '●' : ''));
    else e.appendChild(make('i', '', it.shown));
    if (it.type === 'number') {
      s = make('div', 'slide'); s.appendChild(make('u')); s.firstChild.style.width = (it.max > it.min ? (it.value - it.min) / (it.max - it.min) * 100 : 0) + '%'; e.appendChild(s);
    }
  }
  function select(i) {
    var most = Math.max(0, items.length * ROW - ROOM);
    sel = Math.max(0, i); way[way.length - 1].at = sel;
    $('lens').style.transform = 'translateY(' + sel * ROW + 'px)';
    $('items').style.transform = 'translateY(' + -Math.max(0, Math.min(most, sel * ROW - ROOM / 2 + ROW / 2)) + 'px)';
    said(items[sel] ? items[sel].desc : ''); stay();
  }
  function load() {
    var page = way[way.length - 1].page;
    owner = null; $('items').classList.add('busy');
    ask('/settings?page=' + encodeURIComponent(page), null, function (t) {
      if (!way.length || way[way.length - 1].page !== page || pending) return;
      if (t) readPage(t); else { $('items').classList.remove('busy'); said('The TV did not answer'); }
    });
  }
  // A change goes out once the keys pause, and the page is read again for what it changed.
  function change(it, value, shown) {
    if (pending && pending.id !== it.id) send();
    it.value = value; it.shown = shown === undefined ? value : shown; drawItem(it);
    pending = { id: it.id, value: value }; clearTimeout(sending); sending = setTimeout(send, 300); stay();
  }
  function send() {
    var p = pending;
    clearTimeout(sending); pending = null;
    if (p) post(p.id, p.value);
  }
  function post(id, value) {
    ask('/settings', { id: id, value: value }, function (t) {
      var r = parsed(t);
      if (mode !== 'settings' || pending || field) return;
      load();
      if (!r || !r.ok) setTimeout(function () { said((r && r.error) || 'The TV did not answer'); }, 600);
    });
  }
  function back() {
    send();
    if (way.length < 2) return close();
    way.pop(); load();
  }
  function options(it) {
    var title = it.title, now = it.opts.findIndex(function (o) { return o.value === it.value; });
    owner = it.id; way.push({ page: way[way.length - 1].page, at: Math.max(0, now) });
    items = it.opts.map(function (o) { return { type: 'pick', id: o.value, title: o.label, value: o.value === it.value ? 'on' : '', desc: '' }; });
    drawPage(title);
  }
  function type(it) {
    field = make('input'); field.value = it.value; field.maxLength = 60;
    it.el.replaceChild(field, it.el.lastChild); field.focus();
    field.onkeydown = function (e) { stay(); if (e.keyCode === 13) done(true); else if (e.keyCode === 461 || e.keyCode === 27) done(false); else return; e.stopPropagation(); e.preventDefault(); };
    field.onblur = function () { done(true); };
    function done(keep) {
      var v = field && field.value;
      if (!field) return;
      field = null;
      if (keep && v !== it.value) post(it.id, v);
      drawItem(it);
    }
  }
  function act() {
    var it = items[sel], id = owner;
    if (!it) return;
    if (it.off) return said(it.desc);
    if (it.type === 'page') { send(); way.push({ page: it.id, at: 0 }); load(); }
    else if (it.type === 'choice') { send(); options(it); }
    else if (it.type === 'pick') { way.pop(); post(id, it.id); }
    else if (it.type === 'switch') change(it, it.value === 'on' ? 'off' : 'on');
    else if (it.type === 'text') type(it);
    else if (it.type === 'do') {
      post(it.id, 'on');
      // Another window comes for these.
      if (/^(go:|open:|saverNow|screenOff|powerOff)/.test(it.id)) close();
    }
  }
  function nudge(d, held) {
    var it = items[sel], i, v;
    if (!it) return;
    if (['number', 'choice', 'switch'].indexOf(it.type) < 0) { if (d < 0) back(); return; }
    if (it.off) return said(it.desc);
    if (it.type === 'switch') return change(it, d > 0 ? 'on' : 'off');
    if (it.type === 'choice') {
      i = it.opts.findIndex(function (o) { return o.value === it.value; }) + d;
      if (it.opts[i]) change(it, it.opts[i].value, it.opts[i].label);
      return;
    }
    v = Math.max(it.min, Math.min(it.max, Number(it.value) + d * (held && it.max - it.min > 40 ? 5 : 1)));
    change(it, String(v));
  }
  function openSettings() { show('settings'); way = [{ page: 'root', at: 0 }]; pending = null; field = null; load(); }

  document.addEventListener('keydown', function (e) {
    var k = e.keyCode;
    if (!mode) return;
    e.preventDefault(); stay();
    if (k === 461 || k === 27) { if (mode === 'settings') back(); else close(); }
    else if (mode !== 'settings') { if (k === 37) aim(at - 1); else if (k === 39) aim(at + 1); else if (k === 13 && !e.repeat) choose(); }
    else if (k === 38) { if (sel) select(sel - 1); } else if (k === 40) { if (sel < items.length - 1) select(sel + 1); }
    else if (k === 37) nudge(-1, e.repeat); else if (k === 39) nudge(1, e.repeat); else if (k === 13 && !e.repeat) act();
  });
  function opened(p) {
    if (!p || !p.show) return;
    if (p.show === 'sources') { if (mode === 'sources' || mode === 'new') aim(at + 1); else openSources(); }
    else if (p.show === 'new') { if (mode !== 'settings') openSources(p.id); }
    else if (p.show === 'settings') { if (mode === 'settings') close(); else openSettings(); }
  }
  document.addEventListener('webOSRelaunch', function (e) { opened(e.detail); });
  opened(parsed(sys.launchParams || '{}'));
}());
