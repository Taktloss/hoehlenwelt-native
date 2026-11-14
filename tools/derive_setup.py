#!/usr/bin/env python3
"""Derives a C++ port of a straight-line script with flag conditions (room
setup, hotspot definitions) from the disassembly.

Unlike tools/derive_room.py, which explores every path to its end (fine for
verb/action handlers, where each case is short), this tool follows the
structure: for a conditional jump it computes where both sides meet again
(the immediate postdominator), emits "if (...) { ... } else { ... }" for the
two sides and continues once after the merge. That keeps long sequences of
"if flag then ..." linear. Only forward jumps are supported; loops and
anything outside the instruction subset abort with the address.

    tools/derive_setup.py 22:0C11 DefineGlobalHotspots > /tmp/x.cpp

With --tables, runs of at least 8 calls of one function with constant
arguments become a table and a loop (sprite set loaders).
"""
import re
import sys

import derive_room as dr
SREL = {'jl': '<', 'jle': '<=', 'jg': '>', 'jge': '>='}
from derive_room import REL, NEG, Unsupported, addr_of, cond_str, num, split


class Setup:
    def __init__(self, seg, off):
        self.seg = seg
        self.locals = set()  # local bytes [bp - N] used as flags
        self.sc = dr.Script(seg, off)  # instructions, string table, bool_arg
        self.collapse_loops()
        self.ins = self.sc.ins
        self.n = len(self.ins)
        self.succ = [self.successors(i) for i in range(self.n)]
        self.ipdom = self.postdominators()

    # Pascal "for i := A to B do dst[i] := src[i]" over 4-byte entries (far
    # pointers) with the counter in the local byte [bp - 1]
    LOOP = [('mov', r'byte ptr \[bp - 1\], (0x[0-9a-f]+|\d+)$'), ('jmp', None), ('inc', r'byte ptr \[bp - 1\]$'),
            ('mov', r'al, byte ptr \[bp - 1\]$'), ('xor', r'ah, ah$'), ('mov', r'di, ax$'), ('shl', r'di, 2$'),
            ('mov', r'cx, word ptr \[di \+ (0x[0-9a-f]+)\]$'), ('mov', r'bx, word ptr \[di \+ (0x[0-9a-f]+)\]$'),
            ('mov', r'al, byte ptr \[bp - 1\]$'), ('xor', r'ah, ah$'), ('mov', r'di, ax$'), ('shl', r'di, 2$'),
            ('mov', r'word ptr \[di \+ (0x[0-9a-f]+)\], cx$'), ('mov', r'word ptr \[di \+ (0x[0-9a-f]+)\], bx$'),
            ('cmp', r'byte ptr \[bp - 1\], (0x[0-9a-f]+|\d+)$'), ('jne', None)]

    def collapse_loops(self):
        ins, out, i = self.sc.ins, [], 0
        while i < len(ins):
            g = []
            if i + len(self.LOOP) <= len(ins):
                for (op, rx), (a, iop, arg, cm) in zip(self.LOOP, ins[i:i + len(self.LOOP)]):
                    if op != iop:
                        g = None
                        break
                    if rx:
                        m = re.match(rx, arg)
                        if not m:
                            g = None
                            break
                        g += [num(x) for x in m.groups()]
            else:
                g = None
            if g is not None:
                first, src, src2, dst, dst2, last = g
                assert src2 == src + 2 and dst2 == dst + 2
                out.append((ins[i][0], 'forcopy', (first, last, src, dst), ''))
                i += len(self.LOOP)
            else:
                out.append(ins[i])
                i += 1
        self.sc.ins = out
        self.sc.idx = {a: k for k, (a, _, _, _) in enumerate(out)}

    def successors(self, i):
        a, op, arg, cm = self.ins[i]
        if op in REL or op in SREL or op == 'jmp':
            t = self.sc.tgt(arg)
            if t <= i:
                raise Unsupported('%d:%04X backward jump (loop)' % (self.seg, a))
            return [t] if op == 'jmp' else [t, i + 1]
        if op in ('retf', 'ret'):
            return [self.n]  # function exit
        return [i + 1]

    def postdominators(self):
        # all jumps go forward, so the instructions form a DAG in index order
        # and every immediate postdominator lies behind its node
        ipdom = [None] * (self.n + 1)
        ipdom[self.n] = self.n
        for i in range(self.n - 1, -1, -1):
            s = self.succ[i]
            a = s[0]
            for b in s[1:]:
                while a != b:
                    if a < b:
                        a = ipdom[a]
                    else:
                        b = ipdom[b]
            ipdom[i] = a
        return ipdom

    def emit(self, i, stop, st, ind):
        """Lines for the region from instruction i up to (not including) stop."""
        out = []
        em = dr.Emit(self.sc, '')
        while i != stop and i != self.n:
            a, op, arg, cm = self.ins[i]
            where = '%d:%04X %s %s' % (self.seg, a, op, arg)
            Setup.where = where
            if (op == 'push' and arg == 'bp') or arg == 'bp, sp' or op in ('enter', 'leave'):
                pass
            elif op in ('retf', 'ret'):
                break
            elif op == 'forcopy':
                first, last, src, dst = arg
                out.append(ind + 'for (int i = 0x%X; i <= 0x%X; i++) // far pointers' % (first, last))
                out.append(ind + '\tc.s32(0x%04X + 4 * i, c.g32(0x%04X + 4 * i));' % (dst, src))
                st = {'pushes': [], 'ranges': {}}
            elif op == 'mov' and re.match(r'ax, word ptr \[[^\]]+\]$', arg):
                st['axm'] = addr_of(arg[13:])
                st.pop('ax', None)
                st.pop('al', None)
            elif op == 'mov' and re.match(r'word ptr \[[^\]]+\], ax$', arg) and 'axm' in st:
                w = addr_of(arg[9:-4])
                out.append(ind + 'c.s16(0x%04X, c.g16(0x%04X));' % (w, st['axm']))
                st['ranges'] = {}
            elif op == 'mov' and re.match(r'byte ptr \[[^\]]+\], al$', arg) and st.get('al', ('',))[0] == 'g8':
                w = addr_of(arg[9:-4])
                v = st['al'][1]
                out.append(ind + 'c.s8(0x%04X, %s);' % (w, v if isinstance(v, str) else 'c.g8(0x%04X)' % v))
                st['ranges'] = {}
            elif op == 'cmp' and re.match(r'byte ptr \[bp \+ (0x[0-9a-f]+|\d+)\], ', arg):
                m = re.match(r'byte ptr \[bp \+ (\S+)\], (\S+)$', arg)  # a byte argument
                st['flags'] = ('c.argB(%d)' % num(m.group(1)), num(m.group(2)))
            elif op == 'cmp' and re.match(r'byte ptr \[bp - (0x[0-9a-f]+|\d+)\], ', arg):
                m = re.match(r'byte ptr \[bp - (\S+)\], (\S+)$', arg)  # a local byte
                st['flags'] = ('loc%d' % num(m.group(1)), num(m.group(2)))
            elif op == 'mov' and re.match(r'byte ptr \[bp - (0x[0-9a-f]+|\d+)\], (0x[0-9a-f]+|\d+)$', arg):
                m = re.match(r'byte ptr \[bp - (\S+)\], (\S+)$', arg)
                v = 'loc%d' % num(m.group(1))
                self.locals.add(v)
                out.append(ind + '%s = %d;' % (v, num(m.group(2)) & 0xFF))
                st['ranges'] = {**st['ranges'], v: (num(m.group(2)) & 0xFF,) * 2}
            elif op == 'cmp' and re.match(r'al, byte ptr \[[^\]]+\]$', arg) and st.get('al', ('',))[0] == 'g8':
                # two globals compared: their difference against 0
                v = st['al'][1]
                fl = '(%s - c.g8(0x%04X))' % (v if isinstance(v, str) else 'c.g8(0x%04X)' % v, addr_of(arg[13:]))
                st['flags'] = (fl, 0)
                st['ranges'] = {**st['ranges'], fl: (-255, 255)}
            elif op == 'cmp' and re.match(r'ax, (0x[0-9a-f]+|\d+)$', arg) and 'axm' in st:
                fl = 'c.g16(0x%04X)' % st['axm']
                st['flags'] = (fl, num(arg[4:]))
                st['ranges'] = {**st['ranges'], fl: st['ranges'].get(fl, (0, 0xFFFF))}
            elif op == 'cmp' and re.match(r'word ptr \[(0x[0-9a-f]+|g_\w+)\], (0x[0-9a-f]+|\d+)$', arg):
                m = re.match(r'word ptr (\[[^\]]+\]), (\S+)$', arg)
                fl = 'c.g16(0x%04X)' % addr_of(m.group(1))
                st['flags'] = (fl, num(m.group(2)))
                st['ranges'] = {**st['ranges'], fl: st['ranges'].get(fl, (0, 0xFFFF))}
            elif op == 'cmp' and arg.startswith('byte ptr ['):
                m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                st['flags'] = (addr_of(m.group(1)), num(m.group(2)))
            elif op == 'mov' and re.match(r'al, byte ptr \[bp \+ (0x[0-9a-f]+|\d+)\]$', arg):
                st['al'] = ('g8', 'c.argB(%d)' % num(re.search(r'\+ (\S+)\]', arg).group(1)))  # a byte argument
                st.pop('axm', None)
                st.pop('ax', None)
            elif op == 'mov' and arg.startswith('al, byte ptr ['):
                st['al'] = ('g8', addr_of(arg[13:]))
                st.pop('axm', None)
                st.pop('ax', None)
            elif op == 'mov' and re.match(r'al, (0x[0-9a-f]+|\d+)$', arg):
                st['al'] = ('imm', num(arg.split(',')[1]))
                st.pop('axm', None)
                st.pop('ax', None)
            elif op == 'inc' and arg == 'ax' and st.get('al', ('',))[0] == 'imm':
                st['al'] = ('imm', st['al'][1] + 1)
                st.pop('axm', None)
                st.pop('ax', None)
            elif op == 'cmp' and arg.startswith('al,') and st.get('al', ('',))[0] == 'g8':
                st['flags'] = (st['al'][1], num(arg.split(',')[1]))
            elif op == 'xor' and arg == 'ah, ah' and st.get('al'):
                pass
            elif op == 'mov' and arg == 'di, ax' and st.get('al', ('',))[0] == 'g8':
                st['di'] = ('idx', st.pop('al')[1])
            elif op == 'cmp' and re.match(r'byte ptr \[di \+ 0x[0-9a-f]+\], ', arg) and st.get('di', ('',))[0] == 'idx':
                m = re.match(r'byte ptr \[di \+ (0x[0-9a-f]+)\], (\S+)$', arg)
                st['flags'] = ('c.g8((uint16_t)(0x%04X + c.g8(0x%04X)))' % (num(m.group(1)), st['di'][1]), num(m.group(2)))
            elif op in REL or op in SREL:
                if not st.get('flags'):
                    raise Unsupported(where)
                fl, val = st['flags']
                if op in SREL:  # signed: only for word globals
                    if not (isinstance(fl, str) and fl.startswith('c.g16(')):
                        raise Unsupported(where)
                    fl, val = '(int16_t)' + fl, val - 0x10000 if val >= 0x8000 else val
                    st['ranges'] = {**st['ranges'], fl: st['ranges'].get(fl, (-0x8000, 0x7FFF))}
                rel = REL.get(op) or SREL[op]
                t = self.sc.tgt(arg)
                if st['pushes']:  # a branch while arguments are pushed: a boolean argument
                    al = st['al'][1] if st.get('al', ('',))[0] == 'imm' else None
                    b = self.sc.bool_arg(i, (fl, val), al)
                    if not b:
                        raise Unsupported(where)
                    st['pushes'].append(('expr', b[0]))
                    st.pop('al', None)
                    i = b[1] + 1
                    continue
                yes, no = split(st['ranges'].get(fl, (0, 255)), rel, val)
                if yes is None or no is None:  # decided by what is known on this path
                    i = t if yes is not None else i + 1
                    continue
                m = self.ipdom[i]
                sy = dict(st, ranges={**st['ranges'], fl: yes}, pushes=[])
                sn = dict(st, ranges={**st['ranges'], fl: no}, pushes=[])
                ly = self.emit(t, m, sy, ind + '\t')
                ln = self.emit(i + 1, m, sn, ind + '\t')
                if ly or ln:
                    if not ly or (ln and val == 0 and rel in ('==', '<=')):
                        rel, ly, ln = NEG[rel], ln, ly
                    out.append(ind + 'if (%s) {' % cond_str(fl, rel, val))
                    out += ly
                    if ln:
                        out.append(ind + '} else {')
                        out += ln
                    out.append(ind + '}')
                # after the merge only what holds on both sides is known: nothing
                st = {'pushes': [], 'ranges': {}}
                i = m
                continue
            elif op == 'jmp':
                i = self.sc.tgt(arg)
                continue
            elif op == 'mov' and re.match(r'di, (0x[0-9a-f]+|\d+)$', arg):
                st['di'] = ('str', num(arg.split(',')[1]), cm)
            elif op == 'push' and arg == 'cs':
                pass
            elif op == 'push' and arg == 'ds':
                st['pushes'].append(('ds',))
            elif op == 'push' and arg == 'di':
                if st['pushes'] and st['pushes'][-1] == ('ds',) and st['di'][0] == 'recptr':
                    st['pushes'][-1] = ('expr_p', st['di'][1])  # computed pointer into the data segment
                elif st['pushes'] and st['pushes'][-1] == ('ds',):
                    st['pushes'][-1] = ('dptr', st['di'][1])  # pointer into the data segment
                else:
                    st['pushes'].append(st['di'])
            elif op == 'push' and re.match(r'-?(0x[0-9a-f]+|\d+)$', arg):
                st['pushes'].append(('imm', num(arg)))
            elif op == 'push' and arg.startswith('word ptr ['):
                st['pushes'].append(('g16', addr_of(arg[9:])))
            elif op == 'push' and arg == 'ax' and st.get('al'):
                st['pushes'].append(st.pop('al'))
            elif op == 'mov' and re.match(r'byte ptr \[di \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)$', arg) \
                    and st.get('di', ('',))[0] == 'rec':
                m = re.match(r'byte ptr \[di \+ (\S+)\], (\S+)$', arg)  # a byte of an object record
                out.append(ind + 'c.s8((uint16_t)(%s + 0x%04X), %d);' % (st['di'][1], num(m.group(1)), num(m.group(2)) & 0xFF))
                st['ranges'] = {}  # may hit any global
            elif op == 'mov' and re.match(r'byte ptr \[[^\]]+\], (0x[0-9a-f]+|\d+)$', arg):
                m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                w, v = addr_of(m.group(1)), num(m.group(2))
                out += em.effect(('w8', w, v), ind)
                st['ranges'] = {**{k: r for k, r in st['ranges'].items() if not isinstance(k, str)}, w: (v & 0xFF, v & 0xFF)}
            elif op == 'xor' and arg == 'ax, ax':
                st['ax'] = 0
                st.pop('axm', None)
                st.pop('al', None)
            elif op == 'mov' and (re.match(r'word ptr \[[^\]]+\], (0x[0-9a-f]+|\d+)$', arg)
                                  or (arg.endswith('], ax') and arg.startswith('word ptr [') and 'ax' in st)):
                m = re.match(r'word ptr (\[[^\]]+\]), (\S+)$', arg)
                w = addr_of(m.group(1))
                out += em.effect(('w16', w, st['ax'] if m.group(2) == 'ax' else num(m.group(2))), ind)
                st['ranges'] = {k: r for k, r in st['ranges'].items() if k not in (w, w + 1) and not isinstance(k, str)}
            elif op == 'imul' and arg == 'di, ax, 0x377' and st.get('al', ('',))[0] == 'g8':
                v = st.pop('al')[1]
                st['di'] = ('rec', '(uint16_t)(%s * 0x377)' % (v if isinstance(v, str) else 'c.g8(0x%04X)' % v))
            elif op == 'add' and re.match(r'di, (0x[0-9a-f]+)$', arg) and st.get('di', ('',))[0] == 'rec':
                st['di'] = ('recptr', '(uint16_t)(%s + 0x%04X)' % (st['di'][1], num(arg[4:])))
            elif op in ('inc', 'dec') and re.match(r'word ptr \[[^\]]+\]$', arg):
                w = addr_of(arg[9:])
                out.append(ind + 'c.s16(0x%04X, (uint16_t)(c.g16(0x%04X) %s 1));' % (w, w, '+' if op == 'inc' else '-'))
                st['ranges'] = {}
            elif op in ('add', 'sub') and re.match(r'word ptr \[[^\]]+\], (0x[0-9a-f]+|\d+)$', arg):
                m = re.match(r'word ptr (\[[^\]]+\]), (\S+)$', arg)
                w = addr_of(m.group(1))
                out.append(ind + 'c.s16(0x%04X, (uint16_t)(c.g16(0x%04X) %s %d));' % (w, w, '+' if op == 'add' else '-', num(m.group(2))))
                st['ranges'] = {}
            elif op in ('add', 'sub') and re.match(r'byte ptr \[[^\]]+\], (0x[0-9a-f]+|\d+)$', arg):
                m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                w = addr_of(m.group(1))
                out.append(ind + 'c.s8(0x%04X, (uint8_t)(c.g8(0x%04X) %s %d));' % (w, w, '+' if op == 'add' else '-', num(m.group(2))))
                st['ranges'] = {k: r for k, r in st['ranges'].items() if k != w and not isinstance(k, str)}
            elif op in ('inc', 'dec') and arg.startswith('byte ptr ['):
                w = addr_of(arg[9:])
                out += em.effect((op + '8', w), ind)
                st['ranges'] = {k: r for k, r in st['ranges'].items() if k != w and not isinstance(k, str)}
            elif op == 'callf':
                if ('ds',) in st['pushes']:
                    raise Unsupported(where + ' (push ds without a pointer)')
                out += em.effect(('call', arg, tuple(st['pushes'])), ind)
                st = {'pushes': [], 'ranges': {}}  # a called function may change any flag
                st['al'] = ('ret', len(out) - 1)  # AL = the function result
                st.pop('axm', None)
            elif op == 'mov' and re.match(r'byte ptr \[[^\]]+\], al$', arg) and st.get('al', ('',))[0] == 'ret' \
                    and st['al'][1] == len(out) - 1:
                # the result of the call just before stored: fold the call in
                call, _, comment = out[-1].partition('; //')
                w = addr_of(arg[9:-4])
                out[-1] = '%sc.s8(0x%04X, (uint8_t)%s); //%s' % (ind, w, call.strip(), comment)
                st.pop('al')
            else:
                raise Unsupported(where)
            i += 1
        if st['pushes']:
            raise Unsupported('%d: arguments left at the end of a region' % self.seg)
        return out


