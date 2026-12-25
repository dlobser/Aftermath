// am-system.js - stands in for the Unix shell that Aftermath expects.
//
// Aftermath finishes a plot by running shell commands such as
//
//     psam amplotfile.job.* > job.ps
//     ps2pdf job.ps
//     rm amplotfile.job.*
//
// There is no shell in a browser, so the interpreter's system() call lands
// here instead. The few commands the class library uses are carried out
// directly on the in-memory file system:
//
//   psam / epsam   bundle plot fragments with the PostScript prolog
//   ps2pdf         hand the finished PostScript to the page to draw
//   rm, cp, mv     file housekeeping
//   clear, convert quietly ignored
//
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory();
  else root.AmSystem = factory();
})(typeof self !== 'undefined' ? self : this, function () {

  function globToRegExp(glob) {
    return new RegExp('^' + glob.replace(/[.+^${}()|[\]\\]/g, '\\$&').replace(/\*/g, '.*').replace(/\?/g, '.') + '$');
  }

  function splitCommand(cmd) {
    // Enough of a shell tokenizer for the commands above: words, quotes, > redirect.
    const words = [];
    let redirect = null;
    const re = /"([^"]*)"|'([^']*)'|(>>?)|(\S+)/g;
    let m, wantFile = false;
    while ((m = re.exec(cmd))) {
      if (m[3]) { wantFile = true; continue; }
      const w = m[1] !== undefined ? m[1] : m[2] !== undefined ? m[2] : m[4];
      if (wantFile) { redirect = w; wantFile = false; } else words.push(w);
    }
    return { words, redirect };
  }

  function makeSystem(Module, opts) {
    opts = opts || {};
    const FS = Module.FS;
    const log = opts.log || null;
    const prologs = opts.prologs || null; // { psam: text, epsam: text }

    function expand(word) {
      if (!/[*?]/.test(word)) return [word];
      const slash = word.lastIndexOf('/');
      const dir = slash >= 0 ? word.slice(0, slash) || '/' : '.';
      const re = globToRegExp(slash >= 0 ? word.slice(slash + 1) : word);
      let names = [];
      try { names = FS.readdir(dir); } catch (e) { return []; }
      return names.filter((n) => n !== '.' && n !== '..' && re.test(n)).sort()
        .map((n) => (slash >= 0 ? dir.replace(/\/$/, '') + '/' + n : n));
    }

    function exists(p) { try { FS.stat(p); return true; } catch (e) { return false; } }
    function read(p) { return FS.readFile(p, { encoding: 'utf8' }); }

    // psam: prolog + every plot file, one page each (see source/ps/postscript.c).
    function bundle(kind, files, flags) {
      const prolog = prologs && prologs[kind];
      let bbox = null;
      const pages = [];
      const include = (name, seen) => {
        if (!exists(name) || seen.has(name)) return '';
        seen.add(name);
        return read(name).split('\n').map((line) => {
          if (line.startsWith('%include')) return include(line.slice(9).trim(), seen);
          const bb = /^%%BoundingBox:?\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)/.exec(line);
          if (bb) bbox = bb.slice(1).map(Number);
          return line;
        }).join('\n');
      };
      for (const f of files) pages.push(include(f, new Set()));
      if (flags.page) bbox = [0, 0, 612, 792];
      let ps = '%!PS-Adobe-2.0 EPSF-2.0\n';
      ps += '%%Title: ' + (files.length ? files[files.length - 1].replace(/^amplotfile\./, '') : '') + '\n';
      ps += '%%BoundingBox: ' + (bbox || [0, 0, 612, 792]).join(' ') + '\n';
      ps += '%%Pages: ' + pages.length + '\n%%EndComments\n';
      ps += (prolog || '% (prolog not loaded)\n') + '\n%%EndProlog\n';
      pages.forEach((body, i) => {
        ps += '%%Page:' + (i + 1) + '\n';
        if (flags.border && bbox) {
          const [x1, y1, x2, y2] = bbox;
          ps += `0 setlinewidth\n${x1} ${y1} moveto\n${x2} ${y1} lineto\n${x2} ${y2} lineto\n${x1} ${y2} lineto\n${x1} ${y1} lineto\nstroke\n`;
        }
        ps += body + '\n';
      });
      ps += 'end\n';
      return ps;
    }

    return function system(cmd) {
      if (log) log('[system] ' + cmd);
      const { words, redirect } = splitCommand(cmd);
      const name = words.shift();
      try {
        switch (name) {
          case 'psam':
          case 'epsam': {
            const flags = { border: words.includes('-b'), page: words.includes('-p') };
            const files = words.filter((w) => !/^[-+]/.test(w)).flatMap(expand);
            const ps = bundle(name, files, flags);
            if (redirect) FS.writeFile(redirect, ps);
            return 0;
          }
          case 'ps2pdf': {
            const src = words[0];
            if (src && exists(src) && opts.onPlot) opts.onPlot(src.replace(/\.(e?ps)$/, ''), read(src), /\.eps$/.test(src));
            else if (src && exists(src) && opts.keepPs) FS.writeFile(src + '.keep', read(src));
            return 0;
          }
          case 'rm':
            for (const f of words.filter((w) => !w.startsWith('-')).flatMap(expand)) {
              try { FS.unlink(f); } catch (e) { /* already gone */ }
            }
            return 0;
          case 'cp':
          case 'mv': {
            const [from, to] = words.filter((w) => !w.startsWith('-'));
            if (!from || !to || !exists(from)) return 1;
            if (name === 'cp') FS.writeFile(to, FS.readFile(from)); else FS.rename(from, to);
            return 0;
          }
          case 'clear':
          case 'convert':
          case 'open':
            return 0;
          default:
            if (opts.onUnknown) opts.onUnknown(cmd);
            return 127;
        }
      } catch (e) {
        if (log) log('[system] failed: ' + e);
        return 1;
      }
    };
  }

  return { makeSystem };
});
