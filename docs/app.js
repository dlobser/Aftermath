// app.js - the manual's front end.
//
// Plain JavaScript, no build step and no dependencies. The interpreter runs in
// worker.js; this file draws the pages and talks to it.
/* global TOUR */
(function () {
  'use strict';

  const REPO = 'https://github.com/dlobser/Aftermath';
  const V = '?v=' + (document.documentElement.dataset.version || '1'); // set in index.html; change it with each release
  const view = document.getElementById('view');
  const engineEl = document.getElementById('engine');

  // ---------------------------------------------------------------- helpers
  const esc = (s) => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
  function el(tag, attrs, ...kids) {
    const n = document.createElement(tag);
    for (const k in attrs || {}) {
      const v = attrs[k];
      if (v === false || v == null) continue;
      if (k === 'class') n.className = v;
      else if (k === 'html') n.innerHTML = v;
      else if (k.startsWith('on')) n.addEventListener(k.slice(2), v);
      else n.setAttribute(k, v === true ? '' : v);
    }
    for (const kid of kids.flat()) if (kid != null && kid !== false) n.append(kid.nodeType ? kid : document.createTextNode(kid));
    return n;
  }
  const cache = new Map();
  function load(url, kind) {
    if (!cache.has(url)) {
      cache.set(url, fetch(url + V).then((r) => {
        if (!r.ok) throw new Error(url + ': ' + r.status);
        return kind === 'text' ? r.text() : r.json();
      }));
    }
    return cache.get(url);
  }
  function download(name, data, type) {
    const a = el('a', { href: URL.createObjectURL(new Blob([data], { type: type || 'application/octet-stream' })), download: name });
    document.body.append(a); a.click(); a.remove();
    setTimeout(() => URL.revokeObjectURL(a.href), 5000);
  }
  const store = {
    get(k) { try { return localStorage.getItem('aftermath.' + k); } catch (e) { return null; } },
    set(k, v) { try { localStorage.setItem('aftermath.' + k, v); } catch (e) { /* private mode */ } },
  };

  // ------------------------------------------------- Aftermath highlighting
  // Mirrors the lexer closely enough for reading: \ and # start comments,
  // strings take either quote, a leading colon defines, arrows store.
  function highlight(code) {
    let out = '';
    for (const line of code.split('\n')) {
      let i = 0;
      const n = line.length;
      while (i < n) {
        const ch = line[i];
        if (ch === '\\' || ch === '#') { out += '<span class="tok-c">' + esc(line.slice(i)) + '</span>'; i = n; break; }
        if (ch === '"' || ch === "'") {
          let j = line.indexOf(ch, i + 1);
          j = j < 0 ? n : j + 1;
          out += '<span class="tok-s">' + esc(line.slice(i, j)) + '</span>'; i = j; continue;
        }
        if (ch === ' ' || ch === '\t') { out += ch; i++; continue; }
        if ('{}[]'.includes(ch)) { out += '<span class="tok-b">' + ch + '</span>'; i++; continue; }
        let j = i;
        while (j < n && !' \t{}[]"\'\\'.includes(line[j])) j++;
        if (j === i) j = i + 1;
        const w = line.slice(i, j);
        let cls = '';
        if (/^::?[^:]/.test(w)) cls = 'tok-d';
        else if (/^[-+]?(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?$/.test(w) || w === '.') cls = 'tok-n';
        else if (/^(-->>?|=>>?|[-+*\/]>>?|->>?|[<>^][A-Za-z_.]\S*)$/.test(w)) cls = 'tok-a';
        else if (/^(if|ifelse|repeat|for|forall|while|case|load|class|obj|begin|end|root)$/.test(w)) cls = 'tok-k';
        out += cls ? '<span class="' + cls + '">' + esc(w) + '</span>' : esc(w);
        i = j;
      }
      out += '\n';
    }
    return out;
  }

  // An editable code box: a transparent textarea over a highlighted copy.
  function makeEditor(code, opts) {
    opts = opts || {};
    const pre = el('pre', { 'aria-hidden': 'true' });
    const ta = el('textarea', { spellcheck: 'false', autocapitalize: 'off', autocomplete: 'off', autocorrect: 'off', 'aria-label': opts.label || 'Aftermath program' });
    const box = el('div', { class: 'editor' }, pre, ta);
    let errLine = 0;
    function paint() {
      let html = highlight(ta.value);
      if (errLine) {
        const lines = html.split('\n');
        if (lines[errLine - 1] !== undefined) lines[errLine - 1] = '<span class="errline">' + (lines[errLine - 1] || ' ') + '</span>';
        html = lines.join('\n');
      }
      pre.innerHTML = html;
      if (opts.autosize) box.style.height = (Math.max(1, ta.value.split('\n').length) * 1.5 * 0.8 + 1.7) + 'rem';
    }
    ta.value = code;
    ta.addEventListener('input', () => { errLine = 0; paint(); if (opts.onChange) opts.onChange(ta.value); });
    ta.addEventListener('scroll', () => { pre.scrollTop = ta.scrollTop; pre.scrollLeft = ta.scrollLeft; });
    ta.addEventListener('keydown', (e) => {
      if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); if (opts.onRun) opts.onRun(); }
      else if (e.key === 'Tab' && !e.shiftKey && !e.altKey && !e.ctrlKey) {
        e.preventDefault();
        const s = ta.selectionStart;
        ta.setRangeText('   ', s, ta.selectionEnd, 'end');
        ta.dispatchEvent(new Event('input'));
      }
    });
    paint();
    return {
      el: box,
      get value() { return ta.value; },
      set value(v) { ta.value = v; errLine = 0; paint(); ta.scrollTop = 0; },
      markError(n) { errLine = n; paint(); },
      focus() { ta.focus(); },
    };
  }

  // ------------------------------------------------------------ the engine
  const engine = (function () {
    let worker = null, seq = 0, state = 'starting';
    const waiting = new Map();
    let readyResolve, readyReject;
    const ready = new Promise((res, rej) => { readyResolve = res; readyReject = rej; });
    ready.catch(() => {});
    function status(s, text) {
      state = s;
      engineEl.className = 'engine ' + s;
      engineEl.textContent = text;
    }
    function start() {
      try { worker = new Worker('worker.js' + V); }
      catch (e) { status('failed', 'interpreter unavailable'); readyReject(e); return; }
      worker.onmessage = (ev) => {
        const m = ev.data;
        if (m.type === 'ready') { status('ready', m.banner ? m.banner.replace(/^Welcome to the /, '').replace(/[()]/g, '') + ' ready' : 'ready'); readyResolve(); }
        else if (m.type === 'failed') { status('failed', 'interpreter failed to start'); readyReject(new Error(m.error)); }
        else if (m.type === 'out') { const w = waiting.get(m.id); if (w && w.onOut) w.onOut(m.text); }
        else if (m.type === 'done' || m.type === 'data') {
          const w = waiting.get(m.id);
          waiting.delete(m.id);
          if (!waiting.size && state === 'busy') status('ready', 'ready');
          if (w) w.resolve(m);
        }
      };
      worker.onerror = (e) => { status('failed', 'interpreter failed to start'); readyReject(new Error(e.message || 'worker error')); };
    }
    function call(msg, onOut) {
      return ready.then(() => new Promise((resolve) => {
        msg.id = ++seq;
        waiting.set(msg.id, { resolve, onOut });
        if (msg.type === 'run') status('busy', 'running…');
        worker.postMessage(msg);
      }));
    }
    start();
    return {
      ready,
      run: (code, opts) => call({ type: 'run', code, fresh: !!(opts && opts.fresh) }, opts && opts.onOut),
      read: (name) => call({ type: 'read', name }),
      addFile: (name, data) => ready.then(() => worker.postMessage({ type: 'file', name, data })),
      removeFile: (name) => ready.then(() => worker.postMessage({ type: 'unfile', name })),
      // Stop a runaway program: the only way is to replace the worker.
      get busy() { return state === 'busy'; },
    };
  })();

  // ---------------------------------------------------------- run results
  let svgSeq = 0;
  function inlineSvg(svg) {
    const p = 'p' + (++svgSeq) + '-';
    return svg.replace(/\bid="/g, 'id="' + p).replace(/url\(#/g, 'url(#' + p).replace(/href="#/g, 'href="#' + p);
  }
  function consoleHtml(text) {
    return esc(text).split('\n').map((l) =>
      /^(I haven't the foggiest|Stack type error|I can not make any sense|"[^"]*" has already been defined|Error)/.test(l) || /^\s*Stack (under|over)flow/i.test(l)
        ? '<span class="err">' + l + '</span>' : l).join('\n');
  }
  function stackEl(stack) {
    const box = el('div', { class: 'stack' }, el('h5', {}, 'Stack'));
    if (!stack.length) box.append(el('div', { class: 'empty' }, 'empty'));
    else box.append(el('ol', {}, stack.map((item, k) => el('li', {}, el('span', {}, String(k)), el('b', {}, item)))));
    return box;
  }
  function plotsEl(plots) {
    const box = el('div', { class: 'plots' });
    for (const p of plots) {
      if (p.error && !p.pages.length) {
        box.append(el('div', { class: 'plot-error' }, 'The plot "' + p.name + '" could not be drawn: ' + p.error));
        continue;
      }
      p.pages.forEach((pg, k) => {
        const label = p.name + (p.pages.length > 1 ? ', page ' + (k + 1) + ' of ' + p.pages.length : '');
        const fig = el('figure', { class: 'plot' });
        fig.append(el('div', { html: inlineSvg(pg.shown || pg.svg), role: 'img', 'aria-label': 'Plot: ' + label }));
        fig.append(el('figcaption', {},
          el('span', {}, label + (p.error ? ' (drawing stopped early: ' + p.error + ')' : '')),
          el('button', { class: 'btn quiet', title: 'The whole page, as it would print', onclick: () => download(p.name + (p.pages.length > 1 ? '-' + (k + 1) : '') + '.svg', pg.svg, 'image/svg+xml') }, 'Save SVG'),
          el('button', { class: 'btn quiet', title: 'The PostScript that Aftermath wrote', onclick: () => download(p.name + (p.eps ? '.eps' : '.ps'), p.ps, 'application/postscript') }, p.eps ? 'Save EPS' : 'Save PostScript')));
        box.append(fig);
      });
    }
    return box;
  }
  function tidyOutput(text) {
    // "Interpreting ..." lines are the library announcing each file it loads.
    return text.split('\n').filter((l) => !/^Interpreting "\.*[\w.]+"\s*$/.test(l)).join('\n').replace(/\n{3,}/g, '\n\n');
  }
  function infoLine(r) {
    const bits = [];
    if (r.fatal) bits.push('The interpreter could not run this: ' + r.fatal);
    else if (r.ended) bits.push('The session ended; the next run starts a new one.');
    else if (!r.ok) bits.push(r.line ? 'Stopped at line ' + r.line + '.' : 'Stopped.');
    else bits.push('Finished');
    if (!r.fatal) bits.push((r.ms < 1000 ? r.ms + ' ms' : (r.ms / 1000).toFixed(1) + ' s'));
    return el('div', { class: 'runinfo' }, bits.join(r.ok ? ' in ' : ' '));
  }

  // ------------------------------------------------------------------ data
  const data = {
    examples: () => load('examples/index.json'),
    example: (id) => load('examples/' + id + '.am', 'text'),
    reference: () => load('reference.json'),
    library: () => load('library.json'),
  };

  // ------------------------------------------------------------------ home
  async function home() {
    document.title = 'Aftermath: a living manual';
    view.replaceChildren(
      el('section', { class: 'hero' },
        el('div', {},
          el('div', { class: 'kicker' }, 'A stack language for shock, vibration and statistics'),
          el('h1', {}, 'Aftermath, in the browser, with its manual'),
          el('p', { class: 'lede' }, 'Aftermath is a programming language by Greg Lobser for analysing measured data: time histories, spectra, shock response, statistics and the plots that go with them. This page runs the real interpreter. Every example can be changed and run again.'),
          el('div', { class: 'cta' },
            el('a', { class: 'btn primary', href: '#/tour' }, 'Take the tour'),
            el('a', { class: 'btn', href: '#/examples' }, 'See the examples'),
            el('a', { class: 'btn', href: '#/ref' }, 'Look up a word'))),
        el('figure', { class: 'hero-plot' },
          el('a', { href: '#/play/bike-ride' }, el('img', { src: 'examples/thumbs/bike-ride.svg', alt: 'Three plots from the mountain bike example: an acceleration time history, its power spectral density and its shock response spectrum', style: 'display:block;width:100%;height:auto' })),
          el('figcaption', {}, 'Drawn by Aftermath’s own plotting code. Open it and change the trail.'))),
      el('section', { class: 'facts', id: 'facts' }),
      el('section', { class: 'doors' },
        el('a', { class: 'door', href: '#/tour' }, el('h3', {}, 'Tour'), el('p', {}, 'Eight short chapters, from the stack to classes and plots. Every code box runs.')),
        el('a', { class: 'door', href: '#/play' }, el('h3', {}, 'Workbench'), el('p', {}, 'An editor, the console, the stack and the plots side by side. Bring your own data files.')),
        el('a', { class: 'door', href: '#/library' }, el('h3', {}, 'Library'), el('p', {}, 'The class files that hold most of the analysis, with constructors and source.'))));
    const [ref, lib] = await Promise.all([data.reference(), data.library()]);
    const documented = ref.filter((r) => r.documented).length;
    const facts = document.getElementById('facts');
    if (!facts) return;
    const fact = (n, text) => el('div', { class: 'fact' }, el('b', {}, n.toLocaleString('en-US')), el('span', {}, text));
    facts.replaceChildren(
      fact(ref.length, 'built-in commands in the reference'),
      fact(documented, 'documented by the author in the C source'),
      fact(ref.length - documented, 'drafted here from reading the code, and marked as drafts'),
      fact(lib.reduce((n, f) => n + f.classes.length, 0), 'classes in ' + lib.length + ' library files'));
  }

  // ------------------------------------------------------------------ tour
  let tourSession = { chapter: null, ran: -1 };
  function tour(id) {
    const chapters = TOUR;
    const k = Math.max(0, chapters.findIndex((c) => c.id === id));
    const ch = chapters[k];
    document.title = ch.title + ' · Aftermath tour';
    tourSession = { chapter: ch.id, ran: -1 };
    const side = el('nav', { class: 'side', 'aria-label': 'Tour chapters' }, el('h4', {}, 'Tour'),
      chapters.map((c, n) => el('a', { href: '#/tour/' + c.id, 'aria-current': c === ch ? 'true' : null }, (n + 1) + '. ' + c.title)));
    const body = el('article', { class: 'page prose' }, el('div', { class: 'kicker' }, 'Chapter ' + (k + 1) + ' of ' + chapters.length), el('h1', {}, ch.title));
    const cells = [];
    for (const part of ch.parts) {
      if (part.code === undefined) { body.append(el('div', { html: part.html })); continue; }
      const n = cells.length;
      const result = el('div', { class: 'result' });
      const ed = makeEditor(part.code, { autosize: true, onRun: () => runCell(n), label: 'Tour example ' + (n + 1) });
      const runBtn = el('button', { class: 'btn primary', onclick: () => runCell(n) }, 'Run');
      const cell = el('div', { class: 'cell' }, ed.el,
        el('div', { class: 'cell-bar' },
          el('span', { class: 'hint' }, part.stops ? 'This one is meant to stop with an error.' : ''),
          el('button', { class: 'btn quiet', title: 'Put the text back as it was', onclick: () => { ed.value = part.code; } }, 'Reset'),
          runBtn),
        result);
      cells.push({ ed, result, runBtn });
      body.append(cell);
    }
    async function runCell(n) {
      if (tourSession.chapter !== ch.id) return;
      // Earlier boxes set things up; run any that have not been run yet.
      for (let j = tourSession.ran + 1; j < n; j++) await engine.run(cells[j].ed.value, { fresh: j === 0 });
      const c = cells[n];
      c.runBtn.disabled = true;
      let text = '';
      const pre = el('pre', { class: 'console' });
      c.result.replaceChildren(pre);
      const r = await engine.run(c.ed.value, { fresh: n === 0 && tourSession.ran < 0, onOut: (t) => { text += t; pre.innerHTML = consoleHtml(tidyOutput(text)); } });
      tourSession.ran = Math.max(tourSession.ran, n);
      c.runBtn.disabled = false;
      const shown = tidyOutput(text).trim();
      c.result.replaceChildren();
      if (shown) { pre.innerHTML = consoleHtml(shown); c.result.append(pre); }
      if (r.plots.length) c.result.append(plotsEl(r.plots));
      if (!r.ended) c.result.append(stackEl(r.stack));
      c.ed.markError(r.ok ? 0 : r.line);
    }
    body.append(el('div', { class: 'pager' },
      k > 0 ? el('a', { href: '#/tour/' + chapters[k - 1].id }, '← ' + chapters[k - 1].title) : el('span'),
      k < chapters.length - 1 ? el('a', { href: '#/tour/' + chapters[k + 1].id }, chapters[k + 1].title + ' →') : el('a', { href: '#/examples' }, 'On to the examples →')));
    view.replaceChildren(el('div', { class: 'split' }, side, el('div', { class: 'body' }, body)));
  }

  // -------------------------------------------------------------- examples
  async function examples() {
    document.title = 'Examples · Aftermath';
    const list = await data.examples();
    view.replaceChildren(el('div', { class: 'page wide' },
      el('h1', {}, 'Examples'),
      el('p', { class: 'lede' }, 'Complete programs. Each opens in the workbench, where it can be changed and run. The measurements in them are synthetic, made inside the program and labelled as such; a real recording can be dropped in as a file.'),
      el('div', { class: 'gallery' }, list.map((x) => el('a', { class: 'card', href: '#/play/' + x.id },
        x.thumb ? el('div', { class: 'thumb' }, el('img', { src: 'examples/' + x.thumb, alt: '', loading: 'lazy', style: 'width:100%;height:100%;object-fit:cover;object-position:50% 62%' }))
          : el('div', { class: 'thumb none' }, x.stops ? 'I haven\'t the foggiest idea\nwhat "brew" means!' : ' 0: 25\n 1: 16\n 2: 9\n 3: 4\n 4: 1'),
        el('div', { class: 'meta' }, el('div', { class: 'tag' }, x.tag), el('h3', {}, x.title), el('p', {}, x.blurb)))))));
  }

  // ------------------------------------------------------------- workbench
  const bench = { code: null, id: null, history: [], files: [] };
  const STARTER = '\\ Type a program here and press Run (or Ctrl+Enter).\n\\ Each Run starts a new session. The prompt on the right keeps talking to it.\n\n2 3 + view\n';
  async function workbench(id) {
    document.title = 'Workbench · Aftermath';
    const list = await data.examples();
    if (id && list.some((x) => x.id === id) && bench.id !== id) {
      // The opening lines of an example file are its gallery card, not program text.
      bench.code = (await data.example(id)).replace(/^(\\ (title|tag|blurb|expect):.*\r?\n)+(\\\s*\r?\n)?/, '');
      bench.id = id;
    }
    if (bench.code == null) bench.code = store.get('code') || STARTER;

    const out = el('pre', { class: 'console', 'aria-live': 'polite' });
    const after = el('div');
    const filesBar = el('div', { class: 'files' });
    const ed = makeEditor(bench.code, { onRun: run, onChange: (v) => { bench.code = v; store.set('code', v); } });
    const runBtn = el('button', { class: 'btn primary', title: 'Run the program in a new session (Ctrl+Enter)', onclick: run }, 'Run');
    const pick = el('select', { 'aria-label': 'Load an example', onchange: () => { if (pick.value) location.hash = '#/play/' + pick.value; } },
      el('option', { value: '' }, 'Load an example…'), list.map((x) => el('option', { value: x.id, selected: x.id === bench.id }, x.title)));
    const fileInput = el('input', { type: 'file', multiple: true, style: 'display:none', onchange: addFiles });
    const prompt = el('input', { type: 'text', spellcheck: 'false', autocomplete: 'off', autocapitalize: 'off', 'aria-label': 'Type one line for the running session', placeholder: 'one more line for this session, then Enter' });
    let text = '', hist = bench.history.length;

    let plotBox = null;   // plots from the last Run stay up while the prompt is used
    function show(r, fromPrompt) {
      out.innerHTML = consoleHtml(tidyOutput(text));
      after.replaceChildren();
      if (!fromPrompt) plotBox = null;
      if (r) {
        if (r.plots.length) plotBox = plotsEl(r.plots);
        if (plotBox) after.append(plotBox);
        if (!r.ended && !r.fatal) after.append(stackEl(r.stack));
        if (fromPrompt) r.line = 0;
        after.append(infoLine(r));
        bench.files = r.files || [];
        paintFiles();
      }
      out.scrollTop = out.scrollHeight;
    }
    function paintFiles() {
      filesBar.replaceChildren(
        el('button', { class: 'btn quiet', title: 'Make a file from your computer available to the program, by name', onclick: () => fileInput.click() }, 'Add a data file'),
        fileInput,
        bench.files.length ? el('span', {}, 'In the session folder:') : el('span', {}, 'Files a program reads or writes live in the session, not on your disk.'),
        bench.files.map((f) => el('span', { class: 'chip', title: 'Save a copy (' + f.size + ' bytes)', role: 'button', tabindex: '0', onclick: async () => { const d = await engine.read(f.name); if (d.data) download(f.name, d.data); } }, f.name)));
    }
    async function addFiles() {
      for (const f of fileInput.files) {
        const buf = new Uint8Array(await f.arrayBuffer());
        await engine.addFile(f.name, buf);
        if (!bench.files.some((x) => x.name === f.name)) bench.files.push({ name: f.name, size: buf.length, yours: true });
      }
      fileInput.value = '';
      paintFiles();
    }
    async function run() {
      runBtn.disabled = true;
      text = '';
      show(null);
      const r = await engine.run(ed.value, { fresh: true, onOut: (t) => { text += t; out.innerHTML = consoleHtml(tidyOutput(text)); out.scrollTop = out.scrollHeight; } });
      runBtn.disabled = false;
      ed.markError(r.ok ? 0 : r.line);
      show(r);
    }
    prompt.addEventListener('keydown', async (e) => {
      if (e.key === 'ArrowUp') { if (hist > 0) prompt.value = bench.history[--hist]; e.preventDefault(); return; }
      if (e.key === 'ArrowDown') { hist = Math.min(bench.history.length, hist + 1); prompt.value = bench.history[hist] || ''; e.preventDefault(); return; }
      if (e.key !== 'Enter' || !prompt.value.trim()) return;
      const line = prompt.value;
      bench.history.push(line); hist = bench.history.length;
      prompt.value = '';
      text += (text && !text.endsWith('\n') ? '\n' : '') + 'am> ' + line + '\n';
      const r = await engine.run(line, { onOut: (t) => { text += t; } });
      show(r, true);
    });

    view.replaceChildren(el('div', { class: 'bench' },
      el('div', { class: 'bench-left' },
        el('div', { class: 'toolbar' }, pick, el('span', { class: 'spacer' }),
          el('button', { class: 'btn quiet', onclick: () => download((bench.id || 'program') + '.am', ed.value, 'text/plain') }, 'Save'),
          el('button', { class: 'btn quiet', onclick: () => { bench.id = null; bench.code = STARTER; ed.value = STARTER; store.set('code', STARTER); pick.value = ''; if (location.hash !== '#/play') history.replaceState(null, '', '#/play'); } }, 'New'),
          runBtn),
        ed.el, filesBar),
      el('div', { class: 'bench-right' }, out, after,
        el('div', { class: 'empty-state', id: 'bench-hint' }, 'Output, plots and the stack appear here.'),
        el('label', { class: 'prompt' }, el('span', {}, 'am>'), prompt))));
    paintFiles();
    const hint = document.getElementById('bench-hint');
    const obs = new MutationObserver(() => { hint.style.display = out.textContent || after.childNodes.length ? 'none' : ''; });
    obs.observe(out, { childList: true, characterData: true, subtree: true });
    obs.observe(after, { childList: true });
    if (id && bench.id === id) run();
  }

  // ------------------------------------------------------------- reference
  const CLASS_NOTES = {
    any: 'Words that work whatever is on the stack: stack handling, variables, control and the session itself.',
    boolean: 'Logic on true and false.',
    class: 'Making objects from classes.',
    file: 'Reading and writing files.',
    int: 'Integers.', real: 'Real numbers.', string: 'Text.', name: 'Names, as written with a leading $.',
    list: 'Lists, written in square brackets.',
    xary: 'Procedures, written in curly braces.',
    signal: 'Time histories: a start time, a time step and samples.',
    vector: 'Paired x and y values.',
    matrix: 'The older matrix type.', omatrix: 'Matrices.',
  };
  function docHtml(lines) {
    // The source text is hard-wrapped. Indented lines are examples or
    // layouts and keep their shape; the rest flows as paragraphs.
    const blocks = [];
    let para = [], pre = [];
    const flush = () => {
      if (para.length) blocks.push('<p>' + esc(para.join(' ')) + '</p>');
      if (pre.length) { while (pre.length && !pre[pre.length - 1].trim()) pre.pop(); if (pre.length) blocks.push('<pre>' + esc(pre.join('\n')) + '</pre>'); }
      para = []; pre = [];
    };
    for (const raw of lines) {
      const line = raw.replace(/\s+$/, '');
      if (!line.trim()) { if (pre.length) pre.push(''); else flush(); continue; }
      if (/^\s{2,}/.test(line) || /^\s*[-=|+]{3,}/.test(line)) { if (para.length) flush(); pre.push(line); }
      else { if (pre.length) flush(); para.push(line.trim()); }
    }
    flush();
    return blocks.join('');
  }
  function entryEl(r) {
    const head = el('div', { class: 'entry-head' },
      el('h3', {}, el('a', { href: '#/ref/' + r.class + '/' + encodeURIComponent(r.name) }, r.name)),
      el('span', { class: 'pill' }, r.class),
      r.draft ? el('span', { class: 'pill draft', title: 'Not documented in the source. Written for this manual from reading the C code.' }, 'draft') : null,
      el('span', { class: 'where', title: 'Where the C function ' + r.cfunc + ' is defined' }, r.file + ':' + r.line));
    const node = el('div', { class: 'entry', id: 'w-' + r.key }, head);
    if (r.stack.length) {
      node.append(el('div', { class: 'sig' }, r.stack.map((s) => el('div', {},
        s.in ? el('span', { class: 'in' }, s.in) : null,
        el('span', { class: 'w' }, s.word),
        s.out ? el('span', { class: 'out' }, s.out) : null,
        s.eq ? el('span', { class: 'arrow', title: 'Not left on the stack. The word = pushes it.' }, '=') : null,
        s.eq ? el('span', { class: 'out' }, s.eq) : null))));
    }
    if (r.doc.length) node.append(el('div', { class: 'doc', html: docHtml(r.doc) }));
    const rows = [];
    const add = (label, items) => items.forEach((p, k) => rows.push(el('tr', {}, el('td', {}, k ? '' : label), el('td', { class: 'n' }, p.name), el('td', { class: 't' }, p.type), el('td', {}, p.text || ''))));
    // Inputs are listed in the source in the order they are popped; show them
    // in the order they are written, to match the stack picture above.
    add('in', r.inputs.slice().reverse());
    add('out', r.outputs);
    add('=', r.equals || []);
    if (rows.length) node.append(el('table', { class: 'params' }, rows));
    if (r.draft) node.append(el('div', { class: 'draft-note' }, 'Draft text, written from the C source for this manual' + (r.confidence && r.confidence !== 'high' ? ' (less certain than most)' : '') + '. The author has not reviewed it.'));
    return node;
  }
  const refState = { q: '', filter: 'all' };
  async function reference(cls, name) {
    document.title = 'Reference · Aftermath';
    const ref = await data.reference();
    const classes = [...new Set(ref.map((r) => r.class))];
    const order = ['any', 'int', 'real', 'boolean', 'string', 'name', 'list', 'xary', 'signal', 'vector', 'omatrix', 'matrix', 'file', 'class'];
    classes.sort((a, b) => order.indexOf(a) - order.indexOf(b));
    if (cls && !classes.includes(cls)) cls = null;
    const target = name ? ref.find((r) => r.class === cls && r.name === name) : null;
    if (target) { refState.q = ''; refState.filter = 'all'; }

    const search = el('input', { class: 'search', type: 'search', placeholder: 'Search ' + ref.length + ' commands by name or description', value: refState.q, 'aria-label': 'Search the reference' });
    const count = el('div', { class: 'ref-count' });
    const listEl = el('div');
    const filterBtn = (id, label) => el('button', { class: 'btn quiet', 'data-f': id, onclick: () => { refState.filter = id; paint(); } }, label);
    const filters = el('div', { style: 'display:flex;gap:.2rem;margin-top:.5rem;flex-wrap:wrap' }, filterBtn('all', 'All'), filterBtn('source', 'Documented by the author'), filterBtn('draft', 'Drafts'));
    const side = el('nav', { class: 'side', 'aria-label': 'Classes' }, el('h4', {}, 'Type on the stack'),
      el('a', { href: '#/ref', 'aria-current': !cls ? 'true' : null }, 'Everything', el('span', { class: 'count' }, ref.length)),
      classes.map((c) => el('a', { href: '#/ref/' + c, 'aria-current': c === cls ? 'true' : null }, c, el('span', { class: 'count' }, ref.filter((r) => r.class === c).length))));

    let shown = 0, matches = [];
    function more() {
      const next = matches.slice(shown, shown + 60);
      listEl.querySelector('.more')?.remove();
      listEl.append(...next.map(entryEl));
      shown += next.length;
      if (shown < matches.length) listEl.append(el('div', { class: 'more' }, el('button', { class: 'btn', onclick: more }, 'Show more (' + (matches.length - shown) + ' left)')));
    }
    function paint() {
      const q = refState.q.trim().toLowerCase();
      matches = ref.filter((r) => (!cls || r.class === cls)
        && (refState.filter === 'all' || (refState.filter === 'draft') === !!r.draft)
        && (!q || r.name.toLowerCase().includes(q) || r.doc.join(' ').toLowerCase().includes(q)));
      if (q) {
        const rank = (r) => (r.name.toLowerCase() === q ? 0 : r.name.toLowerCase().startsWith(q) ? 1 : r.name.toLowerCase().includes(q) ? 2 : 3);
        matches.sort((a, b) => rank(a) - rank(b) || a.name.localeCompare(b.name));
      }
      if (target) { matches = [target, ...matches.filter((r) => r !== target)]; }
      for (const b of filters.children) b.style.background = b.dataset.f === refState.filter ? 'var(--code-bg)' : '';
      count.textContent = matches.length + (matches.length === 1 ? ' command' : ' commands') + (cls ? ' for ' + cls : '') + (cls && CLASS_NOTES[cls] && !q ? '. ' + CLASS_NOTES[cls] : '');
      listEl.replaceChildren();
      shown = 0;
      if (!matches.length) listEl.append(el('p', { class: 'loading' }, 'Nothing matches. In Aftermath’s words: I haven’t the foggiest idea what "' + refState.q + '" means!'));
      else more();
    }
    search.addEventListener('input', () => { refState.q = search.value; paint(); });
    view.replaceChildren(el('div', { class: 'split' }, side, el('div', { class: 'body' }, el('div', { class: 'page wide', style: 'padding-top:0' },
      el('div', { class: 'ref-top' }, search, filters, count), listEl))));
    paint();
  }

  // --------------------------------------------------------------- library
  async function library(file) {
    const lib = await data.library();
    const item = file ? lib.find((f) => f.file === file) : null;
    if (!item) {
      document.title = 'Library · Aftermath';
      const withClasses = lib.filter((f) => f.classes.length);
      const others = lib.filter((f) => !f.classes.length);
      const q = el('input', { class: 'search', type: 'search', placeholder: 'Filter by file or class name', 'aria-label': 'Filter the library' });
      const grid1 = el('div', { class: 'lib-list' }), grid2 = el('div', { class: 'lib-list' });
      const card = (f) => el('a', { class: 'lib-item', href: '#/library/' + f.file },
        el('b', {}, f.classes.length ? f.classes.map((c) => c.name).join(', ') : f.file.replace(/\.am$/, '')),
        el('span', {}, f.classes.length ? f.file + ' · ' + f.lines + ' lines' : (f.about[0] || f.lines + ' lines')));
      const paint = () => {
        const s = q.value.trim().toLowerCase();
        const hit = (f) => !s || f.file.toLowerCase().includes(s) || f.classes.some((c) => c.name.toLowerCase().includes(s));
        grid1.replaceChildren(...withClasses.filter(hit).map(card));
        grid2.replaceChildren(...others.filter(hit).map(card));
      };
      q.addEventListener('input', paint);
      paint();
      view.replaceChildren(el('div', { class: 'page wide' },
        el('h1', {}, 'Library'),
        el('p', { class: 'lede' }, 'Most of Aftermath’s analysis is written in Aftermath: ' + lib.length + ' files that define ' + lib.reduce((n, f) => n + f.classes.length, 0) + ' classes on top of the built-in commands. Load one with "ClassName" load. All of them are available in this page.'),
        q, el('h2', {}, 'Classes'), grid1, el('h2', {}, 'Scripts and helpers'), grid2));
      return;
    }
    document.title = item.file + ' · Aftermath library';
    const src = el('pre', { class: 'code' }, 'Loading…');
    const loadName = item.file.replace(/\.am$/, '');
    view.replaceChildren(el('div', { class: 'page wide' },
      el('div', { class: 'kicker' }, el('a', { href: '#/library' }, 'Library')),
      el('h1', { class: 'mono', style: 'font-size:1.6rem' }, item.file),
      item.about.length ? el('pre', { class: 'code', style: 'padding-left:0;color:var(--soft)' }, item.about.join('\n')) : null,
      item.classes.length ? el('div', {}, el('h2', {}, item.classes.length > 1 ? 'Classes' : 'Class'),
        el('table', { class: 'plain' }, el('tr', {}, el('th', {}, 'Class'), el('th', {}, 'Built on'), el('th', {}, 'To make one')),
          item.classes.map((c) => el('tr', {}, el('td', {}, el('code', {}, c.name)), el('td', {}, el('code', {}, c.parent)),
            el('td', {}, el('code', {}, (c.create ? c.create.replace(/\s*-+\s*$/, '').trim() + ' ' : '') + c.name + ' obj :name')))))) : null,
      el('h2', {}, 'Use it'),
      el('div', { class: 'cell static' }, el('pre', { class: 'code', html: highlight('"' + loadName + '" load') })),
      item.loads.length ? el('p', {}, 'Loads: ', item.loads.flatMap((l, k) => [k ? ', ' : '', lib.some((f) => f.file === l + '.am') ? el('a', { href: '#/library/' + l + '.am' }, l) : l])) : null,
      item.words.length ? el('div', {}, el('h2', {}, 'Names it defines'), el('div', { class: 'words' }, item.words.slice(0, 160).map((w) => el('code', {}, w)), item.words.length > 160 ? ' …' : '')) : null,
      el('h2', {}, 'Source'),
      el('div', { class: 'source' }, src)));
    try { src.innerHTML = highlight(await load('library/' + item.file, 'text')); }
    catch (e) { src.textContent = 'The source could not be loaded.'; }
  }

  // ----------------------------------------------------------------- about
  function about() {
    document.title = 'About · Aftermath';
    view.replaceChildren(el('article', { class: 'page prose', html: `
<div class="kicker">About this page</div>
<h1>A living manual</h1>
<p class="lede">Aftermath was written by Greg Lobser; its copyright dates run from 1991. This page is a gift to him: the user manual his own to-do list asks for, wrapped around the language itself.</p>

<h2>What is running</h2>
<p>The interpreter here is Aftermath 5.03, compiled from the original C source to WebAssembly. Not a line of that source was changed. The class library is the original too, loaded from the same <code>.am</code> files. When an example prints a number, Aftermath computed it; when an error says <i>I haven't the foggiest idea</i>, that is Aftermath talking.</p>
<p>Plots work the way they always have. The library writes PostScript, <code>psam</code> gathers the pieces behind a prolog, and something turns the result into a picture. On a workstation that something is Ghostscript. Here it is a small PostScript interpreter written for this page, which runs the original prolog and draws to SVG.</p>

<h2>Where the reference comes from</h2>
<p>The C source carries its own documentation in comments, which Aftermath's help system reads. The reference here is built from those comments: 564 of the 842 commands are in the author's words. The other 278 had no help text. Each of those was drafted by reading its C function, and each is marked <span class="pill draft">draft</span> so nobody mistakes it for the author's. Drafts can be wrong. They are there to be corrected.</p>

<h2>What is different in a browser</h2>
<ul>
<li>There is no shell. The commands the library sends to one (<code>psam</code>, <code>epsam</code>, <code>ps2pdf</code>, <code>rm</code>, <code>cp</code>, <code>mv</code>) are handled by the page. Anything else is skipped with a note.</li>
<li>Files live in the session, not on your disk. Add a data file in the workbench and a program can read it by name; files a program writes can be saved from the same bar.</li>
<li>Nothing can wait for the keyboard. A program that asks for input gets an empty line.</li>
<li>The interactive plotting classes that drive Gnuplot or Tk have nothing to talk to.</li>
<li>The measurements in the examples are synthetic. They are generated in the program, with a fixed random seed so the numbers repeat.</li>
</ul>

<h2>For the author</h2>
<p>Reading the source this closely turned up a list of things worth a look: a variable used before it is set here, a loop that cannot end there. They are collected, with file and line, in <a href="${REPO}/blob/main/NOTES-for-the-author.md">NOTES-for-the-author.md</a>. Two of them explain why <code>mavg</code> and a signal passed to <code>regression</code> give empty answers in this build.</p>

<h2>The parts</h2>
<p>Everything is in <a href="${REPO}">the repository</a>: the untouched source under <code>am501/</code>, the build scripts under <code>build/</code>, and this site under <code>docs/</code>. The site is static files with no dependencies, so it can be served from anywhere.</p>
<p>Aftermath is copyright 1991, 2000, 2015 Greg Lobser, and is published here with his permission.</p>` }));
  }

  // ---------------------------------------------------------------- router
  function route() {
    const parts = location.hash.replace(/^#\/?/, '').split('/').map(decodeURIComponent);
    const tab = parts[0] || 'home';
    for (const a of document.querySelectorAll('.tabs a')) {
      const on = a.dataset.tab === tab || (a.dataset.tab === 'examples' && false);
      if (on) a.setAttribute('aria-current', 'page'); else a.removeAttribute('aria-current');
    }
    const go = { home, tour: () => tour(parts[1]), examples, play: () => workbench(parts[1]), ref: () => reference(parts[1], parts.slice(2).join('/')), library: () => library(parts[1]), about }[tab] || home;
    Promise.resolve().then(go).then(() => {
      if (tab === 'ref' && parts[2]) return;
      window.scrollTo(0, 0);
    }).catch((e) => {
      view.replaceChildren(el('p', { class: 'loading' }, 'This page could not be loaded (' + (e && e.message ? e.message : e) + '). If you opened the file directly from disk, serve the folder over http instead.'));
    });
  }
  window.addEventListener('hashchange', route);
  engine.ready.catch(() => {
    if (location.protocol === 'file:') engineEl.textContent = 'needs http: open through a web server';
  });
  route();
})();
