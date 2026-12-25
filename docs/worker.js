// worker.js - hosts the Aftermath interpreter off the main thread.
//
// The page sends programs here; this worker runs them in the WebAssembly
// build of the interpreter, turns any plots into SVG, and sends back the
// printed output, the stack, and the pictures.
//
// Messages in:
//   { type: 'run',  id, code, fresh }   run a program (fresh = new session first)
//   { type: 'file', name, data }        make a data file available as /work/<name>
//   { type: 'read', id, name }          fetch a file the program wrote
// Messages out:
//   { type: 'ready', banner }
//   { type: 'out',  id, text }          printed output, in batches
//   { type: 'done', id, ok, line, stack, plots, files, ms, ended }
//   { type: 'data', id, name, data }
/* global createAftermath, AmSystem, PS */
// The page passes its version (?v=...) so that a new release is not mixed
// with files the browser cached from the last one.
const V = self.location.search || '';
importScripts('am.js' + V, 'am-system.js' + V, 'ps.js' + V);

let wasmModule = null;      // compiled once, instantiated per session
let prologs = null;
let session = null;
const userFiles = new Map(); // data files the user added, kept across sessions

let pending = [];
let currentId = null;
function emit(text) {
  pending.push(text);
  if (pending.length >= 400) flush();
}
function flush() {
  if (pending.length) { postMessage({ type: 'out', id: currentId, text: pending.join('\n') + '\n' }); pending = []; }
}

async function prepare() {
  if (wasmModule) return;
  const [wasm, psam, epsam] = await Promise.all([
    fetch('am.wasm' + V).then((r) => r.arrayBuffer()).then((b) => WebAssembly.compile(b)),
    fetch('prolog-psam.ps' + V).then((r) => r.text()),
    fetch('prolog-epsam.ps' + V).then((r) => r.text()),
  ]);
  wasmModule = wasm;
  prologs = { psam, epsam };
}

// Start a new interpreter: same as launching "am" in an empty directory.
async function newSession() {
  await prepare();
  const banner = [];
  let booting = true;
  const plots = [];
  const Module = await createAftermath({
    print: (s) => (booting ? banner.push(s) : emit(s)),
    printErr: (s) => (booting ? banner.push(s) : emit(s)),
    arguments: [],
    stdin: () => 10, // any keyboard read sees an empty line
    instantiateWasm(imports, done) {
      WebAssembly.instantiate(wasmModule, imports).then((inst) => done(inst, wasmModule));
      return {};
    },
    preRun: [(m) => {
      m.ENV.AMPATH = '/am/classes';
      m.FS.mkdir('/work');
      m.FS.chdir('/work');
      for (const [name, data] of userFiles) m.FS.writeFile('/work/' + name, data);
    }],
  });
  Module.amSystem = AmSystem.makeSystem(Module, {
    prologs,
    onPlot: (name, ps, eps) => plots.push({ name, ps, eps }),
    onUnknown: (cmd) => emit('[no shell in the browser: "' + cmd + '" was skipped]'),
  });
  const evalLine = Module.cwrap('am_eval', 'number', ['string']);
  evalLine('1000000 => ndisplay'); // no "press return for more" paging
  booting = false;
  session = { Module, evalLine, plots, banner: banner.filter((l) => /Welcome/.test(l)).join('').trim(), ended: false };
  return session;
}

function readStack(s) {
  const lines = [];
  const save = pending; pending = lines;
  try { s.Module._am_stack(); } catch (e) { /* leave empty */ }
  pending = save;
  return lines.map((l) => l.replace(/^\s*\d+:\s?/, ''));
}

function listFiles(s) {
  const FS = s.Module.FS, out = [];
  for (const name of FS.readdir('/work')) {
    if (name === '.' || name === '..') continue;
    const st = FS.stat('/work/' + name);
    if (FS.isFile(st.mode)) out.push({ name, size: st.size, yours: userFiles.has(name) });
  }
  return out;
}

async function run(msg) {
  const t0 = performance.now();
  currentId = msg.id;
  if (msg.fresh || !session || session.ended) await newSession();
  const s = session;
  s.plots.length = 0;
  let ok = true, line = 0, ended = false;
  const lines = msg.code.replace(/\r/g, '').split('\n');
  for (let n = 0; n < lines.length; n++) {
    try {
      if (!s.evalLine(lines[n])) { ok = false; line = n + 1; break; }
    } catch (e) {
      if (e && e.name === 'ExitStatus') { ended = true; s.ended = true; emit('[Aftermath has exited]'); }
      else { ok = false; line = n + 1; s.ended = true; emit('[the interpreter stopped unexpectedly: ' + (e && e.message ? e.message : e) + ']'); }
      break;
    }
  }
  flush();
  const plots = [];
  for (const p of s.plots) {
    let r;
    try { r = PS.render(p.ps, { eps: p.eps }); }
    catch (e) { r = { pages: [], error: String(e && e.message ? e.message : e), messages: [] }; }
    plots.push({ name: p.name, ps: p.ps, eps: p.eps, error: r.error,
      pages: r.pages.map((pg) => ({ svg: pg.svg, shown: p.eps ? pg.svg : PS.trim(pg) })) });
  }
  postMessage({
    type: 'done', id: msg.id, ok, line, ended,
    stack: s.ended ? [] : readStack(s),
    plots, files: s.ended ? [] : listFiles(s),
    ms: Math.round(performance.now() - t0),
  });
  currentId = null;
}

let chain = Promise.resolve();
onmessage = (ev) => {
  const msg = ev.data;
  if (msg.type === 'run') chain = chain.then(() => run(msg)).catch((e) => {
    flush();
    postMessage({ type: 'done', id: msg.id, ok: false, line: 0, stack: [], plots: [], files: [], ms: 0, fatal: String(e && e.message ? e.message : e) });
  });
  else if (msg.type === 'file') {
    userFiles.set(msg.name, msg.data);
    if (session && !session.ended) session.Module.FS.writeFile('/work/' + msg.name, msg.data);
  } else if (msg.type === 'unfile') {
    userFiles.delete(msg.name);
    if (session && !session.ended) { try { session.Module.FS.unlink('/work/' + msg.name); } catch (e) { /* not there */ } }
  } else if (msg.type === 'read') {
    let data = null;
    try { data = session.Module.FS.readFile('/work/' + msg.name); } catch (e) { /* missing */ }
    postMessage({ type: 'data', id: msg.id, name: msg.name, data });
  }
};

newSession().then((s) => postMessage({ type: 'ready', banner: s.banner }))
  .catch((e) => postMessage({ type: 'failed', error: String(e && e.message ? e.message : e) }));
