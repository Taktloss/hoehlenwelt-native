#!/usr/bin/env python3
"""Removes generated functions from src/native/decomp.cpp (after a hand
rewrite registers them elsewhere): the body with its "// procedure" comment
and the catalogue line.   tools/rmfn.py NAME..."""
import sys

p = 'src/native/decomp.cpp'
s = open(p).read().split('\n')
for name in sys.argv[1:]:
    i = next(k for k, l in enumerate(s) if l.startswith('void %s(Ctx' % name))
    st = i - 1 if s[i - 1].startswith('// procedure ' + name + ' ') else i
    e = next(k for k in range(i, len(s)) if s[k] == '}')
    if e + 1 < len(s) and s[e + 1] == '':
        e += 1
    del s[st:e + 1]
    s = [l for l in s if not l.startswith('\t{"%s",' % name)]
open(p, 'w').write('\n'.join(s))
