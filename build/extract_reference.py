"""
extract_reference.py - build the command reference from the C source.

Aftermath documents its built-in commands in place, in comments that the
original help builder (source/help/gethelp.c, build_help.am) reads:

    /*h#f*/ void sgnlfft()          the function that implements a command
    /*h# Calculate the fast ...     description text
    /*h#i(signal:s)Time history*/   an input, in the order it is popped
    /*h#o(real:r)*/                 an output
    /*h#ia1b2(list:L)*/             input at position 1 of stack picture "a"
                                    and position 2 of picture "b"
                                    (lower case = reading, upper = writing)

Commands are tied to functions by the dcinstall("name", ..., cfunc, dictX)
calls in each class's Init function. This script joins the two and writes
one JSON record per command. Where the source says "waiting for further
documentation", a draft from build/drafts/*.json is merged in and marked.

Usage: python extract_reference.py <am501/am/source/am> <out.json> [--bodies DIR]
"""
import json
import re
import sys
from pathlib import Path

SRC = Path(sys.argv[1])
OUT = Path(sys.argv[2])
BODIES = Path(sys.argv[sys.argv.index("--bodies") + 1]) if "--bodies" in sys.argv else None
DRAFTS = Path(__file__).parent / "drafts"

# The files the Makefile builds (old/ and editor leftovers are not part of am).
FILES = """am ClassRoot ClassBoolean ClassClass ClassExname ClassFileio ClassInt
ClassList ClassMark ClassOMatrix ClassMatrix ClassName ClassObj ClassReal
ClassSignal ClassString ClassTable ClassUser ClassVector ClassVector2
ClassXary abheader amplots btable2 dict2 document eispack errormsg filter
fitxy global interp lex mfile mfile_list must sspline stack ts wav wavelet
init""".split()

CLASS_OF = {
    "dictexec": "any", "dictstr": "string", "dictint": "int", "dictreal": "real",
    "dictlist": "list", "dictoary": "list", "dictvector": "vector", "dictmatrix": "matrix",
    "dictomatrix": "omatrix", "dictsignal": "signal", "dictbool": "boolean",
    "dictboolean": "boolean", "dictname": "name", "dictfileio": "file",
    "dictfile": "file", "dicttable": "table", "dictxary": "xary", "dictobj": "object",
    "dictclass": "class", "dictmark": "mark", "dictuser": "user", "dictexname": "exname",
}

INSTALL = re.compile(r'dcinstall\(\s*"((?:[^"\\]|\\.)*)"\s*,\s*(\w+)\s*,\s*(\w+)\s*,\s*(\w+)\s*\)')
FUNCDEF = re.compile(
    r'^(?:/\*[^\n]*?\*/[ \t]*)?(?:static[ \t]+)?(?:unsigned[ \t]+)?[A-Za-z_]\w*[ \t\*]+(\w+)[ \t]*\([^;{]*\)[^;{]*$',
    re.M)
COMMENT = re.compile(r"/\*(.*?)\*/", re.S)
WAITING = re.compile(r"waiting for (further )?documentation", re.I)
GROUP = re.compile(r"^((?:[A-Fa-f][1-6])+)")
VAR = re.compile(r"^\(\s*([^:)]*?)\s*:\s*([^)]*?)\s*\)\s*(.*)$", re.S)


def functions(text):
    """name -> (start_line, body_text) for every top-level definition."""
    found = {}
    starts = []
    for m in FUNCDEF.finditer(text):
        name = m.group(1)
        if name in ("if", "while", "for", "switch", "return", "sizeof"):
            continue
        starts.append((m.start(), name))
    for k, (pos, name) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(text)
        body = text[pos:end]
        # The doc comment may precede the opening brace; both are inside `body`.
        found.setdefault(name, (text.count("\n", 0, pos) + 1, body))
    return found


