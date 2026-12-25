# Found while porting

Nothing under `am501/` was changed to make the web version. These are things
noticed while reading the source closely enough to compile it for the browser
and to draft the missing help text. Most come from reading alone; the ones
marked **(ran)** were seen happening in the WebAssembly build. Line numbers
refer to the files in `am501/am/source/am/` unless another folder is named.
Treat each as "worth a look", not as a verdict.

## Seen while running

- **`signal:mavg` uses `na` before it is set** (`ClassSignal.c:7001`). `na` is
  never assigned from `navg`, so the loop bounds are whatever was in memory.
  In the browser build `15 1 x mavg` returns a signal with zero points. **(ran)**
- **`regression` on a signal returns zeros** (`ClassOMatrix.c:353, 362`): the
  signal branch sets the global `datax = s->data` and then reads `*data++`
  from the uninitialised local `data`. The vector branch is fine, so
  `1 v coef regression` works where `1 s coef regression` does not. **(ran)**
- **`omatrix:eigen_sym`** (`ClassOMatrix.c:3480, 3506-3507`): `copy_mat` /
  `get_mat` in `eispack.c` take a `struct matrix` but are handed a
  `struct omatrix`, whose layout differs. It stops with a memory fault. **(ran)**
- **`omatrix:writebwbmp`** (`ClassOMatrix.c:2688`):
  `strcmp(S1,'little-endian')` has single quotes, so an int is passed as a
  pointer. It crashes and leaves an empty file. **(ran)** Further down, 2749
  writes `header.size` where `infoheader.size` (40) belongs, `swab4` is applied
  to 2-byte shorts, and `AssertStack` checks 2 items while 3 are popped.
- **`omatrix:write`** (`ClassOMatrix.c:2337, 2349`): `datax = m->data` sets a
  global, then `fwrite(data, ...)` uses the uninitialised local `data`. The
  header is right and the values are garbage, so `read` cannot round-trip. **(ran)**
- **Two colours in `ClassPlots_colors.am`**: line 129 has `{ } ::adjustHue`,
  which switches off the hue wrap-around, and lines 538-539 call `setHSV` a
  second time with hues of -90 and -60. Together they make `color_bm` and
  `color_mm` come out with a negative green component (0.9, -0.9, 0.18), which
  a PDF viewer clamps to red. The reference `testcolor.pdf` in the same folder
  shows the intended colours, so this looks like a leftover experiment. **(ran)**
- **`testcolor.am`**: the `NoteNames` line stops with
  `Stack type error encountered with "<list> index"`. **(ran)**
- **`stacksize`** (`ClassRoot.c:1692-1696`): three leftover debug `printf`
  lines ("getstksize-1..3") print on every call.
- **After an error inside `functionx`** the interpreter printed
  `The context stack is full!` six times before stopping. **(ran)**

## Uninitialised or stale variables

- `ClassVector2.c:435` (`vctordiv`, real divisor): the loop bound is `np`,
  which is never set in that branch (`anp` was probably meant).
- `ClassVector.c:829, 837-838` (`shock1`): the filter coefficients use `dt`,
  which is never assigned (only `DT = s->dt` at 810); `npsw` at 804 is read
  and unused.
- `ClassVector.c:304` (`getvi1i2`, used by `fetch` and `truncate`): with a real
  start value and an integer count, `i2` is still 0, so the search for `t1`
  stops at index 1.
- `ClassSignal.c:4549` (`afft`): `z[0]`, `z[1]` are set from `re` / `im`,
  uninitialised on the first segment and stale afterwards.
- `ClassSignal.c:6225` (`fetch`): passes an uninitialised `n` to `geti1i2` as
  the point limit.
- `ClassSignal.c:3810` (`sbread`): the error message prints uninitialised
  `ncal` instead of `typ`.
- `ClassOMatrix.c:869-870, 897-898` (`ijmax`, `ijmin`): on an empty matrix the
  uninitialised row and column are pushed.
