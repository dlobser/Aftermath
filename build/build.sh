#!/usr/bin/env bash
#
# Build Aftermath for the browser.
#
#   EMSDK=/path/to/emsdk  ./build/build.sh
#
# Needs the Emscripten SDK (https://emscripten.org). Produces docs/am.js and
# docs/am.wasm. The original source under am501/ is never modified: the files
# are copied to a scratch directory first.
#
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
REPO="$(dirname "$HERE")"
SRC="$REPO/am501/am/source/am"
CLASSES="$REPO/am501/am/classes"
OUT="$REPO/docs"
WORK="${WORK:-$REPO/.wasm-build}"

: "${EMSDK:?Set EMSDK to the emsdk directory}"
export EM_CONFIG="$EMSDK/.emscripten"
export PATH="$EMSDK/upstream/emscripten:$PATH"
EMCC="emcc"

rm -rf "$WORK"; mkdir -p "$WORK/src" "$WORK/classes"

# The same file list as the original Makefile.
FILES="am ClassRoot ClassBoolean ClassClass ClassExname ClassFileio ClassInt
ClassList ClassMark ClassOMatrix ClassMatrix ClassName ClassObj ClassReal
ClassSignal ClassString ClassTable ClassUser ClassVector ClassVector2
ClassXary abheader amplots btable2 dict2 document eispack errormsg filter
fitxy global interp lex mfile mfile_list must sspline stack ts wav wavelet
init"

cp "$SRC"/*.h "$WORK/src/"
for f in $FILES; do cp "$SRC/$f.c" "$WORK/src/"; done
cp "$HERE/web_shim.c" "$WORK/src/"

# The one change to the original: free up the name interpreter() (see web_shim.c).
sed -i 's/^void interpreter(int stat,int dummy)/void interpreter_orig(int stat,int dummy)/' "$WORK/src/am.c"

# Pad four old-style variable-length calls (see pad_calls.py).
"${PYTHON:-python}" "$HERE/pad_calls.py" "$WORK/src"

# The class library, minus editor leftovers.
cp "$CLASSES"/*.am "$WORK/classes/"
cp "$CLASSES"/*.mtp "$CLASSES"/*.wtp "$WORK/classes/" 2>/dev/null || true
rm -f "$WORK/classes/"\#*

CFLAGS="-O2 -std=gnu89 -w
 -Wno-error=implicit-function-declaration -Wno-error=implicit-int
 -Wno-error=int-conversion -Wno-error=incompatible-pointer-types
 -Wno-error=incompatible-function-pointer-types -Wno-error=return-type
 -Wno-error=return-mismatch"

cd "$WORK/src"
OBJS=""
for f in $FILES web_shim; do
  # shellcheck disable=SC2086
  $EMCC $CFLAGS -c "$f.c" -o "$f.o"
  OBJS="$OBJS $f.o"
done

# shellcheck disable=SC2086
$EMCC -O2 $OBJS -lm -o "$OUT/am.js" \
  -sMODULARIZE=1 -sEXPORT_NAME=createAftermath \
  -sENVIRONMENT=web,worker,node \
  -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=64MB -sSTACK_SIZE=16MB \
  -sEMULATE_FUNCTION_POINTER_CASTS=1 \
  -sEXIT_RUNTIME=0 -sFORCE_FILESYSTEM=1 \
  -sEXPORTED_FUNCTIONS=_main,_am_eval,_am_stack,_malloc,_free \
  -sEXPORTED_RUNTIME_METHODS=FS,ccall,cwrap,ENV,UTF8ToString,stringToUTF8,lengthBytesUTF8 \
  --embed-file "$WORK/classes@/am/classes" \
  ${EXTRA_LDFLAGS:-}

ls -la "$OUT/am.js" "$OUT/am.wasm"

# The rest needs no compiler; see build/make_site.sh.
bash "$REPO/build/make_site.sh"
