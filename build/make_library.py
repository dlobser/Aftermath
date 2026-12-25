#!/usr/bin/env python3
"""Index the Aftermath class library for the manual's Library section.

For every .am file in the classes folder this records the classes it defines
(with the constructor's stack picture when the file gives one), the words it
defines, the files it loads and its opening comment, and copies the file so
the page can show the source.

Usage: python make_library.py <am501/am/classes> <docs-dir>
"""
import json
import re
import shutil
import sys
from pathlib import Path

SRC, OUT = Path(sys.argv[1]), Path(sys.argv[2])
LIB = OUT / "library"
LIB.mkdir(parents=True, exist_ok=True)

CLASSDEF = re.compile(r"\}\s*(\w+)\s+class\s+:(\w+)")
PICTURE = re.compile(r'^\s*"(\w+)\s+\(([^)]*)\)"\s*-->\s*classes', re.M)
HEADER = re.compile(r"^\\\s*--\s+(\w+)\s+\(([^)]*)\)\s*:create", re.M)
DEFINE = re.compile(r"(?<![:\w]):(\w[\w?.]*)")
LOAD = re.compile(r'"([\w.]+)"\s+load\b')


def opening_comment(lines):
    out = []
    for line in lines:
        s = line.strip()
        if not s:
            if out:
                break
            continue
        if s[0] not in "\\#":
            if LOAD.search(s) and not out:
                continue
            break
        text = s.lstrip("\\#").strip()
        text = re.sub(r"^[-=*]+\s?", "", text)
        if set(text) <= set("-=* "):
            continue
        out.append(text.rstrip("-=* ").rstrip())
    return out[:14]


def strip_comments(text):
    keep = []
    for line in text.splitlines():
        cut, quote = len(line), None
        for i, ch in enumerate(line):
            if quote:
                if ch == quote:
                    quote = None
            elif ch in "\"'":
                quote = ch
            elif ch in "\\#":
                cut = i
                break
        keep.append(line[:cut])
    return "\n".join(keep)


items = []
for path in sorted(SRC.glob("*.am"), key=lambda p: p.name.lower()):
    if path.name.startswith("#"):
        continue
    raw = path.read_text(encoding="latin-1")
    code = strip_comments(raw)
    pictures = {m.group(1): " ".join(m.group(2).split()) for m in PICTURE.finditer(raw)}
    for m in HEADER.finditer(raw):
        pictures.setdefault(m.group(1), " ".join(m.group(2).split()))
    classes = [{"name": m.group(2), "parent": m.group(1), "create": pictures.get(m.group(2), "")}
               for m in CLASSDEF.finditer(code)]
    words = []
    for m in DEFINE.finditer(code):
        w = m.group(1)
        if w not in words and not w.startswith("."):
            words.append(w)
    shutil.copyfile(path, LIB / path.name)
    items.append({
        "file": path.name,
        "lines": raw.count("\n") + 1,
        "about": opening_comment(raw.splitlines()),
        "classes": classes,
        "loads": sorted(set(LOAD.findall(code))),
        "words": words[:400],
    })

(OUT / "library.json").write_text(json.dumps(items, separators=(",", ":")), encoding="utf-8")
print(f"library: {len(items)} files, {sum(len(i['classes']) for i in items)} classes, "
      f"{sum(i['lines'] for i in items)} lines")