- `ClassOMatrix.c:818, 842` (`nc`, `nr`): `Result(doint,&nc)` records the
  address of a local, so a following `=` reads a dead stack slot.
- `ClassOMatrix.c:6122-6123` (`op4readcol`): `signal` is uninitialised when
  the top item is neither a matrix nor a signal.
- `ClassRoot.c:597` (`cnvreal`, used by `cnvr`): the `sscanf` result is not
  checked, so a non-numeric string returns an uninitialised real.
- `mfile_list.c:533-534` (`m_mreadPos`, type `m`): `t1 = rt1; dt = rdt;`
  overwrites the values just read with uninitialised floats.
- `mfile_list.c:619` (`m_mreadPos`, type `L`): on open failure it pushes the
  uninitialised `m` as an omatrix.
- `mfile_list.c:267` (`mListwrite`): the "Unable to open forma file" message
  prints the uninitialised `fname` where `Fname` was meant.
- `wav.c:316` (`wavread`): passes an uninitialised `t1` to `geti1i2`, so
  ranges given as times use a garbage origin (integer ranges are fine).
- `must.c:1733`: `dt`, `t1`, `nb`, `nread` are tested uninitialised when the
  header lacks those keys. `must.c:1787`: `key` is stale when dtype came from
  the nbytes line, so `Dtype` can be overwritten.
- `amplots.c:538-540` (`pltdraw3d`): `Linx/Liny/Linz` are computed from
  `xd, yd, zd` before those are read from the stack, so the lin/log choice
  comes from the previous `grid3d` / `backwall` / `rightwall` call.

## Loops that can run forever or past the end

- `ClassVector2.c:467-486` (`vctoredit`): a sample exactly equal to `cutlo` or
  `cuthi` is neither good nor bad, so the do/while never advances. If the first
  sample of the window is out of range and `i1` is 0, `left` becomes -1 and
  `t[-1]` is the interpolation anchor.
- `ClassVector2.c:2185-2221` (`vctorsplint_mono`): the halving loop cannot end
  if `va`'s y-values decrease across an interval.
- `ClassVector2.c:429, 1204` (`vctordiv` / `vctormul`, two vectors): the loop
  runs to `anp` instead of the common length `np` (`vctorsub` at 2409 is right).
- `ClassVector2.c:508-513` (`vctorenvelope`, empty a) and `2578-2581`
  (`vctortruncate`): `np` is clamped to the destination capacity but the copy
  still writes the unclamped count.
- `ClassVector2.c:2681-2698` (`vfunctiony`): `v[10]` arrays with no limit on
  the number of vectors taken from the stack.
- `ClassSignal.c:7212` (`phasederive`): the second loop never advances `t`, so
  only point 0 gets the windowed difference.
- `ClassSignal.c:5293` (`convolvecirc`): the wrap-around loop pairs `s1[0]`
  with `t[nb-1]` instead of `t[i]`; right only when both signals have the same
  length.
- `ClassSignal.c:1379` (`aread`): the read is never limited to `mp`
  (`geti1i2` ignores its `mp` argument), so a long file overruns the signal.
- `ClassSignal.c:6296` (`fft2`): divides `n+1` elements (`i<=n`).
- `ClassSignal.c:1251` (`binarylistread`): computes the largest `mp` into
  `minnp`, so the size check passes when only the biggest signal fits. The
  file is never closed (1202-1290).
- `ClassOMatrix.c:6182-6195` (`op4readcol`): a `kcol` beyond the last column
  loops forever. `6057-6066` (`op4read`): after the free/malloc that enlarges
  the matrix, `am` still points at the freed block and the zero-fill writes
  into it.
- `ClassOMatrix.c` `readbwbmp` / `readcolorbmp`: neither checks the image size
  against the matrix `mp`; `readcolorbmp` ignores `header.offset` and the
  bits-per-pixel field.
- `ts.c:1326` (`cdfunique`): `while(x[i]==x1) i++` has no `i<n` bound.
- `ts.c:1374-1376` (`beziermonotone`): `push(dovector,&vin)` passes the address
  of a local pointer and then calls `getmp()`, the signal routine.
