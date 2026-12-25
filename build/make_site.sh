#!/usr/bin/env bash
# Rebuild everything in docs/ that does not need the C compiler:
# the PostScript prologs, the command reference, the library index, and the
# example gallery (which also runs every example and tour cell as a test).
#
#   bash build/make_site.sh
#
# Needs Python 3 and Node. Run it after editing an example, the tour, a draft
# in build/drafts/, or anything under am501/.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"
cd "$REPO"
PY=python3; python3 -c "" >/dev/null 2>&1 || PY=python   # (on Windows "python3" can be a stub)

$PY build/make_prolog.py     am501/am/source/ps docs
$PY build/extract_reference.py am501/am/source/am docs/reference.json
$PY build/make_library.py    am501/am/classes   docs
node build/make_examples.cjs
