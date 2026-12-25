# Aftermath: a living manual

Aftermath is a stack language for analysing measured data (time histories,
spectra, shock response, statistics and plots), written by Greg Lobser.

This repository wraps Aftermath 5.03 in a web page: the real interpreter,
compiled to WebAssembly, with a tour, runnable examples, a workbench and a
searchable reference for all 842 built-in commands.

**Open it:** https://dlobser.github.io/Aftermath/

## What is here

| Folder | What it holds |
| --- | --- |
| `am501/` | The original Aftermath source and class library, unmodified. |
| `docs/` | The web page. Static files, no dependencies. GitHub Pages serves this folder. |
| `build/` | Scripts that produce `docs/` from `am501/`. |
| `NOTES-for-the-author.md` | Things noticed in the source while porting, with file and line. |

## How it works

- **The interpreter** is the original C, compiled with Emscripten. The only
  new C is `build/web_shim.c`, which replaces the wait-for-the-keyboard loop
  with a function the page calls one line at a time, and hands `system()` to
  the page.
- **The class library** (`am501/am/classes/*.am`) is packed into the
  WebAssembly file system and loaded with `"ClassName" load` as usual.
- **Plots.** Aftermath writes PostScript and calls `psam` and `ps2pdf`. In
  the page, `docs/am-system.js` does what `psam` does, and `docs/ps.js` is a
  small PostScript interpreter that runs Aftermath's own prolog and draws to
  SVG.
- **The reference** is extracted from the `/*h# ... */` help comments in the
  C source (564 commands). The 278 commands with no help text were drafted
  from reading the code; those drafts live in `build/drafts/*.json` and are
  marked as drafts on the page. To correct one, edit the JSON and run
  `bash build/make_site.sh`. Better still, add the help comment to the C
  source: the draft is ignored as soon as the source documents the command.

## Run it locally

Any static web server will do. From the repository root:

```
python -m http.server 8000 --directory docs
```

then open http://localhost:8000. (Opening `index.html` straight from disk
does not work: browsers will not start the interpreter from a `file:` page.)

## Rebuild

After changing an example, the tour, a draft, or the class library's help
(needs Python 3 and Node):

```
bash build/make_site.sh
```

This regenerates the prologs, the reference and the library index, then runs
every example and every tour cell through the interpreter and fails if one
does not behave as written.

After changing the C source or the class library itself (needs the
[Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html),
about 1 GB):

```
EMSDK=/path/to/emsdk bash build/build.sh
```

The build copies the source to a scratch folder, pads the variable-length
`AssertStack` calls that WebAssembly will not link (`build/pad_calls.py`),
compiles, and writes `docs/am.js` and `docs/am.wasm`. `am501/` is never
written to.

When you publish a change, bump `data-version` in `docs/index.html` (and the
matching `?v=` on the three file names beside it) so browsers fetch the new
files.

Try a program from the command line, with plots saved as SVG:

```
node build/run.cjs --dump out docs/examples/bike-ride.am
```

## What differs from Aftermath on a workstation

- No shell: `psam`, `epsam`, `ps2pdf`, `rm`, `cp` and `mv` are handled by the
  page, anything else is skipped with a note.
- Files live in the browser session. The workbench can add a data file from
  your computer and save files a program wrote.
- A program that waits for the keyboard gets an empty line.
- The Gnuplot and Tk plotting classes have nothing to talk to.

## Credits

Aftermath is copyright 1991, 2000, 2015 Greg Lobser, and is published here
with his permission. All rights remain with him.

The web page, the PostScript renderer and the draft documentation were made
as a gift to him in December 2026.