- `amplots.c:181, 186` (`pltsdraw`): the chunk loop uses `k1` where `k` is
  meant, so a signal longer than `NPLOT` (1,000,000 points) redraws the first
  chunk and never the rest.
- `must.c:625-637` (`mustread_8u`): `start` never advances (the `ApplyEDITS`
  that did it is commented out at 629), so reads over 8192 samples repeat the
  first buffer.
- `wav.c:58-65` (`positionstr`): never exits if the "fmt " or "data" chunk is
  missing. `wav.c:121`: `NumSamples` comes from the RIFF `ChunkSize` rather
  than `Subchunk2Size`, so `wavread` can read past the audio data.
- `ClassRoot.c:2108` (`fgetscr`, used by `inparsecsv`): `if(*sp != ',')` tests
  the byte after the line; the read loop at 2107 has no bound on the 8192-byte
  buffer and only CR ends a line, so an LF-only file is read as one line.
- `mfile.c:26` and `mfile_list.c:30` against `init.c:51`: `LOLD` is declared
  `extern ListP *LOLD` but defined as `struct list *LOLD[20]`, so lists nested
  more than about three deep overrun.

## Error paths

- `ClassVector2.c:2037-2039, 2074-2075, 2148-2150, 2244-2245` (`splint` /
  `splint_mono` error path): pushes `vb`, which is never assigned, and calls
  `Resultpr(doreal,x)` with a double instead of `&x`; `yb` is not freed.
- `ClassVector2.c:804-808` (`vctorhistogram`): on "too many bins" it returns
  with all four operands consumed and no `dostop()`.
- `ClassVector2.c:605-609` (`vpack`): `AssertStack` checks two items, three
  are popped.
- `ClassVector.c:1112` (`vctoradd`): after `vctorCompatible` reports
  incompatible x-values there is no return, so the addition still happens.
- `ClassOMatrix.c:5990, 6037, 6141` (op4 commands): `dostop()` after a failed
  `fopen` has no `return`, so `fread` runs on NULL. `op4dimensions` never
  closes its file.
- `ClassOMatrix.c:6409, 6415` (`partition`, integer form): the range check
  tests only `i1<0` and `i2>nr-1` (same for j), so a reversed range slips by.
- `ClassRoot.c:2023, 2060, 2178` (`inparse`, `inparse1`, `in`):
  `s[strlen(s)-1]='\0'` runs before the `fgets` NULL check.
- `ClassRoot.c:2009, 2045, 2095, 2163`: `if((strlen(s)>0)&&(n==0)) n=1;`
  reports a count of 1 for a line holding only delimiters (the same line is
  commented out in `parse` at 1978).
- `ClassSignal.c:3232` (`newedits`): calls `fclose(fe)` when no edits file
  existed. `ClassSignal.c:1733`: the "Tag space already full!" path in `tag`
  leaves `storing` set for the next command.
- `mfile_list.c:455` (`mListread`): `fread` on `fp` before the `fp==NULL`
  test, and the error branch calls `fclose(NULL)`.
- `mfile.c:413-553` (`get_imatrix`): never returns a negative value, so the
  "Unable to find matrix" branches in the `mread` routines look unreachable.
  `mfile.c:1614` (`m_mheader`): pushes `Lmain->d`, NULL when the file has no
  named items.
- `amplots.c:97` (`pltland`) and `220` (`pltspline`): no `pltcheck`, so they
  `fprintf` to a NULL file when no plot file is open.
- `wav.c:258-261` (`wavsummary`): goes on to `readWavHeader(NULL)` after a
  failed `fopen`.

## Logic that looks unintended

- `ClassRoot.c:1540` (`dowithin`, the `ordered?` word): `cmp()` returns -2 for
  mismatched types, which passes the `<=0` tests, so items of different types
  count as ordered.
- `ClassRoot.c:1375` (`dooparen`, `begin`): `cxpush(ctx(0,&tst))` is called
  after `pop()`, so the context pushed is that of the item beneath the class.