def parse_help(body):
    doc, plain_in, plain_out, plain_eq = [], [], [], []
    pictures = {}
    waiting = False
    for c in COMMENT.finditer(body):
        text = c.group(1)
        if "h#" not in text:
            continue
        for piece in re.split(r"(?:^|\n)[ \t]*h#|^h#", "\n" + text)[1:] if text.lstrip().startswith("h#") else []:
            piece = piece.rstrip()
            if not piece:
                doc.append("")
                continue
            kind = piece[0]
            rest = piece[1:]
            if kind == "f" and not rest.strip():
                continue
            if kind in "io=":
                g = GROUP.match(rest)
                groups = g.group(1) if g else ""
                v = VAR.match(rest[len(groups):])
                if v:
                    item = {"type": v.group(1), "name": v.group(2), "text": " ".join(v.group(3).split())}
                    if groups:
                        for letter, digit in zip(groups[0::2], groups[1::2]):
                            pic = pictures.setdefault(letter, {"in": {}, "out": {}, "eq": {}})
                            pic[{"i": "in", "o": "out", "=": "eq"}[kind]][int(digit)] = item
                    target = {"i": plain_in, "o": plain_out, "=": plain_eq}[kind]
                    if item not in target:
                        target.append(dict(item, grouped=bool(groups)))
                    continue
            line = piece[1:] if piece[0] == " " else piece
            if WAITING.search(line):
                waiting = True
                continue
            doc.append(line.rstrip())
    while doc and not doc[-1].strip():
        doc.pop()
    while doc and not doc[0].strip():
        doc.pop(0)
    return doc, plain_in, plain_out, plain_eq, pictures, waiting


def stack_pictures(name, ins, outs, eqs, pictures):
    """Readable stack effect lines, e.g. 'x y  +  z'."""
    lines = []
    if pictures:
        for letter in sorted(pictures, key=lambda c: (c.isupper(), c)):
            p = pictures[letter]
            left = " ".join(p["in"][k]["name"] for k in sorted(p["in"]))
            right = " ".join(p["out"][k]["name"] for k in sorted(p["out"]))
            eq = " ".join(p["eq"][k]["name"] for k in sorted(p["eq"]))
            arrow = "--> " if letter.isupper() else ""
            lines.append({"in": left, "word": arrow + name, "out": right, "eq": eq, "write": letter.isupper()})
    elif ins or outs or eqs:
        # Inputs are annotated in the order they are popped: the first is on top.
        left = " ".join(i["name"] for i in reversed(ins))
        right = " ".join(o["name"] for o in outs)
        # "=" results are only remembered, not pushed: the word "=" (or the
        # combined form "name=") puts them on the stack.
        eq = " ".join(e["name"] for e in eqs)
        lines.append({"in": left, "word": name, "out": right, "eq": eq, "write": False})
    return lines


