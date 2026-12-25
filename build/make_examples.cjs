// Run every example and every tour cell through the real interpreter.
//
//   node build/make_examples.cjs            check, and write docs/examples/index.json
//   node build/make_examples.cjs -v         also print what each one printed
//
// An example is a .am file in docs/examples whose opening comment carries
//   \ title: ...   \ tag: ...   \ blurb: ...   and optionally   \ expect: stop
// The first plot of each example becomes its thumbnail in the gallery.
// The script exits non-zero if anything stops that was not meant to.
const fs = require('fs');
const path = require('path');
const { boot } = require('./run.cjs');
const PS = require('../docs/ps.js');

const DOCS = path.join(__dirname, '..', 'docs');
const EX = path.join(DOCS, 'examples');
const ORDER = ['hello-stack', 'two-tones', 'half-sine', 'bike-ride', 'coffee-roast', 'stock-pot', 'foggiest'];
const verbose = process.argv.includes('-v');

async function runProgram(code) {
  const out = [], plots = [];
  const am = await boot({ print: (s) => out.push(s), printErr: (s) => out.push(s), onPlot: (name, ps, eps) => plots.push({ name, ps, eps }) });
  am.evalLine('1000000 => ndisplay');
  out.length = 0;
  const run = (text) => {
    const lines = text.split(/\r?\n/);
    for (let n = 0; n < lines.length; n++) {
      let ok;
      try { ok = am.evalLine(lines[n]); } catch (e) { out.push('!! ' + e); return n + 1; }
      if (!ok) return n + 1;
    }
    return 0;
  };
  return { am, out, plots, run };
}

function header(text) {
  const meta = {};
  for (const line of text.split(/\r?\n/)) {
    const m = /^\\ (title|tag|blurb|expect):\s*(.*)$/.exec(line);
    if (m) meta[m[1]] = m[2].trim();
    else if (!/^\\/.test(line)) break;
  }
  return meta;
}

async function main() {
  let failed = 0;
  const index = [];
  const files = fs.readdirSync(EX).filter((f) => f.endsWith('.am')).map((f) => f.slice(0, -3));
  files.sort((a, b) => (ORDER.indexOf(a) + 100) % 100 - (ORDER.indexOf(b) + 100) % 100 || a.localeCompare(b));
  fs.mkdirSync(path.join(EX, 'thumbs'), { recursive: true });
  for (const id of files) {
    const code = fs.readFileSync(path.join(EX, id + '.am'), 'utf8');
    const meta = header(code);
    const s = await runProgram(code);
    const t0 = Date.now();
    const stopped = s.run(code);
    const ms = Date.now() - t0;
    const expectStop = meta.expect === 'stop';
    let note = '';
    let thumb = '';
    for (const p of s.plots) {
      const r = PS.render(p.ps, { eps: p.eps });
      if (r.error || !r.pages.length) { note += ` PLOT ERROR ${r.error}`; failed++; }
      else if (!thumb) { thumb = `thumbs/${id}.svg`; fs.writeFileSync(path.join(EX, thumb), PS.trim(r.pages[0])); }
    }
    if (!!stopped !== expectStop) { failed++; note += stopped ? ` STOPPED at line ${stopped}` : ' did not stop as expected'; }
    console.log(`${note ? 'FAIL' : 'ok  '} ${id}  (${ms} ms, ${s.plots.length} plot(s))${note}`);
    if (verbose || note) console.log(s.out.map((l) => '      ' + l).join('\n'));
    index.push({ id, title: meta.title || id, tag: meta.tag || '', blurb: meta.blurb || '', thumb, stops: expectStop });
  }
  fs.writeFileSync(path.join(EX, 'index.json'), JSON.stringify(index, null, 1));

  // Tour cells: each chapter is one session, cells run in order.
  const tourFile = path.join(DOCS, 'tour.js');
  if (fs.existsSync(tourFile)) {
    const TOUR = require(tourFile);
    for (const ch of TOUR) {
      const s = await runProgram('');
      let n = 0;
      for (const part of ch.parts) {
        if (part.code === undefined || part.static) continue;
        n++;
        const before = s.out.length;
        const stopped = s.run(part.code);
        let note = '';
        if (!!stopped !== !!part.stops) { failed++; note = stopped ? ` STOPPED at line ${stopped}` : ' did not stop as expected'; }
        for (const p of s.plots.splice(0)) {
          const r = PS.render(p.ps, { eps: p.eps });
          if (r.error || !r.pages.length) { note += ` PLOT ERROR ${r.error}`; failed++; }
        }
        if (note || verbose) {
          console.log(`${note ? 'FAIL' : 'ok  '} tour/${ch.id} cell ${n}${note}`);
          console.log(s.out.slice(before).map((l) => '      ' + l).join('\n'));
        }
      }
      console.log(`ok   tour/${ch.id}: ${n} cell(s)`);
    }
  }
  if (failed) { console.log(`\n${failed} problem(s)`); process.exit(1); }
  console.log('\nall examples and tour cells ran as intended');
}
main().catch((e) => { console.error(e); process.exit(1); });
