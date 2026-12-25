"""
pad_calls.py - make four old-style variable-length calls legal WebAssembly.

AssertStack, AssertS, AssertItem and AssertI are defined with a fixed list of
parameters but called with however many the caller needs, e.g.

    AssertStack(1, doint)          /* defined with 18 parameters */

A native C compiler lets that slide. WebAssembly checks every call against the
function's signature and traps on a mismatch, so this script pads each call
with trailing zeros up to the defined length. It runs on the scratch copy of
the source made by build.sh; the originals are untouched.

Usage: python pad_calls.py <dir-with-c-files>
"""
import re
import sys
from pathlib import Path

ARITY = {"AssertStack": 18, "AssertS": 17, "AssertItem": 7, "AssertI": 8}
NAME = re.compile(r"\b(" + "|".join(ARITY) + r")\s*\(")


def split_args(text, start):
    """text[start] is just past '('. Return (args, index_of_closing_paren)."""
    depth, args, cur, i = 0, [], [], start
    quote = None
    while i < len(text):
        c = text[i]
        if quote:
            cur.append(c)
            if c == "\\":
                cur.append(text[i + 1]); i += 1
            elif c == quote:
                quote = None
        elif c in "\"'":
            quote = c; cur.append(c)
        elif c in "([{":
            depth += 1; cur.append(c)
        elif c in ")]}":
            if depth == 0:
                args.append("".join(cur))
                return args, i
            depth -= 1; cur.append(c)
        elif c == "," and depth == 0:
            args.append("".join(cur)); cur = []
        else:
            cur.append(c)
        i += 1
    raise ValueError("unbalanced call")


def pad(text):
    out, pos, changed = [], 0, 0
    for m in NAME.finditer(text):
        if m.start() < pos:
            continue
        name = m.group(1)
        args, close = split_args(text, m.end())
        if len(args) == 1 and not args[0].strip():
            continue                      # a declaration: extern Long AssertStack();
        missing = ARITY[name] - len(args)
        if missing <= 0:
            continue                      # the definition, or already full
        out.append(text[pos:close])
        out.append(",0" * missing)
        pos = close
        changed += 1
    out.append(text[pos:])
    return "".join(out), changed


def main():
    total = 0
    for path in sorted(Path(sys.argv[1]).glob("*.c")):
        src = path.read_text(encoding="latin-1")
        new, n = pad(src)
        if n:
            path.write_text(new, encoding="latin-1", newline="")
            total += n
    print(f"pad_calls: padded {total} calls")


if __name__ == "__main__":
    main()