- `ClassRoot.c:1074, 1111` (`cnvn`, `cnvs`): `(MessageP)(spc(sp))!=dostr`
  compares the stack slot address (missing `*`), so it is always true; it
  works only because of the leading-quote check that follows.
- `ClassRoot.c:2564, 2568` (`swab?`): `ifswab` is an `int` (`init.c:54`) but
  is read and written as a `Long`; same for `ifeditsfull` at 2612 / 2616.
- `ClassRoot.c:937` (`GetPid`): `Resultps(doint,&pid)` copies the Long as if
  it were a string. `ClassSignal.c:1798` (`tagfield`): `Resultps(dosignal,s)`
  does the same with a signal struct.
- `ClassSignal.c:323` and `ClassVector.c:204` (`cmpsignal`, `cmpvector`):
  empty bodies, so `eq` / `lt` on two signals or vectors neither pop the
  operands nor return a defined value.
- `ClassSignal.c:1781` (`tagfield`): a store with `nf` equal to the field
  count is silently dropped, because the append test is `nf>ntag`.
- `ClassSignal.c:8714` (`swrite`): shifts the sample left and writes the first
  2 bytes of the long, which are zero on a little-endian host, so every sample
  is written as 0; `sbread` reads the same way. `8706` writes `sizeof(long)`
  bytes from the `int nte`.
- `ClassSignal.c:1191` (`binarywrite`): sets the signal's `t1` to 0,
  apparently copied from `binaryread`.
- `ClassList.c:772-774` (`listsort`): the head-node fix-up swaps `->d` but not
  `->c`, so a list mixing ints and reals ends with mismatched class and data.
- `init.c:192`: `window = RectangularWindow` assigns the selector command, not
  `rectangular`, so until a window command runs `afft` / `xpsd` take the
  overlapping-window path. `init.c:198` with `ClassSignal.c:892`: `abread` is
  installed in the string dictionary but its stack check needs a signal on
  top, so as installed it can only raise a stack error.
- `wav.c:161-166, 173-180`: 8-bit samples are read into a signed `char` before
  `c/128-1`. `wav.c:408` onward: `wavwrite` byte-swaps when `swab?` is false
  (the default), which gives an invalid file on little-endian hosts, while
  `wavread` never swaps.
- `must.c:852`: the swab branch of `mustread_16u` takes bytes `j+2`, `j+1`,
  apparently copied from the 24-bit reader.
- `ClassVector.c:681, 935` (the help text for `shock` / `shock2`): it says a
  negative `f1` gives logarithmic spacing, but the code makes negative `f1`
  linear and positive logarithmic.
- `vector:bezier` (`ts.c`) is an unfinished stub: it pops five arguments, sums
  a polyline length and returns nothing.
- `ClassRoot.c:1435` with `ClassXary.c:130-131` (`return`): `ifreturn=3`
  unwinds exactly two function levels; inside a `repeat` / `for` / `while`
  body the loop goes on iterating.
- `lex.c` maps `!` to the word `drop` and `#` to a comment, so the dictionary
  entries `!` and `dohash` cannot be reached through their one-character names.
- `interp.c`, `parse()`: contains a stray `printf("w = (%s)\n",w);`.

## Housekeeping

- `am/README` still says "am304" and mentions `examples`, `benchmarks` and
  `zlib` folders that are not in the 5.01 archive.
- The archive holds a few editor leftovers (`#dict2.c#`, `am.exe.stackdump`).
- Compiling for a 64-bit Windows target fails at run time because `Ptr` and
  `Long` are `typedef long` (32 bits there) and hold pointers. WebAssembly is
  a 32-bit target, which is why the browser build works without touching this.
- Calls to `AssertStack`, `AssertS`, `AssertItem` and `AssertI` pass fewer
  arguments than the functions declare (270 call sites). C compilers allow it;
  WebAssembly does not, so the build pads those calls in a scratch copy
  (`build/pad_calls.py`).
