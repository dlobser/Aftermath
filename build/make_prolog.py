"""
make_prolog.py - build the PostScript prologs that psam and epsam prepend.

Mirrors source/ps/Makefile: psam uses global+plotting+tables+viewgraphs, epsam
adds art+eps. Like buildprolog.c, everything from '%' to the end of a line is
dropped. Output is plain PostScript text for the page to fetch.

Usage: python make_prolog.py <am501/am/source/ps> <site-dir>
"""
import sys
from pathlib import Path

src, out = Path(sys.argv[1]), Path(sys.argv[2])
SETS = {
    "psam": ["global", "plotting", "tables", "viewgraphs"],
    "epsam": ["global", "plotting", "tables", "viewgraphs", "art", "eps"],
}
for name, parts in SETS.items():
    lines = []
    for part in parts:
        for line in (src / f"{part}.prolog").read_text(encoding="latin-1").splitlines():
            cut = line.find("%")
            line = (line if cut < 0 else line[:cut]).rstrip()
            if line.strip():
                lines.append(line)
    (out / f"prolog-{name}.ps").write_text("\n".join(lines) + "\n", encoding="latin-1", newline="\n")
    print(f"make_prolog: {name} {len(lines)} lines")
