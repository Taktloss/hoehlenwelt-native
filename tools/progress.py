#!/usr/bin/env python3
"""Progress of the native port.

Compares the function catalogue (docs/functions.tsv) with the functions
registered in src/native/*.cpp and prints the share that is native, per
segment and in total (by count and by instruction count).

    tools/progress.py            summary per segment
    tools/progress.py --todo 5   list the original functions of segment 5
"""
import os
import re
import sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

funcs = {}
order = []
with open(os.path.join(root, "docs", "functions.tsv"), encoding="utf-8") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        addr, name, size, callers = line.rstrip("\n").split("\t")
        seg, off = addr.split(":")
        key = (int(seg), int(off, 16))
        funcs[key] = (name, int(size), int(callers))
        order.append(key)

native = {}
pat = re.compile(r'\{\s*"(\w+)"\s*,\s*(\d+)\s*,\s*0x([0-9A-Fa-f]+)')
srcdir = os.path.join(root, "src", "native")
for fn in sorted(os.listdir(srcdir)):
    if fn.endswith(".cpp"):
        with open(os.path.join(srcdir, fn), encoding="utf-8") as f:
            for m in pat.finditer(f.read()):
                native[(int(m.group(2)), int(m.group(3), 16))] = (m.group(1), fn)

# catalogue entries that are only pieces of another function (reached by
# fall-through and jumps from its body, never called): native when their
# parent is
FRAGMENTS = {
    (22, 0x1DDC): (22, 0x1D97),  # PathSearch loop body (ljmp between the pieces)
    (22, 0x1EE5): (22, 0x1D97),  # PathSearch loop end
}
for k, parent in FRAGMENTS.items():
    if parent in native and k not in native:
        native[k] = (native[parent][0] + " (fragment)", native[parent][1])

unknown = [k for k in native if k not in funcs]
for k in unknown:
    print("warning: %s at %d:%04X is not in the catalogue" % (native[k][0], k[0], k[1]))

if len(sys.argv) > 2 and sys.argv[1] == "--todo":
    seg = int(sys.argv[2])
    for k in order:
        if k[0] == seg and k not in native:
            name, size, callers = funcs[k]
            print("%2d:%04X  %-28s %5d insns  %3d callers" % (k[0], k[1], name, size, callers))
    sys.exit(0)

segs = sorted({k[0] for k in order})
tot_n = tot_c = tot_s = tot_cs = 0
print("seg  native/functions   native/instructions")
for s in segs:
    keys = [k for k in order if k[0] == s]
    n = len(keys)
    c = sum(1 for k in keys if k in native)
    size = sum(funcs[k][1] for k in keys)
    csize = sum(funcs[k][1] for k in keys if k in native)
    tot_n += n
    tot_c += c
    tot_s += size
    tot_cs += csize
    print("%3d  %4d/%-4d %5.1f%%   %6d/%-6d %5.1f%%" % (s, c, n, 100.0 * c / n, csize, size, 100.0 * csize / max(size, 1)))
print("all  %4d/%-4d %5.1f%%   %6d/%-6d %5.1f%%" % (tot_c, tot_n, 100.0 * tot_c / tot_n, tot_cs, tot_s, 100.0 * tot_cs / tot_s))
