// ps.js - a small PostScript interpreter that draws to SVG.
//
// Aftermath's plots are PostScript: the class library writes fragments that
// call procedures from a prolog (source/ps/*.prolog), and on a workstation
// Ghostscript turns the result into a PDF. In the browser this file plays the
// part of Ghostscript. It implements the Level 1 operators the prolog uses
// (about a hundred of them), runs the same PostScript, and records what gets
// painted as SVG.
//
//   const pages = PS.render(postscriptText);   // -> [{ svg, width, height }]
//
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory();
  else root.PS = factory();
})(typeof self !== 'undefined' ? self : this, function () {
  'use strict';

  const RES = 10;            // device units per point (so rounding to device pixels stays fine)
  const DEG = Math.PI / 180;

  // ---------------------------------------------------------------- objects

  // A real whose value happens to be a whole number. Other reals, and all
  // integers, are plain JS numbers; this keeps "2" and "2.0" distinct.
  class Real { constructor(v) { this.v = v; } }
  class Name { constructor(n, x) { this.n = n; this.x = x; } }
  class Arr { constructor(a, x) { this.a = a; this.x = !!x; } }
  class Dict { constructor() { this.m = new Map(); } }
  class Str {
    constructor(b, o, n) { this.b = b; this.o = o || 0; this.n = n === undefined ? b.length : n; this.x = false; }
    static from(s) { const b = new Array(s.length); for (let i = 0; i < s.length; i++) b[i] = s.charCodeAt(i) & 255; return new Str(b); }
    toString() { let s = ''; for (let i = 0; i < this.n; i++) s += String.fromCharCode(this.b[this.o + i]); return s; }
  }
  class Font { constructor(name, m) { this.name = name; this.m = m; } }
  class Mark { }
  class Save { constructor(snap) { this.snap = snap; } }
  const MARK = new Mark();
  const NULL = { psnull: true };

  class PSError extends Error { constructor(kind, detail) { super(kind + (detail ? ': ' + detail : '')); this.kind = kind; } }
  class ExitSignal { }
  class StopSignal { }

  const isNum = (v) => typeof v === 'number' || v instanceof Real;
  const num = (v) => {
    if (typeof v === 'number') return v;
    if (v instanceof Real) return v.v;
    throw new PSError('typecheck', 'expected a number, got ' + describe(v));
  };
  const real = (v) => (Number.isInteger(v) ? new Real(v) : v);
  const isInt = (v) => typeof v === 'number' && Number.isInteger(v);

  function describe(v) {
    if (v === undefined) return 'nothing';
    if (isNum(v)) return String(num(v));
    if (v instanceof Str) return '(' + v.toString() + ')';
    if (v instanceof Name) return (v.x ? '' : '/') + v.n;
    if (v instanceof Arr) return v.x ? '{...}' : '[...]';
    if (v instanceof Dict) return '-dict-';
    if (typeof v === 'function') return '--' + (v.opname || 'operator') + '--';
    return String(v);
  }

  function keyOf(v) {
    if (v instanceof Name) return v.n;
    if (v instanceof Str) return v.toString();
    if (isNum(v)) return '#' + num(v);
    if (typeof v === 'boolean') return '?' + v;
    return v;
  }

  function typeName(v) {
    if (isInt(v)) return 'integertype';
    if (isNum(v)) return 'realtype';
    if (typeof v === 'boolean') return 'booleantype';
    if (v instanceof Str) return 'stringtype';
    if (v instanceof Name) return 'nametype';
    if (v instanceof Arr) return 'arraytype';
    if (v instanceof Dict || v instanceof Font) return 'dicttype';
    if (typeof v === 'function') return 'operatortype';
    if (v instanceof Mark) return 'marktype';
    if (v instanceof Save) return 'savetype';
    return 'nulltype';
  }

  function formatNumber(v) {
    if (v instanceof Real) return v.v.toFixed(1);
    if (Number.isInteger(v)) return String(v);
    if (!isFinite(v)) return String(v);
    const a = Math.abs(v);
    if (a !== 0 && (a < 1e-4 || a >= 1e6)) return v.toExponential(5).replace(/\.?0+e/, 'e');
    return String(parseFloat(v.toPrecision(6)));
  }

  // ---------------------------------------------------------------- scanner

  const WS = new Set([' ', '\t', '\r', '\n', '\f', '\0']);
  const DELIM = new Set(['(', ')', '<', '>', '[', ']', '{', '}', '/', '%']);
  const NUMBER = /^[-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?$/;
  const RADIX = /^(\d{1,2})#([0-9a-zA-Z]+)$/;

  class Scanner {
    constructor(src) { this.s = src; this.p = 0; }

    skip() {
      const s = this.s;
      for (;;) {
        while (this.p < s.length && WS.has(s[this.p])) this.p++;
        if (s[this.p] === '%') { while (this.p < s.length && s[this.p] !== '\n' && s[this.p] !== '\r') this.p++; } else return;
      }
    }

    // Returns undefined at end of input. '}' comes back as the END sentinel.
    token() {
      this.skip();
      const s = this.s;
      if (this.p >= s.length) return undefined;
      const c = s[this.p];
      if (c === '(') return this.string();
      if (c === '{') { this.p++; return this.proc(); }
      if (c === '}') { this.p++; return Scanner.END; }
      if (c === '[' || c === ']') { this.p++; return new Name(c, true); }
      if (c === '<') {
        if (s[this.p + 1] === '<') { this.p += 2; return new Name('<<', true); }
        return this.hexString();
      }
      if (c === '>') {
        if (s[this.p + 1] === '>') { this.p += 2; return new Name('>>', true); }
        throw new PSError('syntaxerror', 'unexpected >');
      }
      if (c === ')') throw new PSError('syntaxerror', 'unexpected )');
      if (c === '/') {
        this.p++;
        let immediate = false;
        if (s[this.p] === '/') { immediate = true; this.p++; }
        const n = this.word();
        return immediate ? { immediate: n } : new Name(n, false);
      }
      const w = this.word();
      if (NUMBER.test(w)) {
        const v = parseFloat(w);
        return /[.eE]/.test(w) ? real(v) : v;
      }
      const r = RADIX.exec(w);
      if (r) { const v = parseInt(r[2], parseInt(r[1], 10)); if (!isNaN(v)) return v; }
      return new Name(w, true);
    }

    word() {
      const s = this.s, start = this.p;
      while (this.p < s.length && !WS.has(s[this.p]) && !DELIM.has(s[this.p])) this.p++;
      return s.slice(start, this.p);
    }

    proc() {
      const items = [];
      for (;;) {
        const t = this.token();
        if (t === undefined) throw new PSError('syntaxerror', 'unterminated {');
        if (t === Scanner.END) return new Arr(items, true);
        items.push(t);
      }
    }

    string() {
      const s = this.s, b = [];
      let depth = 1;
      this.p++;
      while (this.p < s.length) {
        let c = s[this.p++];
        if (c === '\\') {
          c = s[this.p++];
          if (c === 'n') b.push(10); else if (c === 'r') b.push(13); else if (c === 't') b.push(9);
          else if (c === 'b') b.push(8); else if (c === 'f') b.push(12);
          else if (c >= '0' && c <= '7') {
            let o = c;
            while (o.length < 3 && s[this.p] >= '0' && s[this.p] <= '7') o += s[this.p++];
            b.push(parseInt(o, 8) & 255);
          } else if (c === '\n') { /* line continuation */ } else if (c === '\r') { if (s[this.p] === '\n') this.p++; }
          else if (c !== undefined) b.push(c.charCodeAt(0) & 255);
        } else if (c === '(') { depth++; b.push(40); }
        else if (c === ')') { if (--depth === 0) return new Str(b); b.push(41); }
        else b.push(c.charCodeAt(0) & 255);
      }
      throw new PSError('syntaxerror', 'unterminated string');
    }

    hexString() {
      const s = this.s, b = [];
      let h = '';
      this.p++;
      while (this.p < s.length) {
        const c = s[this.p++];
        if (c === '>') { if (h) b.push(parseInt(h + '0', 16)); return new Str(b); }
        if (/[0-9a-fA-F]/.test(c)) { h += c; if (h.length === 2) { b.push(parseInt(h, 16)); h = ''; } }
      }
      throw new PSError('syntaxerror', 'unterminated hex string');
    }

    // currentfile readhexstring: fill `count` bytes from the raw input.
    readHex(count) {
      const s = this.s, out = [];
      let h = '';
      while (out.length < count && this.p < s.length) {
        const c = s.charCodeAt(this.p++);
        const hex = (c >= 48 && c <= 57) || (c >= 65 && c <= 70) || (c >= 97 && c <= 102);
        if (!hex) continue;
        h += String.fromCharCode(c);
        if (h.length === 2) { out.push(parseInt(h, 16)); h = ''; }
      }
      return out;
    }
  }
  Scanner.END = { end: true };

  // ---------------------------------------------------------------- matrices
  // [a b c d tx ty] :  x' = a x + c y + tx ,  y' = b x + d y + ty

  const mmul = (m, n) => [ // apply m, then n
    m[0] * n[0] + m[1] * n[2], m[0] * n[1] + m[1] * n[3],
    m[2] * n[0] + m[3] * n[2], m[2] * n[1] + m[3] * n[3],
    m[4] * n[0] + m[5] * n[2] + n[4], m[4] * n[1] + m[5] * n[3] + n[5]];
  const minv = (m) => {
    const det = m[0] * m[3] - m[1] * m[2];
    if (!det) throw new PSError('undefinedresult', 'singular matrix');
    return [m[3] / det, -m[1] / det, -m[2] / det, m[0] / det,
      (m[2] * m[5] - m[3] * m[4]) / det, (m[1] * m[4] - m[0] * m[5]) / det];
  };
  const apply = (m, x, y) => [m[0] * x + m[2] * y + m[4], m[1] * x + m[3] * y + m[5]];
  const dapply = (m, x, y) => [m[0] * x + m[2] * y, m[1] * x + m[3] * y];

  // ---------------------------------------------------------------- fonts

  // Helvetica advance widths (1/1000 em) for ASCII 32..126, used when the
  // browser cannot measure text for us (Node, tests).
  const HELV = [278, 278, 355, 556, 556, 889, 667, 191, 333, 333, 389, 584, 278, 333, 278, 278,
    556, 556, 556, 556, 556, 556, 556, 556, 556, 556, 278, 278, 584, 584, 584, 556,
    1015, 667, 667, 722, 722, 667, 611, 778, 722, 278, 500, 667, 556, 833, 722, 778,
    667, 778, 722, 667, 611, 722, 667, 944, 667, 667, 611, 278, 278, 278, 469, 556,
    333, 556, 556, 500, 556, 556, 278, 556, 556, 222, 222, 500, 222, 833, 556, 556,
    556, 556, 333, 500, 278, 556, 500, 722, 500, 500, 500, 334, 260, 334, 584];

  const SYMBOL = {
    a: 'α', b: 'β', c: 'χ', d: 'δ', e: 'ε', f: 'φ', g: 'γ', h: 'η', i: 'ι', j: 'ϕ', k: 'κ', l: 'λ', m: 'μ',
    n: 'ν', o: 'ο', p: 'π', q: 'θ', r: 'ρ', s: 'σ', t: 'τ', u: 'υ', v: 'ϖ', w: 'ω', x: 'ξ', y: 'ψ', z: 'ζ',
    A: 'Α', B: 'Β', C: 'Χ', D: 'Δ', E: 'Ε', F: 'Φ', G: 'Γ', H: 'Η', I: 'Ι', J: 'ϑ', K: 'Κ', L: 'Λ', M: 'Μ',
    N: 'Ν', O: 'Ο', P: 'Π', Q: 'Θ', R: 'Ρ', S: 'Σ', T: 'Τ', U: 'Υ', V: 'ς', W: 'Ω', X: 'Ξ', Y: 'Ψ', Z: 'Ζ',
    '\xb0': '°', '\xb1': '±', '\xb4': '×', '\xa3': '≤', '\xb3': '≥', '\xa5': '∞', '\xb6': '∂', '\xd6': '√',
    '\xe5': '∑', '\xf2': '∫', '\xb9': '≠', '\xbb': '≈', '\xae': '→', '\xac': '←', '\xb7': '•', '\xb5': '∝',
    '\xb8': '÷', '\xd1': '∇', '\xa2': '′', '\xb2': '″', '-': '−',
  };

  function cssFont(psName) {
    const n = psName || 'Helvetica';
    const bold = /Bold|Demi/.test(n);
    const italic = /Italic|Oblique/.test(n);
    let family = 'Helvetica, Arial, sans-serif', stretch = '';
    if (/^Helvetica-Narrow/.test(n)) { family = '"Arial Narrow", "Helvetica Neue", Helvetica, Arial, sans-serif'; stretch = 'condensed'; }
    else if (/^Times/.test(n)) family = '"Times New Roman", Times, serif';
    else if (/^Courier/.test(n)) family = '"Courier New", Courier, monospace';
    else if (/^Palatino/.test(n)) family = '"Palatino Linotype", Palatino, "Book Antiqua", serif';
    else if (/^Bookman/.test(n)) family = '"Bookman Old Style", Bookman, Georgia, serif';
    else if (/^NewCentury/.test(n)) family = '"Century Schoolbook", "New Century Schoolbook", Georgia, serif';
    else if (/^AvantGarde/.test(n)) family = '"Century Gothic", "Avant Garde", Futura, sans-serif';
    else if (/^ZapfChancery/.test(n)) family = '"Zapf Chancery", "Apple Chancery", "Monotype Corsiva", cursive';
    else if (/^Symbol/.test(n)) family = '"Times New Roman", Times, serif';
    else if (/^ZapfDingbats/.test(n)) family = '"Zapf Dingbats", "Segoe UI Symbol", sans-serif';
    return { family, weight: bold ? 'bold' : 'normal', style: italic || /^ZapfChancery/.test(n) ? 'italic' : 'normal', stretch };
  }

  function decodeText(fontName, s) {
    if (/^Symbol/.test(fontName)) return Array.from(s, (c) => SYMBOL[c] || c).join('');
    if (/^ZapfDingbats/.test(fontName)) {
      return Array.from(s, (c) => { const k = c.charCodeAt(0); return k > 32 && k < 127 ? String.fromCharCode(0x2700 + k - 32) : c; }).join('');
    }
    return s;
  }

  let measureCtx;
  function measure(fontName, text) {
    // -> { w, top, bottom } in ems (top above the baseline is positive)
    const css = cssFont(fontName);
    if (measureCtx === undefined) {
      measureCtx = null;
      try {
        if (typeof OffscreenCanvas !== 'undefined') measureCtx = new OffscreenCanvas(8, 8).getContext('2d');
        else if (typeof document !== 'undefined') measureCtx = document.createElement('canvas').getContext('2d');
      } catch (e) { measureCtx = null; }
    }
    if (measureCtx) {
      measureCtx.font = `${css.style} ${css.weight} ${css.stretch ? css.stretch + ' ' : ''}200px ${css.family}`;
      const m = measureCtx.measureText(text);
      const top = m.actualBoundingBoxAscent !== undefined ? m.actualBoundingBoxAscent / 200 : 0.72;
      const bottom = m.actualBoundingBoxDescent !== undefined ? -m.actualBoundingBoxDescent / 200 : 0;
      return { w: m.width / 200, top, bottom };
    }
    const mono = /^Courier/.test(fontName);
    const k = /Bold|Demi/.test(fontName) ? 1.06 : /Narrow/.test(fontName) ? 0.82 : /^Times|^Palatino|^NewCentury|^Symbol/.test(fontName) ? 0.92 : 1;
    let w = 0, top = 0, bottom = 0;
    for (const ch of text) {
      const c = ch.charCodeAt(0);
      w += mono ? 600 : (c >= 32 && c <= 126 ? HELV[c - 32] : 556) * k;
      if (ch !== ' ') {
        top = Math.max(top, /[a-z]/.test(ch) && !/[bdfhklt]/.test(ch) ? (/[ij]/.test(ch) ? 0.7 : 0.523) : 0.718);
        if (/[gjpqy,;()\[\]{}|$]/.test(ch)) bottom = Math.min(bottom, -0.2);
      }
    }
    return { w: w / 1000, top, bottom };
  }

  // ---------------------------------------------------------------- interpreter

  const STEP_LIMIT = 60e6;   // operators executed per plot
  const OPS_LIMIT = 400000;  // things painted per page

  class Interp {
    constructor(opts) {
      opts = opts || {};
      this.pageW = opts.pageWidth || 612;
      this.pageH = opts.pageHeight || 792;
      this.os = [];                       // operand stack
      this.steps = 0;                     // work done, checked against STEP_LIMIT
      this.systemdict = new Dict();
      this.userdict = new Dict();
      this.ds = [this.systemdict, this.userdict];
      this.allDicts = [this.systemdict, this.userdict];
      this.allArrays = [];
      this.scanners = [];
      this.pages = [];
      this.ops = [];
      this.clipSeq = 0;
      this.messages = [];
      this.gstack = [];
      this.gs = this.initialGState();
      installOperators(this);
    }

    baseCTM() { return [RES, 0, 0, -RES, 0, this.pageH * RES]; }

    initialGState() {
      return {
        ctm: this.baseCTM(), path: [], cp: null, color: [0, 0, 0], lw: 1, cap: 0, join: 0, miter: 10,
        dash: [], dashOff: 0, font: new Font('Helvetica', [1, 0, 0, 1, 0, 0]), clip: null,
      };
    }

    cloneGState(g) { return Object.assign({}, g, { ctm: g.ctm.slice(), path: g.path.slice(), cp: g.cp && g.cp.slice(), color: g.color.slice(), dash: g.dash.slice() }); }

    // ---- stack helpers
    push(v) { this.os.push(v); }
    pop() { if (!this.os.length) throw new PSError('stackunderflow'); return this.os.pop(); }
    popNum() { return num(this.pop()); }
    popInt() { return Math.trunc(num(this.pop())); }
    popProc() { const p = this.pop(); if (!(p instanceof Arr)) throw new PSError('typecheck', 'expected a procedure, got ' + describe(p)); return p; }
    popArr() { const p = this.pop(); if (!(p instanceof Arr)) throw new PSError('typecheck', 'expected an array, got ' + describe(p)); return p; }
    popStr() { const p = this.pop(); if (!(p instanceof Str)) throw new PSError('typecheck', 'expected a string, got ' + describe(p)); return p; }
    popMatrix() { const a = this.popArr().a; if (a.length !== 6) throw new PSError('rangecheck', 'matrix'); return a.map(num); }

    newArr(a, x) { const r = new Arr(a, x); this.allArrays.push(r); return r; }
    newDict() { const d = new Dict(); this.allDicts.push(d); return d; }

    // ---- dictionaries
    lookup(key) {
      for (let i = this.ds.length - 1; i >= 0; i--) {
        const v = this.ds[i].m.get(key);
        if (v !== undefined) return v;
      }
      return undefined;
    }

    // ---- execution
    run(src) {
      const sc = new Scanner(src);
      this.scanners.push(sc);
      try {
        for (;;) {
          const t = sc.token();
          if (t === undefined) break;
          if (t === Scanner.END) throw new PSError('syntaxerror', 'unexpected }');
          if (t instanceof Arr) { this.registerProc(t); this.os.push(t); } else this.execToken(t);
        }
      } finally { this.scanners.pop(); }
    }

    registerProc(p) { this.allArrays.push(p); for (const e of p.a) if (e instanceof Arr) this.registerProc(e); }

    execToken(t) {
      if (typeof t === 'number') { this.os.push(t); return; }
      if (typeof t === 'function') { t(this); return; }
      if (t instanceof Name) {
        if (!t.x) { this.os.push(t); return; }
        const v = this.lookup(t.n);
        if (v === undefined) throw new PSError('undefined', t.n);
        this.execValue(v);
        return;
      }
      if (t && t.immediate !== undefined) {
        const v = this.lookup(t.immediate);
        if (v === undefined) throw new PSError('undefined', t.immediate);
        this.os.push(v);
        return;
      }
      this.os.push(t);
    }

    // Execute a value found by name lookup (or handed to exec).
    execValue(v) {
      if (typeof v === 'function') v(this);
      else if (v instanceof Arr && v.x) this.execProc(v);
      else if (v instanceof Name && v.x) this.execToken(v);
      else if (v instanceof Str && v.x) this.run(v.toString());
      else this.os.push(v);
    }

    execProc(p) {
      const a = p.a;
      // A runaway plot (an axis with a billion tick marks, say) must end in
      // an error message, not in a frozen or crashed page.
      if ((this.steps += a.length) > STEP_LIMIT) throw new PSError('limitcheck', 'this plot is too large to draw');
      for (let i = 0; i < a.length; i++) {
        const t = a[i];
        if (typeof t === 'number') this.os.push(t);
        else if (typeof t === 'function') t(this);
        else if (t instanceof Name) {
          if (!t.x) this.os.push(t);
          else {
            const v = this.lookup(t.n);
            if (v === undefined) throw new PSError('undefined', t.n);
            if (typeof v === 'function') v(this);
            else if (v instanceof Arr && v.x) this.execProc(v);
            else this.execValue(v);
          }
        } else if (t && t.immediate !== undefined) this.execToken(t);
        else this.os.push(t);
      }
    }

    // ---- painting
    pathData(path) {
      let d = '';
      const r = (v) => Math.round(v * 10) / 10;
      for (const s of path) {
        if (s[0] === 'M') d += 'M' + r(s[1]) + ' ' + r(s[2]);
        else if (s[0] === 'L') d += 'L' + r(s[1]) + ' ' + r(s[2]);
        else if (s[0] === 'C') d += 'C' + r(s[1]) + ' ' + r(s[2]) + ' ' + r(s[3]) + ' ' + r(s[4]) + ' ' + r(s[5]) + ' ' + r(s[6]);
        else d += 'Z';
      }
      return d;
    }

    scaleFactor() { const m = this.gs.ctm; return Math.sqrt(Math.abs(m[0] * m[3] - m[1] * m[2])); }

    paint(kind, rule) {
      const g = this.gs;
      if (g.path.length) {
        const op = { t: kind, d: this.pathData(g.path), color: g.color.slice(), clip: g.clip, q: quadrant(g.ctm) };
        if (kind === 'stroke') {
          const k = this.scaleFactor();
          op.w = Math.max(g.lw * k, 0.2 * RES);
          op.cap = g.cap; op.join = g.join; op.miter = g.miter;
          op.dash = g.dash.map((v) => v * k); op.dashOff = g.dashOff * k;
        } else op.rule = rule;
        if (this.ops.length > OPS_LIMIT) throw new PSError('limitcheck', 'this plot has too many marks to draw');
        this.ops.push(op);
      }
      g.path = []; g.cp = null;
    }

    showText(str) {
      const g = this.gs;
      if (!g.cp) throw new PSError('nocurrentpoint', 'show');
      const s = str.toString();
      if (!s.length) return;
      const text = decodeText(g.font.name, s);
      const t = mmul(g.font.m, g.ctm);             // glyph space (ems, y up) -> device
      const w = measure(g.font.name, text).w;
      this.ops.push({ t: 'text', s: text, m: [t[0], t[1], t[2], t[3], g.cp[0], g.cp[1]], font: g.font.name, color: g.color.slice(), clip: g.clip });
      g.cp = [g.cp[0] + w * t[0], g.cp[1] + w * t[1]];
    }

    finishPage() {
      if (this.ops.length) this.pages.push({ ops: this.ops });
      this.ops = [];
    }
  }

  // ---------------------------------------------------------------- operators

  function installOperators(I) {
    const sys = I.systemdict.m;
    const def = (name, fn) => { fn.opname = name; sys.set(name, fn); };
    const user = (g, x, y) => apply(g.ctm, x, y);

    // ---- stack
    def('pop', (i) => { i.pop(); });
    def('exch', (i) => { const b = i.pop(), a = i.pop(); i.os.push(b, a); });
    def('dup', (i) => { const a = i.pop(); i.os.push(a, a); });
    def('copy', (i) => {
      const top = i.pop();
      if (isNum(top)) {
        const n = num(top);
        if (n > i.os.length) throw new PSError('stackunderflow', 'copy');
        i.os.push(...i.os.slice(i.os.length - n));
      } else if (top instanceof Arr) {
        const src = i.popArr();
        for (let k = 0; k < src.a.length; k++) top.a[k] = src.a[k];
        i.push(top);
      } else if (top instanceof Str) {
        const src = i.popStr();
        for (let k = 0; k < src.n; k++) top.b[top.o + k] = src.b[src.o + k];
        i.push(new Str(top.b, top.o, src.n));
      } else if (top instanceof Dict) {
        const src = i.pop();
        for (const [k, v] of src.m) top.m.set(k, v);
        i.push(top);
      } else throw new PSError('typecheck', 'copy');
    });
    def('index', (i) => { const n = i.popInt(); if (n >= i.os.length) throw new PSError('stackunderflow', 'index'); i.push(i.os[i.os.length - 1 - n]); });
    def('roll', (i) => {
      let j = i.popInt(); const n = i.popInt();
      if (n > i.os.length) throw new PSError('stackunderflow', 'roll');
      if (n <= 0) return;
      j = ((j % n) + n) % n;
      if (!j) return;
      const part = i.os.splice(i.os.length - n, n);
      i.os.push(...part.slice(n - j), ...part.slice(0, n - j));
    });
    def('clear', (i) => { i.os.length = 0; });
    def('count', (i) => { i.push(i.os.length); });
    def('mark', (i) => { i.push(MARK); });
    def('[', (i) => { i.push(MARK); });
    def('<<', (i) => { i.push(MARK); });
    const toMark = (i) => { const k = i.os.lastIndexOf(MARK); if (k < 0) throw new PSError('unmatchedmark'); return k; };
    def(']', (i) => { const k = toMark(i); const items = i.os.splice(k + 1); i.os.pop(); i.push(i.newArr(items, false)); });
    def('>>', (i) => {
      const k = toMark(i); const items = i.os.splice(k + 1); i.os.pop();
      const d = i.newDict();
      for (let n = 0; n + 1 < items.length; n += 2) d.m.set(keyOf(items[n]), items[n + 1]);
      i.push(d);
    });
    def('cleartomark', (i) => { i.os.length = toMark(i); });
    def('counttomark', (i) => { i.push(i.os.length - 1 - toMark(i)); });

    // ---- arithmetic
    const arith = (name, f) => def(name, (i) => {
      const b = i.pop(), a = i.pop();
      const r = f(num(a), num(b));
      i.push(isInt(a) && isInt(b) && Number.isInteger(r) && Math.abs(r) < 2147483648 ? r : real(r));
    });
    arith('add', (a, b) => a + b);
    arith('sub', (a, b) => a - b);
    arith('mul', (a, b) => a * b);
    def('div', (i) => { const b = i.popNum(), a = i.popNum(); i.push(real(a / b)); });
    def('idiv', (i) => { const b = i.popNum(), a = i.popNum(); i.push(Math.trunc(a / b)); });
    def('mod', (i) => { const b = i.popNum(), a = i.popNum(); i.push(a % b); });
    const unary = (name, f) => def(name, (i) => { const a = i.pop(); const r = f(num(a)); i.push(isInt(a) ? r : real(r)); });
    unary('neg', (a) => -a);
    unary('abs', Math.abs);
    unary('round', (a) => Math.floor(a + 0.5));
    unary('floor', Math.floor);
    unary('ceiling', Math.ceil);
    unary('truncate', Math.trunc);
    const fn = (name, f) => def(name, (i) => { i.push(real(f(i.popNum()))); });
    fn('sqrt', Math.sqrt);
    fn('sin', (a) => Math.sin(a * DEG));
    fn('cos', (a) => Math.cos(a * DEG));
    fn('ln', Math.log);
    fn('log', Math.log10);
    def('exp', (i) => { const e = i.popNum(), b = i.popNum(); i.push(real(Math.pow(b, e))); });
    def('atan', (i) => { const d = i.popNum(), n = i.popNum(); let a = Math.atan2(n, d) / DEG; if (a < 0) a += 360; i.push(real(a)); });
    def('cvi', (i) => { const a = i.pop(); i.push(Math.trunc(a instanceof Str ? parseFloat(a.toString()) : num(a))); });
    def('cvr', (i) => { const a = i.pop(); i.push(real(a instanceof Str ? parseFloat(a.toString()) : num(a))); });
    let seed = 12345;
    def('rand', (i) => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; i.push(seed); });
    def('srand', (i) => { seed = i.popInt(); });

    // ---- comparison and logic
    const same = (a, b) => {
      if (isNum(a) && isNum(b)) return num(a) === num(b);
      const ta = a instanceof Str || a instanceof Name, tb = b instanceof Str || b instanceof Name;
      if (ta && tb) return keyOf(a) === keyOf(b);
      return a === b;
    };
    def('eq', (i) => { const b = i.pop(), a = i.pop(); i.push(same(a, b)); });
    def('ne', (i) => { const b = i.pop(), a = i.pop(); i.push(!same(a, b)); });
    const cmp = (name, f) => def(name, (i) => {
      const b = i.pop(), a = i.pop();
      if (a instanceof Str && b instanceof Str) i.push(f(a.toString(), b.toString()));
      else i.push(f(num(a), num(b)));
    });
    cmp('gt', (a, b) => a > b); cmp('ge', (a, b) => a >= b); cmp('lt', (a, b) => a < b); cmp('le', (a, b) => a <= b);
    const logic = (name, fb, fi) => def(name, (i) => {
      const b = i.pop(), a = i.pop();
      i.push(typeof a === 'boolean' ? fb(a, b) : fi(num(a), num(b)));
    });
    logic('and', (a, b) => a && b, (a, b) => a & b);
    logic('or', (a, b) => a || b, (a, b) => a | b);
    logic('xor', (a, b) => a !== b, (a, b) => a ^ b);
    def('not', (i) => { const a = i.pop(); i.push(typeof a === 'boolean' ? !a : ~num(a)); });
    def('bitshift', (i) => { const s = i.popInt(), a = i.popInt(); i.push(s >= 0 ? a << s : a >> -s); });
    sys.set('true', true); sys.set('false', false); sys.set('null', NULL);

    // ---- control
    def('exec', (i) => { i.execValue(i.pop()); });
    def('if', (i) => { const p = i.popProc(), c = i.pop(); if (c === true) i.execProc(p); else if (c !== false) throw new PSError('typecheck', 'if'); });
    def('ifelse', (i) => { const q = i.popProc(), p = i.popProc(), c = i.pop(); if (c === true) i.execProc(p); else if (c === false) i.execProc(q); else throw new PSError('typecheck', 'ifelse'); });
    const looping = (body) => { try { body(); } catch (e) { if (!(e instanceof ExitSignal)) throw e; } };
    def('for', (i) => {
      const p = i.popProc(), lim = i.pop(), inc = i.pop(), start = i.pop();
      const ints = isInt(start) && isInt(inc);
      const s = num(start), d = num(inc), l = num(lim);
      if (d === 0) throw new PSError('rangecheck', 'for with zero increment');
      looping(() => {
        // Count steps rather than accumulate, so 0 .1 1 hits the end point.
        const steps = Math.floor((l - s) / d + 1e-9);
        for (let k = 0; k <= steps; k++) { const v = s + k * d; i.push(ints ? v : real(v)); i.execProc(p); }
      });
    });
    def('repeat', (i) => { const p = i.popProc(), n = i.popInt(); looping(() => { for (let k = 0; k < n; k++) i.execProc(p); }); });
    def('loop', (i) => { const p = i.popProc(); looping(() => { for (;;) i.execProc(p); }); });
    def('exit', () => { throw new ExitSignal(); });
    def('stop', () => { throw new StopSignal(); });
    def('stopped', (i) => {
      const p = i.pop();
      try { i.execValue(p); i.push(false); } catch (e) { if (e instanceof ExitSignal) throw e; i.push(true); }
    });
    def('forall', (i) => {
      const p = i.popProc(), o = i.pop();
      looping(() => {
        if (o instanceof Arr) { for (const v of o.a.slice()) { i.push(v); i.execProc(p); } }
        else if (o instanceof Str) { for (let k = 0; k < o.n; k++) { i.push(o.b[o.o + k]); i.execProc(p); } }
        else if (o instanceof Dict) { for (const [k, v] of Array.from(o.m)) { i.push(typeof k === 'string' ? new Name(k, false) : k); i.push(v); i.execProc(p); } }
        else throw new PSError('typecheck', 'forall');
      });
    });
    def('quit', () => { throw new StopSignal(); });

    // ---- dictionaries
    def('dict', (i) => { i.pop(); i.push(i.newDict()); });
    def('begin', (i) => { const d = i.pop(); if (!(d instanceof Dict)) throw new PSError('typecheck', 'begin'); i.ds.push(d); });
    def('end', (i) => { if (i.ds.length <= 2) throw new PSError('dictstackunderflow'); i.ds.pop(); });
    def('def', (i) => { const v = i.pop(), k = i.pop(); i.ds[i.ds.length - 1].m.set(keyOf(k), v); });
    def('store', (i) => {
      const v = i.pop(), k = keyOf(i.pop());
      for (let n = i.ds.length - 1; n >= 0; n--) if (i.ds[n].m.has(k)) { i.ds[n].m.set(k, v); return; }
      i.ds[i.ds.length - 1].m.set(k, v);
    });
    def('load', (i) => { const k = i.pop(); const v = i.lookup(keyOf(k)); if (v === undefined) throw new PSError('undefined', describe(k)); i.push(v); });
    def('known', (i) => { const k = i.pop(), d = i.pop(); i.push(d.m.has(keyOf(k))); });
    def('where', (i) => {
      const k = keyOf(i.pop());
      for (let n = i.ds.length - 1; n >= 0; n--) if (i.ds[n].m.has(k)) { i.push(i.ds[n]); i.push(true); return; }
      i.push(false);
    });
    def('undef', (i) => { const k = i.pop(), d = i.pop(); d.m.delete(keyOf(k)); });
    def('currentdict', (i) => { i.push(i.ds[i.ds.length - 1]); });
    def('countdictstack', (i) => { i.push(i.ds.length); });
    def('maxlength', (i) => { i.push(Math.max(i.pop().m.size, 500)); });
    sys.set('systemdict', I.systemdict); sys.set('userdict', I.userdict);

    // ---- arrays and strings
    def('array', (i) => { const n = i.popInt(); i.push(i.newArr(new Array(n).fill(NULL), false)); });
    def('string', (i) => { const n = i.popInt(); i.push(new Str(new Array(n).fill(0))); });
    def('length', (i) => {
      const o = i.pop();
      if (o instanceof Arr) i.push(o.a.length); else if (o instanceof Str) i.push(o.n);
      else if (o instanceof Dict) i.push(o.m.size); else if (o instanceof Name) i.push(o.n.length);
      else throw new PSError('typecheck', 'length');
    });
    def('get', (i) => {
      const k = i.pop(), o = i.pop();
      if (o instanceof Arr) { const n = num(k); if (n < 0 || n >= o.a.length) throw new PSError('rangecheck', 'get ' + n); i.push(o.a[n]); }
      else if (o instanceof Str) { const n = num(k); if (n < 0 || n >= o.n) throw new PSError('rangecheck', 'get ' + n); i.push(o.b[o.o + n]); }
      else if (o instanceof Dict) { const v = o.m.get(keyOf(k)); if (v === undefined) throw new PSError('undefined', describe(k)); i.push(v); }
      else if (o instanceof Font) { i.push(NULL); }
      else throw new PSError('typecheck', 'get');
    });
    def('put', (i) => {
      const v = i.pop(), k = i.pop(), o = i.pop();
      if (o instanceof Arr) o.a[num(k)] = v;
      else if (o instanceof Str) o.b[o.o + num(k)] = num(v) & 255;
      else if (o instanceof Dict) o.m.set(keyOf(k), v);
      else throw new PSError('typecheck', 'put');
    });
    def('getinterval', (i) => {
      const n = i.popInt(), k = i.popInt(), o = i.pop();
      if (o instanceof Str) i.push(new Str(o.b, o.o + k, n));
      else if (o instanceof Arr) i.push(i.newArr(o.a.slice(k, k + n), o.x));
      else throw new PSError('typecheck', 'getinterval');
    });
    def('putinterval', (i) => {
      const src = i.pop(), k = i.popInt(), o = i.pop();
      if (o instanceof Str) for (let n = 0; n < src.n; n++) o.b[o.o + k + n] = src.b[src.o + n];
      else if (o instanceof Arr) for (let n = 0; n < src.a.length; n++) o.a[k + n] = src.a[n];
      else throw new PSError('typecheck', 'putinterval');
    });
    def('aload', (i) => { const o = i.popArr(); i.os.push(...o.a); i.push(o); });
    def('astore', (i) => {
      const o = i.popArr(); const n = o.a.length;
      if (n > i.os.length) throw new PSError('stackunderflow', 'astore');
      const items = i.os.splice(i.os.length - n);
      for (let k = 0; k < n; k++) o.a[k] = items[k];
      i.push(o);
    });
    def('cvs', (i) => {
      const buf = i.popStr(), v = i.pop();
      let s;
      if (isNum(v)) s = formatNumber(v);
      else if (typeof v === 'boolean') s = String(v);
      else if (v instanceof Str) s = v.toString();
      else if (v instanceof Name) s = v.n;
      else if (typeof v === 'function') s = v.opname;
      else s = '--nostringval--';
      if (s.length > buf.n) { i.push(Str.from(s)); return; }
      for (let k = 0; k < s.length; k++) buf.b[buf.o + k] = s.charCodeAt(k) & 255;
      i.push(new Str(buf.b, buf.o, s.length));
    });
    def('cvn', (i) => { const s = i.popStr(); i.push(new Name(s.toString(), s.x)); });
    def('cvx', (i) => {
      const o = i.pop();
      if (o instanceof Name) i.push(new Name(o.n, true));
      else if (o instanceof Arr) { const a = new Arr(o.a, true); i.push(a); }
      else if (o instanceof Str) { const s = new Str(o.b, o.o, o.n); s.x = true; i.push(s); }
      else i.push(o);
    });
    def('cvlit', (i) => {
      const o = i.pop();
      if (o instanceof Name) i.push(new Name(o.n, false));
      else if (o instanceof Arr) i.push(new Arr(o.a, false));
      else if (o instanceof Str) i.push(new Str(o.b, o.o, o.n));
      else i.push(o);
    });
    def('xcheck', (i) => { const o = i.pop(); i.push(typeof o === 'function' || !!(o && o.x)); });
    def('type', (i) => { i.push(new Name(typeName(i.pop()), true)); });
    def('search', (i) => {
      const seek = i.popStr(), s = i.popStr();
      const k = s.toString().indexOf(seek.toString());
      if (k < 0) { i.push(s); i.push(false); return; }
      i.push(new Str(s.b, s.o + k + seek.n, s.n - k - seek.n));
      i.push(new Str(s.b, s.o + k, seek.n));
      i.push(new Str(s.b, s.o, k));
      i.push(true);
    });
    def('anchorsearch', (i) => {
      const seek = i.popStr(), s = i.popStr();
      if (s.toString().startsWith(seek.toString())) { i.push(new Str(s.b, s.o + seek.n, s.n - seek.n)); i.push(new Str(s.b, s.o, seek.n)); i.push(true); }
      else { i.push(s); i.push(false); }
    });
    def('bind', (i) => {
      const p = i.popProc();
      const bindProc = (q, seen) => {
        if (seen.has(q)) return;
        seen.add(q);
        for (let k = 0; k < q.a.length; k++) {
          const t = q.a[k];
          if (t instanceof Name && t.x) { const v = i.lookup(t.n); if (typeof v === 'function') q.a[k] = v; }
          else if (t instanceof Arr && t.x) bindProc(t, seen);
        }
      };
      bindProc(p, new Set());
      i.push(p);
    });

    // ---- output
    const say = (i, s) => { i.messages.push(s); };
    def('print', (i) => { say(i, i.popStr().toString()); });
    def('=', (i) => { const v = i.pop(); say(i, (v instanceof Str ? v.toString() : describe(v)) + '\n'); });
    def('==', (i) => { say(i, describe(i.pop()) + '\n'); });
    def('pstack', (i) => { for (let k = i.os.length - 1; k >= 0; k--) say(i, describe(i.os[k]) + '\n'); });
    def('flush', () => { });

    // ---- graphics state
    def('gsave', (i) => { i.gstack.push(i.cloneGState(i.gs)); });
    def('grestore', (i) => { if (i.gstack.length) i.gs = i.gstack.pop(); });
    def('grestoreall', (i) => { if (i.gstack.length) { i.gs = i.gstack[0]; i.gstack.length = 0; } });
    def('save', (i) => {
      const snap = { dicts: new Map(), arrays: new Map(), depth: i.gstack.length, gs: i.cloneGState(i.gs) };
      for (const d of i.allDicts) snap.dicts.set(d, new Map(d.m));
      for (const a of i.allArrays) snap.arrays.set(a, a.a.slice());
      i.push(new Save(snap));
    });
    def('restore', (i) => {
      const s = i.pop();
      if (!(s instanceof Save)) throw new PSError('typecheck', 'restore');
      for (const [d, m] of s.snap.dicts) d.m = new Map(m);
      for (const [a, items] of s.snap.arrays) a.a = items.slice();
      i.gstack.length = Math.min(i.gstack.length, s.snap.depth);
      i.gs = i.cloneGState(s.snap.gs);
    });
    def('setlinewidth', (i) => { i.gs.lw = i.popNum(); });
    def('currentlinewidth', (i) => { i.push(real(i.gs.lw)); });
    def('setlinecap', (i) => { i.gs.cap = i.popInt(); });
    def('setlinejoin', (i) => { i.gs.join = i.popInt(); });
    def('setmiterlimit', (i) => { i.gs.miter = i.popNum(); });
    def('setdash', (i) => { i.gs.dashOff = i.popNum(); i.gs.dash = i.popArr().a.map(num); });
    def('currentdash', (i) => { i.push(i.newArr(i.gs.dash.map(real), false)); i.push(real(i.gs.dashOff)); });
    def('setflat', (i) => { i.pop(); });
    def('setgray', (i) => { const g = Math.min(1, Math.max(0, i.popNum())); i.gs.color = [g, g, g]; });
    def('setrgbcolor', (i) => { const b = i.popNum(), g = i.popNum(), r = i.popNum(); i.gs.color = [r, g, b].map((v) => Math.min(1, Math.max(0, v))); });
    def('sethsbcolor', (i) => {
      const v = i.popNum(), s = i.popNum(), h = i.popNum();
      const k = (n) => { const x = (n + h * 6) % 6; return v - v * s * Math.max(0, Math.min(x, 4 - x, 1)); };
      i.gs.color = [k(5), k(3), k(1)];
    });
    def('setcmykcolor', (i) => { const k = i.popNum(), y = i.popNum(), m = i.popNum(), c = i.popNum(); i.gs.color = [c, m, y].map((v) => 1 - Math.min(1, v + k)); });
    def('currentrgbcolor', (i) => { i.gs.color.forEach((v) => i.push(real(v))); });
    def('currentgray', (i) => { const c = i.gs.color; i.push(real(0.3 * c[0] + 0.59 * c[1] + 0.11 * c[2])); });
    def('setscreen', (i) => { i.pop(); i.pop(); i.pop(); });
    def('settransfer', (i) => { i.pop(); });

    // ---- coordinate system
    def('matrix', (i) => { i.push(i.newArr([1, 0, 0, 1, 0, 0].map(real), false)); });
    def('identmatrix', (i) => { const a = i.popArr(); a.a = [1, 0, 0, 1, 0, 0].map(real); i.push(a); });
    def('currentmatrix', (i) => { const a = i.popArr(); a.a = i.gs.ctm.map(real); i.push(a); });
    def('setmatrix', (i) => { i.gs.ctm = i.popMatrix(); });
    def('initmatrix', (i) => { i.gs.ctm = i.baseCTM(); });
    def('defaultmatrix', (i) => { const a = i.popArr(); a.a = i.baseCTM().map(real); i.push(a); });
    // translate / scale / rotate also accept a matrix operand to fill in.
    const xform = (name, argc, make) => def(name, (i) => {
      let target = null;
      if (i.os[i.os.length - 1] instanceof Arr) target = i.pop();
      const args = [];
      for (let k = 0; k < argc; k++) args.unshift(i.popNum());
      const m = make(...args);
      if (target) { target.a = m.map(real); i.push(target); } else i.gs.ctm = mmul(m, i.gs.ctm);
    });
    xform('translate', 2, (x, y) => [1, 0, 0, 1, x, y]);
    xform('scale', 2, (x, y) => [x, 0, 0, y, 0, 0]);
    xform('rotate', 1, (a) => { const c = Math.cos(a * DEG), s = Math.sin(a * DEG); return [c, s, -s, c, 0, 0]; });
    def('concat', (i) => { i.gs.ctm = mmul(i.popMatrix(), i.gs.ctm); });
    def('concatmatrix', (i) => { const r = i.popArr(), b = i.popMatrix(), a = i.popMatrix(); r.a = mmul(a, b).map(real); i.push(r); });
    def('invertmatrix', (i) => { const r = i.popArr(), a = i.popMatrix(); r.a = minv(a).map(real); i.push(r); });
    const pointOp = (name, f) => def(name, (i) => {
      let m = null;
      if (i.os[i.os.length - 1] instanceof Arr) m = i.popMatrix();
      const y = i.popNum(), x = i.popNum();
      const r = f(m || i.gs.ctm, x, y);
      i.push(real(r[0])); i.push(real(r[1]));
    });
    pointOp('transform', (m, x, y) => apply(m, x, y));
    pointOp('itransform', (m, x, y) => apply(minv(m), x, y));
    pointOp('dtransform', (m, x, y) => dapply(m, x, y));
    pointOp('idtransform', (m, x, y) => dapply(minv(m), x, y));

    // ---- path construction
    const needPoint = (i, op) => { if (!i.gs.cp) throw new PSError('nocurrentpoint', op); return i.gs.cp; };
    def('newpath', (i) => { i.gs.path = []; i.gs.cp = null; });
    def('currentpoint', (i) => { const p = needPoint(i, 'currentpoint'); const u = apply(minv(i.gs.ctm), p[0], p[1]); i.push(real(u[0])); i.push(real(u[1])); });
    def('moveto', (i) => { const y = i.popNum(), x = i.popNum(); const p = user(i.gs, x, y); i.gs.path.push(['M', p[0], p[1]]); i.gs.cp = p; });
    def('rmoveto', (i) => { const y = i.popNum(), x = i.popNum(); const c = needPoint(i, 'rmoveto'), d = dapply(i.gs.ctm, x, y); const p = [c[0] + d[0], c[1] + d[1]]; i.gs.path.push(['M', p[0], p[1]]); i.gs.cp = p; });
    def('lineto', (i) => { const y = i.popNum(), x = i.popNum(); needPoint(i, 'lineto'); const p = user(i.gs, x, y); i.gs.path.push(['L', p[0], p[1]]); i.gs.cp = p; });
    def('rlineto', (i) => { const y = i.popNum(), x = i.popNum(); const c = needPoint(i, 'rlineto'), d = dapply(i.gs.ctm, x, y); const p = [c[0] + d[0], c[1] + d[1]]; i.gs.path.push(['L', p[0], p[1]]); i.gs.cp = p; });
    def('curveto', (i) => {
      const v = []; for (let k = 0; k < 6; k++) v.unshift(i.popNum());
      needPoint(i, 'curveto');
      const a = user(i.gs, v[0], v[1]), b = user(i.gs, v[2], v[3]), c = user(i.gs, v[4], v[5]);
      i.gs.path.push(['C', a[0], a[1], b[0], b[1], c[0], c[1]]); i.gs.cp = c;
    });
    def('rcurveto', (i) => {
      const v = []; for (let k = 0; k < 6; k++) v.unshift(i.popNum());
      const p = needPoint(i, 'rcurveto');
      const a = dapply(i.gs.ctm, v[0], v[1]), b = dapply(i.gs.ctm, v[2], v[3]), c = dapply(i.gs.ctm, v[4], v[5]);
      i.gs.path.push(['C', p[0] + a[0], p[1] + a[1], p[0] + b[0], p[1] + b[1], p[0] + c[0], p[1] + c[1]]);
      i.gs.cp = [p[0] + c[0], p[1] + c[1]];
    });
    def('closepath', (i) => {
      const path = i.gs.path;
      if (!path.length || path[path.length - 1][0] === 'Z') return;
      path.push(['Z']);
      for (let k = path.length - 1; k >= 0; k--) if (path[k][0] === 'M') { i.gs.cp = [path[k][1], path[k][2]]; break; }
    });
    const arc = (i, ccw) => {
      let a2 = i.popNum(), a1 = i.popNum(); const r = i.popNum(), y = i.popNum(), x = i.popNum();
      if (ccw) { while (a2 < a1) a2 += 360; } else { while (a2 > a1) a2 -= 360; }
      const g = i.gs;
      const pt = (a) => user(g, x + r * Math.cos(a * DEG), y + r * Math.sin(a * DEG));
      const s = pt(a1);
      g.path.push([g.cp ? 'L' : 'M', s[0], s[1]]);
      const n = Math.max(1, Math.ceil(Math.abs(a2 - a1) / 90));
      const step = (a2 - a1) / n;
      for (let k = 0; k < n; k++) {
        const t1 = (a1 + k * step) * DEG, t2 = (a1 + (k + 1) * step) * DEG;
        const h = (4 / 3) * Math.tan((t2 - t1) / 4);
        const c1 = user(g, x + r * (Math.cos(t1) - h * Math.sin(t1)), y + r * (Math.sin(t1) + h * Math.cos(t1)));
        const c2 = user(g, x + r * (Math.cos(t2) + h * Math.sin(t2)), y + r * (Math.sin(t2) - h * Math.cos(t2)));
        const e = user(g, x + r * Math.cos(t2), y + r * Math.sin(t2));
        g.path.push(['C', c1[0], c1[1], c2[0], c2[1], e[0], e[1]]);
        g.cp = e;
      }
      if (!g.cp) g.cp = s;
    };
    def('arc', (i) => arc(i, true));
    def('arcn', (i) => arc(i, false));
    const flatten = (path) => {
      const out = []; let cur = null;
      for (const s of path) {
        if (s[0] === 'C') {
          for (let k = 1; k <= 12; k++) {
            const t = k / 12, u = 1 - t;
            out.push(['L',
              u * u * u * cur[0] + 3 * u * u * t * s[1] + 3 * u * t * t * s[3] + t * t * t * s[5],
              u * u * u * cur[1] + 3 * u * u * t * s[2] + 3 * u * t * t * s[4] + t * t * t * s[6]]);
          }
          cur = [s[5], s[6]];
        } else { out.push(s); if (s[0] !== 'Z') cur = [s[1], s[2]]; }
      }
      return out;
    };
    def('flattenpath', (i) => { i.gs.path = flatten(i.gs.path); });
    def('pathbbox', (i) => {
      const inv = minv(i.gs.ctm);
      let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity;
      for (const s of i.gs.path) {
        for (let k = 1; k + 1 < s.length; k += 2) {
          const p = apply(inv, s[k], s[k + 1]);
          x0 = Math.min(x0, p[0]); x1 = Math.max(x1, p[0]); y0 = Math.min(y0, p[1]); y1 = Math.max(y1, p[1]);
        }
      }
      if (x0 === Infinity) { x0 = y0 = x1 = y1 = 0; }
      [x0, y0, x1, y1].forEach((v) => i.push(real(v)));
    });
    def('pathforall', (i) => {
      const close = i.popProc(), curve = i.popProc(), line = i.popProc(), move = i.popProc();
      const inv = minv(i.gs.ctm);
      looping(() => {
        for (const s of i.gs.path.slice()) {
          for (let k = 1; k + 1 < s.length; k += 2) { const p = apply(inv, s[k], s[k + 1]); i.push(real(p[0])); i.push(real(p[1])); }
          i.execProc(s[0] === 'M' ? move : s[0] === 'L' ? line : s[0] === 'C' ? curve : close);
        }
      });
    });
    def('clip', (i) => { if (i.gs.path.length) i.gs.clip = { id: ++i.clipSeq, d: i.pathData(i.gs.path), parent: i.gs.clip, rule: 'nonzero' }; });
    def('eoclip', (i) => { if (i.gs.path.length) i.gs.clip = { id: ++i.clipSeq, d: i.pathData(i.gs.path), parent: i.gs.clip, rule: 'evenodd' }; });
    def('initclip', (i) => { i.gs.clip = null; });
    def('stroke', (i) => i.paint('stroke'));
    def('fill', (i) => i.paint('fill', 'nonzero'));
    def('eofill', (i) => i.paint('fill', 'evenodd'));
    def('showpage', (i) => { i.finishPage(); });
    def('copypage', () => { });
    def('erasepage', () => { });

    // ---- fonts and text
    def('findfont', (i) => { i.push(new Font(keyOf(i.pop()), [1, 0, 0, 1, 0, 0])); });
    def('scalefont', (i) => { const s = i.popNum(), f = i.pop(); i.push(new Font(f.name, mmul(f.m, [s, 0, 0, s, 0, 0]))); });
    def('makefont', (i) => { const m = i.popMatrix(), f = i.pop(); i.push(new Font(f.name, mmul(f.m, m))); });
    def('setfont', (i) => { const f = i.pop(); if (!(f instanceof Font)) throw new PSError('typecheck', 'setfont'); i.gs.font = f; });
    def('selectfont', (i) => { const s = i.pop(), n = keyOf(i.pop()); i.gs.font = new Font(n, s instanceof Arr ? s.a.map(num) : [num(s), 0, 0, num(s), 0, 0]); });
    def('currentfont', (i) => { i.push(i.gs.font); });
    def('show', (i) => { i.showText(i.popStr()); });
    def('stringwidth', (i) => {
      const s = i.popStr().toString(), f = i.gs.font;
      const w = measure(f.name, decodeText(f.name, s)).w;
      const d = dapply(f.m, w, 0);
      i.push(real(d[0])); i.push(real(d[1]));
    });
    const advance = (i, dx, dy) => { const d = dapply(i.gs.ctm, dx, dy); i.gs.cp = [i.gs.cp[0] + d[0], i.gs.cp[1] + d[1]]; };
    def('widthshow', (i) => {
      const s = i.popStr().toString(), ch = String.fromCharCode(i.popInt()), cy = i.popNum(), cx = i.popNum();
      const parts = s.split(ch);
      parts.forEach((part, k) => {
        const piece = k < parts.length - 1 ? part + ch : part;
        if (piece) i.showText(Str.from(piece));
        if (k < parts.length - 1) advance(i, cx, cy);
      });
    });
    def('ashow', (i) => {
      const s = i.popStr().toString(), ay = i.popNum(), ax = i.popNum();
      for (const c of s) { i.showText(Str.from(c)); advance(i, ax, ay); }
    });
    def('awidthshow', (i) => {
      const s = i.popStr().toString(), ay = i.popNum(), ax = i.popNum(), ch = String.fromCharCode(i.popInt()), cy = i.popNum(), cx = i.popNum();
      for (const c of s) { i.showText(Str.from(c)); advance(i, ax + (c === ch ? cx : 0), ay + (c === ch ? cy : 0)); }
    });
    // charpath is only used by the prolog to size text (charpath pathbbox),
    // so the "outline" is the ink box of the string.
    def('charpath', (i) => {
      i.pop();
      const s = i.popStr().toString(), g = i.gs;
      const p = needPoint(i, 'charpath');
      const mt = measure(g.font.name, decodeText(g.font.name, s));
      const t = mmul(g.font.m, g.ctm);
      const at = (x, y) => [p[0] + x * t[0] + y * t[2], p[1] + x * t[1] + y * t[3]];
      const a = at(0, mt.bottom), b = at(mt.w, mt.bottom), c = at(mt.w, mt.top), d = at(0, mt.top);
      g.path.push(['M', a[0], a[1]], ['L', b[0], b[1]], ['L', c[0], c[1]], ['L', d[0], d[1]], ['Z']);
      g.cp = at(mt.w, 0);
    });

    // ---- images
    def('currentfile', (i) => { i.push({ file: i.scanners[i.scanners.length - 1] }); });
    def('readhexstring', (i) => {
      const buf = i.popStr(), f = i.pop();
      const bytes = f && f.file ? f.file.readHex(buf.n) : [];
      for (let k = 0; k < bytes.length; k++) buf.b[buf.o + k] = bytes[k];
      i.push(new Str(buf.b, buf.o, bytes.length));
      i.push(bytes.length === buf.n);
    });
    const image = (i, comps) => {
      const src = i.pop(), m = i.popMatrix(), bits = i.popInt(), h = i.popInt(), w = i.popInt();
      const rowBytes = Math.ceil((w * comps * bits) / 8);
      const need = rowBytes * h, data = [];
      let guard = 0;
      while (data.length < need && guard++ < need + 16) {
        let chunk = src;
        if (src instanceof Arr) { i.execProc(src); chunk = i.pop(); }
        if (!(chunk instanceof Str) || !chunk.n) break;
        for (let k = 0; k < chunk.n; k++) data.push(chunk.b[chunk.o + k]);
        if (!(src instanceof Arr)) break;
      }
      const sample = (row, n) => {
        if (bits === 8) return data[row * rowBytes + n] / 255;
        const bit = n * bits, byte = data[row * rowBytes + (bit >> 3)] || 0;
        return ((byte >> (8 - bits - (bit & 7))) & ((1 << bits) - 1)) / ((1 << bits) - 1);
      };
      const rgb = new Uint8Array(w * h * 3);
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) for (let c = 0; c < 3; c++) {
        rgb[(y * w + x) * 3 + c] = Math.round(255 * sample(y, comps === 3 ? x * 3 + c : x));
      }
      // image space -> user space is the inverse of the supplied matrix
      i.ops.push({ t: 'image', w, h, rgb, m: mmul(minv(m), i.gs.ctm), clip: i.gs.clip });
    };
    def('image', (i) => image(i, 1));
    def('colorimage', (i) => { const n = i.popInt(); const multi = i.pop(); if (multi) throw new PSError('rangecheck', 'colorimage with separate sources'); image(i, n); });
  }

  // ---------------------------------------------------------------- SVG output

  const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
  const rgb = (c) => '#' + c.map((v) => Math.round(v * 255).toString(16).padStart(2, '0')).join('');
  const f2 = (v) => String(Math.round(v * 100) / 100);

  function bmpDataUrl(w, h, data) {
    const row = (w * 3 + 3) & ~3, size = 54 + row * h;
    const b = new Uint8Array(size), dv = new DataView(b.buffer);
    b[0] = 66; b[1] = 77; dv.setUint32(2, size, true); dv.setUint32(10, 54, true);
    dv.setUint32(14, 40, true); dv.setInt32(18, w, true); dv.setInt32(22, h, true);
    dv.setUint16(26, 1, true); dv.setUint16(28, 24, true); dv.setUint32(34, row * h, true);
    for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
      const s = ((h - 1 - y) * w + x) * 3, d = 54 + y * row + x * 3;
      b[d] = data[s + 2]; b[d + 1] = data[s + 1]; b[d + 2] = data[s];
    }
    let bin = '';
    for (let k = 0; k < b.length; k += 0x8000) bin += String.fromCharCode.apply(null, b.subarray(k, k + 0x8000));
    const b64 = typeof btoa === 'function' ? btoa(bin) : Buffer.from(bin, 'binary').toString('base64');
    return 'data:image/bmp;base64,' + b64;
  }

  // Which way a matrix points the x axis on the page: 0 right, 1 up, 2 left, 3 down.
  function quadrant(m) {
    const ang = Math.atan2(-m[1], m[0]) / DEG;
    return ((Math.round(ang / 90) % 4) + 4) % 4;
  }

  // Ghostscript turns a landscape page upright when most of its text runs
  // sideways; do the same so plots made with "land" read normally. Text votes
  // by length; with no text, the coordinate system in use when painting votes.
  function orientation(ops) {
    const text = [0, 0, 0, 0], paths = [0, 0, 0, 0];
    for (const op of ops) {
      if (op.t === 'text') text[quadrant(op.m)] += op.s.trim().length;
      else if (op.q !== undefined) paths[op.q]++;
    }
    const votes = text.some((v) => v) ? text : paths;
    return votes.indexOf(Math.max(...votes));
  }

  function pageToSvg(page, opts) {
    const W = opts.pageWidth * RES, H = opts.pageHeight * RES;
    const box = opts.bbox ? [opts.bbox[0] * RES, H - opts.bbox[3] * RES, (opts.bbox[2] - opts.bbox[0]) * RES, (opts.bbox[3] - opts.bbox[1]) * RES] : [0, 0, W, H];
    const turn = opts.autoRotate === false ? 0 : orientation(page.ops);
    let outer = '', vw = box[2], vh = box[3], vx = box[0], vy = box[1];
    if (turn === 1) { outer = `translate(${H} 0) rotate(90)`; [vx, vy, vw, vh] = [H - box[1] - box[3], box[0], box[3], box[2]]; }
    else if (turn === 3) { outer = `translate(0 ${W}) rotate(-90)`; [vx, vy, vw, vh] = [box[1], W - box[0] - box[2], box[3], box[2]]; }
    else if (turn === 2) { outer = `translate(${W} ${H}) rotate(180)`; [vx, vy] = [W - box[0] - box[2], H - box[1] - box[3]]; }

    // Where the ink is, so a viewer can trim the empty page around a plot.
    const NUM = /-?\d+(?:\.\d+)?(?:e-?\d+)?/g;
    const dBox = (d) => {
      const v = d.match(NUM);
      if (!v || v.length < 2) return null;
      const b = [Infinity, Infinity, -Infinity, -Infinity];
      for (let k = 0; k + 1 < v.length; k += 2) {
        const x = +v[k], y = +v[k + 1];
        if (x < b[0]) b[0] = x; if (x > b[2]) b[2] = x;
        if (y < b[1]) b[1] = y; if (y > b[3]) b[3] = y;
      }
      return b;
    };
    const clipBoxes = new Map();
    const clipBox = (c) => {
      if (!c) return null;
      if (!clipBoxes.has(c.id)) {
        let b = dBox(c.d);
        const up = clipBox(c.parent);
        if (b && up) b = [Math.max(b[0], up[0]), Math.max(b[1], up[1]), Math.min(b[2], up[2]), Math.min(b[3], up[3])];
        clipBoxes.set(c.id, b || up);
      }
      return clipBoxes.get(c.id);
    };
    const ink = [Infinity, Infinity, -Infinity, -Infinity];
    const addInk = (b, clip, pad) => {
      if (!b) return;
      b = [b[0] - pad, b[1] - pad, b[2] + pad, b[3] + pad];
      const c = clipBox(clip);
      if (c) b = [Math.max(b[0], c[0]), Math.max(b[1], c[1]), Math.min(b[2], c[2]), Math.min(b[3], c[3])];
      if (b[2] < b[0] || b[3] < b[1]) return;
      if (b[0] < ink[0]) ink[0] = b[0]; if (b[1] < ink[1]) ink[1] = b[1];
      if (b[2] > ink[2]) ink[2] = b[2]; if (b[3] > ink[3]) ink[3] = b[3];
    };

    const clips = new Map();
    const useClip = (c) => { for (let n = c; n; n = n.parent) clips.set(n.id, n); return c ? ` clip-path="url(#${opts.idPrefix}c${c.id})"` : ''; };
    let body = '', open = null;
    for (const op of page.ops) {
      const cid = op.clip ? op.clip.id : 0;
      if (cid !== open) {
        if (open !== null) body += '</g>';
        body += `<g${useClip(op.clip)}>`;
        open = cid;
      }
      if (op.t === 'fill') {
        // A white fill over the whole frame is background, not ink.
        if (!(op.color[0] > 0.99 && op.color[1] > 0.99 && op.color[2] > 0.99)) addInk(dBox(op.d), op.clip, 0);
        body += `<path d="${op.d}" fill="${rgb(op.color)}"${op.rule === 'evenodd' ? ' fill-rule="evenodd"' : ''}/>`;
      } else if (op.t === 'stroke') {
        addInk(dBox(op.d), op.clip, op.w / 2);
        body += `<path d="${op.d}" fill="none" stroke="${rgb(op.color)}" stroke-width="${f2(op.w)}"`;
        if (op.cap) body += ` stroke-linecap="${['butt', 'round', 'square'][op.cap]}"`;
        if (op.join) body += ` stroke-linejoin="${['miter', 'round', 'bevel'][op.join]}"`;
        if (op.dash.length && op.dash.some((v) => v > 0)) body += ` stroke-dasharray="${op.dash.map(f2).join(' ')}"${op.dashOff ? ` stroke-dashoffset="${f2(op.dashOff)}"` : ''}`;
        body += '/>';
      } else if (op.t === 'text') {
        const m = op.m, size = Math.sqrt(Math.abs(m[0] * m[3] - m[1] * m[2])) || 1;
        const css = cssFont(op.font);
        const k = (v) => String(Math.round((v / size) * 1e5) / 1e5);
        if (op.s.trim()) {
          const run = op.s.length * 0.56, ex = m[4] + m[0] * run, ey = m[5] + m[1] * run;
          addInk([Math.min(m[4], ex), Math.min(m[5], ey), Math.max(m[4], ex), Math.max(m[5], ey)], op.clip, size);
        }
        body += `<text transform="matrix(${k(m[0])} ${k(m[1])} ${k(-m[2])} ${k(-m[3])} ${f2(m[4])} ${f2(m[5])})" font-family='${css.family}' font-size="${f2(size)}"`;
        if (css.weight !== 'normal') body += ' font-weight="bold"';
        if (css.style !== 'normal') body += ' font-style="italic"';
        if (css.stretch) body += ` font-stretch="${css.stretch}"`;
        body += ` fill="${rgb(op.color)}" xml:space="preserve">${esc(op.s)}</text>`;
      } else if (op.t === 'image') {
        addInk(dBox([[0, 0], [op.w, 0], [0, op.h], [op.w, op.h]].map(([x, y]) => (op.m[0] * x + op.m[2] * y + op.m[4]) + ' ' + (op.m[1] * x + op.m[3] * y + op.m[5])).join(' ')), op.clip, 0);
        body += `<image width="${op.w}" height="${op.h}" preserveAspectRatio="none" style="image-rendering:pixelated" transform="matrix(${op.m.map((v) => Math.round(v * 1e4) / 1e4).join(' ')})" href="${bmpDataUrl(op.w, op.h, op.rgb)}"/>`;
      }
    }
    if (open !== null) body += '</g>';

    let defs = '';
    for (const c of Array.from(clips.values()).sort((a, b) => a.id - b.id)) {
      defs += `<clipPath id="${opts.idPrefix}c${c.id}"${c.parent ? ` clip-path="url(#${opts.idPrefix}c${c.parent.id})"` : ''}><path d="${c.d}"${c.rule === 'evenodd' ? ' clip-rule="evenodd"' : ''}/></clipPath>`;
    }
    const width = vw / RES, height = vh / RES;
    const svg = `<svg xmlns="http://www.w3.org/2000/svg" viewBox="${f2(vx)} ${f2(vy)} ${f2(vw)} ${f2(vh)}" width="${f2(width)}pt" height="${f2(height)}pt">`
      + `<rect x="${f2(vx)}" y="${f2(vy)}" width="${f2(vw)}" height="${f2(vh)}" fill="#fff"/>`
      + (defs ? `<defs>${defs}</defs>` : '')
      + `<g${outer ? ` transform="${outer}"` : ''}>${body}</g></svg>`;
    // The ink box in the turned page's coordinates, kept inside the page.
    let box2 = null;
    if (ink[2] > ink[0] && ink[3] > ink[1]) {
      let [x0, y0, x1, y1] = ink;
      if (turn === 1) [x0, y0, x1, y1] = [H - y1, x0, H - y0, x1];
      else if (turn === 3) [x0, y0, x1, y1] = [y0, W - x1, y1, W - x0];
      else if (turn === 2) [x0, y0, x1, y1] = [W - x1, H - y1, W - x0, H - y0];
      x0 = Math.max(x0, vx); y0 = Math.max(y0, vy); x1 = Math.min(x1, vx + vw); y1 = Math.min(y1, vy + vh);
      if (x1 > x0 && y1 > y0) box2 = [x0, y0, x1 - x0, y1 - y0];
    }
    return { svg, width, height, ink: box2 };
  }

  // The same picture with the blank paper trimmed away, leaving a margin
  // (a fraction of the larger side). For showing on a screen; the untrimmed
  // SVG is the faithful page.
  function trim(page, margin) {
    if (!page.ink) return page.svg;
    const [x, y, w, h] = page.ink, pad = Math.max(w, h) * (margin === undefined ? 0.03 : margin);
    const vb = [x - pad, y - pad, w + 2 * pad, h + 2 * pad];
    return page.svg
      .replace(/^<svg ([^>]*?)viewBox="[^"]*" width="[^"]*" height="[^"]*">/, `<svg $1viewBox="${vb.map(f2).join(' ')}" width="${f2(vb[2] / RES)}pt" height="${f2(vb[3] / RES)}pt">`)
      .replace(/<rect x="[^"]*" y="[^"]*" width="[^"]*" height="[^"]*" fill="#fff"\/>/, `<rect x="${f2(vb[0])}" y="${f2(vb[1])}" width="${f2(vb[2])}" height="${f2(vb[3])}" fill="#fff"/>`);
  }

  let renderSeq = 0;

  // Run PostScript and return one SVG per page. Errors do not throw: whatever
  // was drawn before the error is returned, with the message in `error`.
  function render(ps, opts) {
    opts = Object.assign({ pageWidth: 612, pageHeight: 792, eps: false }, opts || {});
    const interp = new Interp(opts);
    let error = null;
    try { interp.run(ps); } catch (e) {
      if (e instanceof StopSignal) { /* quit */ }
      else if (e instanceof ExitSignal) error = 'exit outside a loop';
      else if (e instanceof PSError) error = e.message;
      else throw e;
    }
    interp.finishPage();
    let bbox = null;
    if (opts.eps) {
      const m = /^%%BoundingBox:?\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)/m.exec(ps);
      if (m) bbox = m.slice(1).map(Number);
      if (bbox && (bbox[2] <= bbox[0] || bbox[3] <= bbox[1])) bbox = null;
    }
    const idPrefix = 'ps' + (++renderSeq) + '-';
    const pages = interp.pages.map((p, n) => pageToSvg(p, Object.assign({}, opts, { bbox, idPrefix: idPrefix + n + '-' })));
    return { pages, error, messages: interp.messages, stack: interp.os.length };
  }

  return { render, trim, Interp, PSError, RES };
});
