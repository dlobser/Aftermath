// Run Aftermath (the WebAssembly build) from the command line with Node.
//
//   node build/run.cjs program.am          run a file, line by line
//   node build/run.cjs -e '2 3 + pstack'   run one line
//   node build/run.cjs --dump DIR ...      afterwards, copy /work out to DIR
//
// It drives the interpreter the same way the web page does, so it doubles as
// the test harness for the examples.
const fs = require('fs');
const path = require('path');
const createAftermath = require('../docs/am.js');
const { makeSystem } = require('../docs/am-system.js');

async function boot(opts = {}) {
  const out = [];
  const Module = await createAftermath({
    print: (s) => (opts.print || ((t) => out.push(t)))(s),
    printErr: (s) => (opts.printErr || ((t) => out.push(t)))(s),
    arguments: [],
    stdin: () => 10, // every keyboard read sees an empty line
    preRun: [(m) => {
      m.ENV.AMPATH = '/am/classes';
      m.FS.mkdir('/work');
      m.FS.chdir('/work');
    }],
  });
  const site = path.join(__dirname, '..', 'docs');
  opts.prologs = {
    psam: fs.readFileSync(path.join(site, 'prolog-psam.ps'), 'latin1'),
    epsam: fs.readFileSync(path.join(site, 'prolog-epsam.ps'), 'latin1'),
  };
  Module.amSystem = makeSystem(Module, opts);
  const evalLine = Module.cwrap('am_eval', 'number', ['string']);
  const stack = () => { const n = out.length; Module._am_stack(); return out.splice(n); };
  return { Module, out, evalLine, stack };
}

async function main() {
  const args = process.argv.slice(2);
  let dump = null, lines = [], quiet = false;
  while (args.length) {
    const a = args.shift();
    if (a === '--dump') dump = args.shift();
    else if (a === '-q') quiet = true;
    else if (a === '-e') lines.push(...args.shift().split('\n'));
    else lines.push(...fs.readFileSync(a, 'latin1').split(/\r?\n/));
  }
  const plots = [];
  const am = await boot({
    print: (s) => console.log(s), printErr: (s) => console.log(s), log: quiet ? null : console.log,
    onPlot: (name, ps, eps) => plots.push({ name, ps, eps }),
  });
  am.evalLine('1000000 => ndisplay');
  let ok = 1, n = 0;
  for (const line of lines) {
    n++;
    try { ok = am.evalLine(line); }
    catch (e) { console.log(`!! ${e && e.name === 'ExitStatus' ? 'exit ' + e.status : e} at input line ${n}: ${line}`); ok = 0; break; }
    if (!ok) { console.log(`!! stopped at input line ${n}: ${line}`); break; }
  }
  if (ok) { console.log('---------- stack'); try { am.Module._am_stack(); } catch (e) { console.log('!! ' + e); } }
  if (dump) {
    fs.mkdirSync(dump, { recursive: true });
    const PS = require('../docs/ps.js');
    for (const p of plots) {
      fs.writeFileSync(path.join(dump, p.name + (p.eps ? '.eps' : '.ps')), p.ps, 'latin1');
      const r = PS.render(p.ps, { eps: p.eps });
      console.log(`[plot] ${p.name}: ${r.pages.length} page(s)` + (r.error ? ` ERROR ${r.error}` : '') + (r.stack ? ` (stack ${r.stack})` : ''));
      if (r.messages.length) console.log(r.messages.join(''));
      r.pages.forEach((pg, k) => fs.writeFileSync(path.join(dump, `${p.name}.${k + 1}.svg`), pg.svg));
    }
    for (const f of am.Module.FS.readdir('/work')) {
      if (f === '.' || f === '..') continue;
      const st = am.Module.FS.stat('/work/' + f);
      if (am.Module.FS.isFile(st.mode)) fs.writeFileSync(path.join(dump, f), am.Module.FS.readFile('/work/' + f));
    }
  }
}

if (require.main === module) main().catch((e) => { console.error(e); process.exit(1); });
module.exports = { boot };