CALL = re.compile(r'^(\t+)c\.callFar\((\d+), (0x[0-9A-F]+), Args\(\)((?:\.(?:w\(0x[0-9A-F]+\)|p\(c\.ds\(0x[0-9A-F]+\)\)))*)\);( // \w+)$')
ARG = re.compile(r'\.(w|p)\((?:c\.ds\()?(0x[0-9A-F]+)\)?\)')


def tables(name, body, min_run=8):
    """Turns runs of at least min_run calls of one function with constant
    arguments of the same kinds into a table and a loop over it."""
    out, defs, i = [], [], 0
    while i < len(body):
        m = CALL.match(body[i])
        j = i
        if m:
            key = (m.group(1), m.group(2), m.group(3), ''.join(k for k, _ in ARG.findall(m.group(4))))
            while j < len(body):
                n = CALL.match(body[j])
                if not n or (n.group(1), n.group(2), n.group(3), ''.join(k for k, _ in ARG.findall(n.group(4)))) != key:
                    break
                j += 1
        if j - i < min_run:
            out.append(body[i])
            i += 1
            continue
        ind, seg, off, kinds = key
        tab = 'k%sCalls%d' % (name, len(defs) + 1)
        rows = [[int(v, 16) for _, v in ARG.findall(CALL.match(l).group(4))] for l in body[i:j]]
        per = max(1, 72 // (8 * len(kinds)))
        d = ['// arguments of %d calls in %s (%s)' % (len(rows), name, CALL.match(body[i]).group(5)[4:]),
             'const uint16_t %s[][%d] = {' % (tab, len(kinds))]
        for r in range(0, len(rows), per):
            d.append('\t' + ' '.join('{%s},' % ', '.join('0x%X' % v for v in row) for row in rows[r:r + per]))
        d.append('};')
        defs.append('\n'.join(d))
        args = ''.join('.p(c.ds(e[%d]))' % k if t == 'p' else '.w(e[%d])' % k for k, t in enumerate(kinds))
        out.append('%sfor (const auto &e : %s)' % (ind, tab))
        out.append('%s\tc.callFar(%s, %s, Args()%s);%s' % (ind, seg, off, args, CALL.match(body[i]).group(5)))
        i = j
    return defs, out


def main():
    use_tables = '--tables' in sys.argv
    if use_tables:
        sys.argv.remove('--tables')
    seg, off = sys.argv[1].split(':')
    name = sys.argv[2]
    seg, off = int(seg), int(off, 16)
    s = Setup(seg, off)
    body = s.emit(0, s.n, {'pushes': [], 'ranges': {}}, '\t')
    defs = []
    if use_tables:
        defs, body = tables(name, body)
    out = [d + '\n' for d in defs] + ['// procedure %s   (%d:%04X), derived by tools/derive_setup.py' % (name, seg, off),
           'void %s(Ctx &c) {' % name,
           '\tconstexpr int SEG = %d;' % seg,
           '\tauto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x%04X, l); };' % (s.sc.empty or 0)]
    out += ['\tuint8_t %s = 0; // [bp - %s]' % (v, v[3:]) for v in sorted(s.locals)]
    out += body
    out.append('}')
    if not any(l.lstrip().startswith('say(') for l in out):
        out = [l for l in out if not l.startswith('\tauto say = ')]
    if not any('SEG' in l for l in out if not l.startswith('\tconstexpr int SEG')):
        out = [l for l in out if not l.startswith('\tconstexpr int SEG')]
    print(dr.catalogue_names('\n'.join(out)))


if __name__ == '__main__':
    try:
        main()
    except Unsupported as e:
        sys.exit('Unsupported: %s' % e)
    except (ValueError, KeyError) as e:
        sys.exit('Unsupported: %s (%s: %s)' % (getattr(Setup, 'where', '?'), type(e).__name__, e))