def main():
    funcs, installs = {}, []
    for f in FILES:
        path = SRC / f"{f}.c"
        text = path.read_text(encoding="latin-1")
        for name, (line, body) in functions(text).items():
            funcs.setdefault(name, (f"{f}.c", line, body))
        for m in INSTALL.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            # Skip installs that are commented out.
            line_text = text[text.rfind("\n", 0, m.start()) + 1:m.start()]
            if "/*" in line_text or line_text.lstrip().startswith("//"):
                continue
            installs.append((m.group(1), m.group(2), m.group(3), m.group(4), f"{f}.c", line))

    drafts = {}
    if DRAFTS.is_dir():
        for p in sorted(DRAFTS.glob("*.json")):
            for k, v in json.loads(p.read_text(encoding="utf-8")).items():
                drafts[k.replace("oary:", "list:", 1) if k.startswith("oary:") else k] = v

    records, missing_func = [], []
    for name, kind, cfunc, dic, ifile, iline in installs:
        cls = CLASS_OF.get(dic, dic.replace("dict", ""))
        rec = {"name": name.replace('\\"', '"'), "class": cls, "cfunc": cfunc, "kind": kind}
        if cfunc in funcs:
            file, line, body = funcs[cfunc]
            doc, ins, outs, eqs, pics, waiting = parse_help(body)
            rec.update(file=file, line=line, doc=doc,
                       inputs=[{k: v for k, v in i.items() if k != "grouped"} for i in ins],
                       outputs=[{k: v for k, v in o.items() if k != "grouped"} for o in outs],
                       equals=[{k: v for k, v in e.items() if k != "grouped"} for e in eqs],
                       stack=stack_pictures(rec["name"], ins, outs, eqs, pics))
            rec["documented"] = bool(doc)
            rec["_body"] = body
        else:
            rec.update(file=ifile, line=iline, doc=[], inputs=[], outputs=[], equals=[], stack=[], documented=False)
            missing_func.append(cfunc)
        key = f'{cls}:{rec["name"]}'
        rec["key"] = key
        if not rec["documented"] and key in drafts:
            d = drafts[key]
            rec["draft"] = True
            rec["doc"] = d.get("doc", [])
            eqs = d.get("eq") or []
            # Some drafts flag a remembered ("=") result in the outputs text.
            flagged = [o for o in d.get("outputs", []) if re.search(r"not (left on the stack|pushed)", o.get("text", ""), re.I)]
            if flagged and not eqs:
                eqs = [dict(o, text=re.sub(r"\s*Not (left on the stack|pushed)[;,.]?.*$", "", o.get("text", ""), flags=re.I).strip()) for o in flagged]
                d["outputs"] = [o for o in d["outputs"] if o not in flagged]
            for e in eqs:
                t = re.sub(r"\s*\(?Not (left on the stack|pushed)[;,.]?.*$", "", e.get("text", ""), flags=re.I)
                e["text"] = re.sub(r"[;,]?\s*(recorded as the last result )?(but)?$", "", t).strip()
            rec["equals"] = eqs
            rec["confidence"] = d.get("confidence", "")
            if d.get("stacks"):
                rec["stack"] = [dict(x, eq=x.get("eq", "")) for x in d["stacks"]]
            elif d.get("stack"):
                rec["stack"] = [{"in": d["stack"].get("in", ""), "word": rec["name"], "out": d["stack"].get("out", ""),
                                 "eq": " ".join(e["name"] for e in eqs), "write": False}]
            if d.get("inputs") and not rec["inputs"]:
                rec["inputs"] = d["inputs"]
            if d.get("outputs") and not rec["outputs"]:
                rec["outputs"] = d["outputs"]
        records.append(rec)

    # Several names can share one function (aliases); keep them all.
    records.sort(key=lambda r: (r["class"], r["name"].lower()))

    if BODIES:
        BODIES.mkdir(parents=True, exist_ok=True)
        todo = {}
        for r in records:
            if not r["documented"] and "_body" in r:
                todo.setdefault(r["file"], []).append(
                    {"key": r["key"], "name": r["name"], "class": r["class"], "cfunc": r["cfunc"],
                     "line": r["line"], "source": r["_body"]})
        for file, items in todo.items():
            (BODIES / (file.replace(".c", "") + ".json")).write_text(json.dumps(items, indent=1), encoding="utf-8")
        print("bodies:", {f: len(v) for f, v in todo.items()})

    for r in records:
        r.pop("_body", None)
    OUT.write_text(json.dumps(records, separators=(",", ":"), ensure_ascii=False), encoding="utf-8")

    n = len(records)
    doc = sum(1 for r in records if r["documented"])
    dr = sum(1 for r in records if r.get("draft"))
    print(f"commands: {n}  documented in source: {doc}  drafted: {dr}  still blank: {n - doc - dr}")
    if missing_func:
        print("no function found for:", sorted(set(missing_func))[:40])
    by = {}
    for r in records:
        by[r["class"]] = by.get(r["class"], 0) + 1
    print("classes:", by)


if __name__ == "__main__":
    main()
