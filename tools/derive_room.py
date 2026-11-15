#!/usr/bin/env python3
"""Derives a C++ port of a room script (verb/action handler) from the
disassembly.

Room scripts are long compare chains: verb (g_verb) and action (g_action)
select a case, story flags (byte compares) select a branch, and the branch
says something, sets flags and calls engine functions with constant
arguments. This tool runs the original's control flow symbolically: for every
compared verb and action value (plus "any other value") it explores both sides
of every flag compare and records the effects in order. The result is printed
as C++ (switch on verb, switch on action, if on flags).

Anything outside that instruction subset aborts with the address, so a script
that does more is noticed instead of being translated wrongly.

    tools/derive_room.py 12:258B Room4Action > /tmp/room4.cpp
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
RE = os.path.join(HERE, '..', '..', 're')


def load_names():
    glob, funcs = {}, {}
    for line in open(os.path.join(RE, 'names.txt'), encoding='utf-8'):
        line = line.split('#')[0].split()
        if len(line) < 2:
            continue
        a, n = line[0], line[1]
        if a.startswith('DS:'):
            glob[n] = int(a[3:], 16)
        elif ':' in a:
            s, o = a.split(':')
            funcs[n] = (int(s), int(o, 16))
    for line in open(os.path.join(HERE, '..', 'docs', 'functions.tsv'), encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        if len(f) >= 2 and ':' in f[0]:
            s, o = f[0].split(':')
            funcs.setdefault(f[1], (int(s), int(o, 16)))
    return glob, funcs


GLOB, FUNCS = load_names()


def catalogue_names(text):
    """sub_S_O in generated code -> the name docs/functions.tsv gives that
    address (the single source of function names)"""
    by_addr = {}
    for line in open(os.path.join(HERE, '..', 'docs', 'functions.tsv'), encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        if len(f) >= 2 and ':' in f[0] and not f[1].startswith('sub_'):
            sg, o = f[0].split(':')
            by_addr[(int(sg), int(o, 16))] = f[1]
    text = re.sub(r'\bsub_(\d+)_([0-9A-F]+)\b',
                  lambda m: by_addr.get((int(m.group(1)), int(m.group(2), 16)), m.group(0)), text)
    # globals by the names of tools/globals.txt: the named range with the
    # highest start that contains the address (as tools/decomp.py gname)
    import gen_globals
    g = gen_globals.load()

    def gn(m):
        v = int(m.group(2), 16)
        best = None
        for off, name, size in g:
            if off <= v < off + max(size, 2) and (best is None or off > best[0]):
                best = (off, name)
        if best is None:
            return m.group(0)
        d = v - best[0]
        nm = best[1] if not d else '%s + %s' % (best[1], '%d' % d if d < 10 else '0x%X' % d)
        return m.group(1) + nm + m.group(3)
    text = re.sub(r'(\bc\.[gs](?:8|16|32)\()0x([0-9A-Fa-f]{2,4})([,)])', gn, text)
    # story flags by the names of tools/flags.txt
    import gen_flags
    fl = {off: name for off, name, _ in gen_flags.load()}
    text = call_wrappers(hotspot_comments(dialog_names(verb_names(room_names(item_names(text))))))
    return re.sub(r'\bg_flags \+ (0x[0-9A-Fa-f]+|\d+)(?=[,)])',
                  lambda m: 'g_flags + flag::' + fl[int(m.group(1), 0)] if int(m.group(1), 0) in fl
                  else m.group(0), text)



# functions with item id arguments: (seg, off) -> indices of the .w() arguments
# (in Args() order; negative from the end) that are item ids
ITEM_ARGS = {(22, 0x081C): (-1,), (22, 0x0849): (-1,), (22, 0x08C5): (-2, -1),
             (22, 0x720B): (-2, -1), (22, 0x72B4): (-2, -1), (19, 0x7503): (0,),
             (22, 0x3BFC): (0,)}


def item_names(text):
    """constant item ids -> item:: names of tools/items.txt: the item arguments
    of the inventory functions and comparisons with g_dlgChosenItem"""
    import gen_items
    it = {off: name for off, name, _ in gen_items.load() if off > 1}

    def args(m):
        idx = ITEM_ARGS.get((int(m.group(2)), int(m.group(3), 16)))
        if idx is None:
            return m.group(0)
        body = m.group(4)
        # top-level argument starts; only plain constants are rewritten
        tops, depth = [], 0
        for k, ch in enumerate(body):
            if ch == '(':
                if depth == 0 and body[k - 2:k] in ('.w', '.p'):
                    tops.append(k + 1)
                depth += 1
            elif ch == ')':
                depth -= 1
        consts = []
        for st in tops:
            mm = re.match(r'(0x[0-9A-Fa-f]+|\d+)\)', body[st:])
            consts.append((st, mm))
        out = body
        for j in sorted({(x if x >= 0 else len(consts) + x) for x in idx}, reverse=True):
            if not 0 <= j < len(consts):
                continue
            st, mm = consts[j]
            if body[st - 2] != 'w' or mm is None:
                continue
            v = int(mm.group(1), 0)
            if v in it:
                out = out[:st] + 'item::' + it[v] + out[st + len(mm.group(1)):]
        return m.group(1) + out + m.group(5)
    text = re.sub(r'(c\.call(?:Far|Regs)\((\d+), 0x([0-9A-F]+), (?:true, r, )?Args\(\))(.*?)(\); // )',
                  args, text)
    return re.sub(r'(g_dlgChosenItem\) [!=]= )(0x[0-9A-Fa-f]+|\d+)\b',
                  lambda m: m.group(1) + 'item::' + it[int(m.group(2), 0)] if int(m.group(2), 0) in it
                  else m.group(0), text)



def room_names(text):
    """constant room numbers -> room:: names of tools/rooms.txt: assignments to
    and (in)equality tests of g_room and g_prevRoom, cases of switch (room)"""
    import gen_rooms
    rm = {off: name for off, name, _ in gen_rooms.load()}

    def sub(m):
        v = int(m.group(2), 0)
        return m.group(1) + 'room::' + rm[v] if v in rm else m.group(0)
    text = re.sub(r'(\bg_(?:room|prevRoom)(?:, |\) [!=]= ))(0x[0-9A-Fa-f]+|\d+)\b(?![.\w])', sub, text)
    lines = text.split('\n')
    for i, l in enumerate(lines):
        if l.strip() != 'switch (room) {':
            continue
        ind = len(l) - len(l.lstrip('\t'))
        for j in range(i + 1, len(lines)):
            lj = lines[j]
            if len(lj) - len(lj.lstrip('\t')) == ind:
                if lj.strip() == '}':
                    break
                lines[j] = re.sub(r'(\bcase )(0x[0-9A-Fa-f]+|\d+)()(?=:)', sub, lj)
    return '\n'.join(lines)



def verb_names(text):
    """constant verb ids -> verb:: names of tools/verbs.txt: the case labels of
    switch (verb) and (in)equality tests of verb and g_verb; inventory verbs
    (verb * 100, + 10000 with a second item) as verb::onItem / verb::onItems"""
    import gen_verbs
    vb = {off: name for off, name, _ in gen_verbs.load()}

    def name(v):
        if v in vb:
            return 'verb::' + vb[v]
        if v and v % 100 == 0 and v < 10000 and v // 100 in vb:
            return 'verb::onItem(verb::%s)' % vb[v // 100]
        if v > 10000 and v % 100 == 0 and (v - 10000) // 100 in vb:
            return 'verb::onItems(verb::%s)' % vb[(v - 10000) // 100]
        return None

    def sub(m):
        n = name(int(m.group(2), 0))
        return m.group(1) + n + m.group(3) if n else m.group(0)
    lines = text.split('\n')
    for i, l in enumerate(lines):
        if l.strip() != 'switch (verb) {':
            continue
        ind = len(l) - len(l.lstrip('\t'))
        for j in range(i + 1, len(lines)):
            lj = lines[j]
            if len(lj) - len(lj.lstrip('\t')) == ind and lj.strip() == '}':
                break
            if len(lj) - len(lj.lstrip('\t')) == ind:
                lines[j] = re.sub(r'(\bcase )(0x[0-9A-Fa-f]+|\d+)(:)', sub, lj)
    text = '\n'.join(lines)
    return re.sub(r'(\b(?:verb|c\.g16\(g_verb\)|c\.g8\(g_verb\)) [!=]= )(0x[0-9A-Fa-f]+|\d+)\b(?![.\w])()', sub, text)



def dialog_names(text):
    """constant dialog ids -> dlg:: names of tools/dialogs.txt: the first
    argument of StartDialog, tests of g_dialogId and of the dialog argument
    (argB(6)) in the DialogEvents procedures"""
    import gen_dialogs
    dl = {off: name for off, name, _ in gen_dialogs.load()}

    def sub(m):
        v = int(m.group(2), 0)
        return m.group(1) + 'dlg::' + dl[v] if v in dl else m.group(0)
    text = re.sub(r'(callFar\(19, 0x76DF, Args\(\)\.w\()(0x[0-9A-Fa-f]+|\d+)(?=\))', sub, text)
    text = re.sub(r'(\bc\.g8\(g_dialogId\) [!=]= )(0x[0-9A-Fa-f]+|\d+)\b(?![.\w])', sub, text)
    out, events = [], False
    for l in text.split('\n'):
        m = re.match(r'void (\w+)\(Ctx &c\)', l)
        if m:
            events = m.group(1).startswith('DialogEvents')
        if events:
            l = re.sub(r'(\bc\.argB\(6\) [!=]= )(0x[0-9A-Fa-f]+|\d+)\b(?![.\w])', sub, l)
        out.append(l)
    return '\n'.join(out)



def hotspot_comments(text):
    """'// name' after the cases of switch (act) in the room scripts: the
    hotspot names of tools/hotspots.txt for the room of RoomNN[ab]Action, the
    German item names for verbs on inventory items (verb::onItem: act = item,
    verb::onItems: act = smaller item * 100 + larger item)"""
    import gen_items
    hs = {}
    for l in open(os.path.join(HERE, 'hotspots.txt'), encoding='utf-8'):
        p = l.split(None, 2)
        if len(p) == 3 and p[0].startswith('0x'):
            hs[(int(p[0], 16), int(p[1], 16))] = p[2].strip()
    it = {off: com.split(';')[0].strip() for off, _, com in gen_items.load()}
    lines = text.split('\n')
    room = None
    for i, l in enumerate(lines):
        m = re.match(r'void (\w+)\(Ctx &c\)', l)
        if m:
            mm = re.match(r'Room([0-9A-F]{1,2})[a-c]?Action$', m.group(1))
            room = int(mm.group(1), 16) if mm else 5 if m.group(1) == 'CaveOverviewAction' else None
            continue
        if l.strip() != 'switch (act) {':
            continue
        ind = len(l) - len(l.lstrip('\t'))
        vlabel = ''
        for k in range(i - 1, -1, -1):
            lk = lines[k]
            if re.match(r'void \w+\(Ctx &c\)', lk):
                break
            if len(lk) - len(lk.lstrip('\t')) < ind and lk.lstrip().startswith('case verb::'):
                vlabel = lk
                break
        for j in range(i + 1, len(lines)):
            lj = lines[j]
            indj = len(lj) - len(lj.lstrip('\t'))
            if indj == ind and lj.strip() == '}':
                break
            mm = re.match(r'^(\t*case )(0x[0-9A-Fa-f]+|\d+):$', lj)
            if indj != ind or not mm:
                continue
            v = int(mm.group(2), 0)
            if 'onItems(' in vlabel:
                a, b = divmod(v, 100)
                n = '%s + %s' % (it[a], it[b]) if a in it and b in it else None
            elif v < 100:
                n = it.get(v) if 'onItem(' in vlabel else hs.get((room, v))
            elif room is None:
                n = None
            else:
                # an item used with a hotspot: item * 100 + hotspot
                a, b = divmod(v, 100)
                n = '%s + %s' % (it[a], hs[(room, b)]) if a in it and (room, b) in hs else None
            if n:
                lines[j] = lj + ' // ' + n
    return '\n'.join(lines)



# calls written with the wrappers of src/native/calls.h: (seg, off) ->
# (wrapper, argument shape): w word, p pointer, d resource and l longint
# from two words (high, low), r room number, P point and R rectangle from 2/4 words, V the 5 verb/argument
# pairs of DefineHotspot, S/O the 3 {obj, stop, frame} / {obj, frame} of
# SetObjectStates / SeqAfterStates (pushed objects first)
WRAPPERS = {
    (22, 0x0A4F): ('defineHotspot', 'VpwwRwPw'),
    (22, 0x720B): ('heroUseAnim', 'pwdPwwww'),
    (22, 0x72B4): ('heroUseAnimWithObject', 'wwwpwddPwwww'),
    (22, 0x0003): ('seqSetup1', 'PdwwwPwdwwww'),
    (22, 0x00BD): ('seqSetup2', 'PPddwwwPwdwwww'),
    (19, 0x76DF): ('startDialog', 'wwwwwww'),
    (24, 0x3CBB): ('objectInit', 'pPlwwwww'),
    (22, 0x7040): ('placeAnim', 'Pwdw'),
    (22, 0x9482): ('placeBackgroundObject', 'wPwdw'),
    (22, 0x941C): ('setSoundCue', 'wwwww'),
    (2, 0x3818): ('loadRoom', 'rddd'),
    (22, 0x01DA): ('setObjectStates', 'S'),
    (22, 0x02DC): ('seqAfterStates', 'O'),
    (22, 0x018C): ('seqHeroExit', 'PwPww'),
    (22, 0x70E4): ('placeAnimObject', 'wPwdw'),
    (23, 0x1AE2): ('musicLoad', 'wd'),
    (23, 0x2527): ('sampleLoad', 'wdw'),
    (24, 0x401D): ('spriteSetLoad', 'pdw'),
}
_IMPURE = re.compile(r'call(?:Far|Regs|Import)|\+\+|--|[^=!<>]=[^=]')


def _top_args(body):
    """'.w(x).p(y)...' -> [('w', 'x'), ('p', 'y'), ...] or None"""
    out, i = [], 0
    while i < len(body):
        m = re.match(r'\.(w|p|d)\(', body[i:])
        if not m:
            return None
        k, depth, j = m.group(1), 1, i + 3
        while j < len(body) and depth:
            depth += {'(': 1, ')': -1}.get(body[j], 0)
            j += 1
        if depth:
            return None
        out.append((k, body[i + 3:j - 1]))
        i = j
    return out


def call_wrappers(text):
    """c.callFar(seg, off, Args()...) statements of the procedures in WRAPPERS
    -> the named-parameter wrappers of calls.h (same words pushed). Only
    statements whose arguments have no side effects (argument evaluation
    order is unspecified in C++)"""
    import gen_rooms
    import gen_verbs
    vb = {off: name for off, name, _ in gen_verbs.load()}
    rm = {off: name for off, name, _ in gen_rooms.load()}

    def const(t):
        return int(t, 0) if re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', t) else None

    def sub(m):
        ind, seg, off, body, com = m.group(1), int(m.group(2)), int(m.group(3), 16), m.group(4), m.group(5)
        w = WRAPPERS.get((seg, off))
        args = _top_args(body) if w else None
        if args is None or _IMPURE.search(body):
            return m.group(0)
        out, k = [], 0
        for s in w[1]:
            need = {'w': 1, 'r': 1, 'p': 1, 'd': 2, 'l': 2, 'P': 2, 'R': 4, 'V': 10, 'S': 9, 'O': 6}[s]
            part = args[k:k + need]
            k += need
            if len(part) < need or any(a[0] != ('p' if s == 'p' else 'w') for a in part):
                return m.group(0)
            vals = [a[1] for a in part]
            if s in 'dl':
                hi, lo = const(vals[0]), const(vals[1])
                if hi is None or lo is None:
                    return m.group(0)
                v = hi << 16 | lo
                if s == 'l' or v == 0:
                    out.append('0x%X' % v)
                elif v == 99999999:
                    out.append('RES_NONE')
                else:
                    out.append('resource(%d, %d)' % divmod(v, 10000000))
            elif s in 'PR':
                out.append('{%s}' % ', '.join(vals))
            elif s in 'SO':
                g = 3 if s == 'S' else 2
                out += ['{%s}' % ', '.join(vals[i + 3 * j] for j in range(g)) for i in range(3)]
            elif s == 'r':
                cv = const(vals[0])
                out.append('room::' + rm[cv] if cv in rm else vals[0])
            elif s == 'V':
                pairs = [(vals[2 * i], vals[2 * i + 1]) for i in range(5)]
                while pairs and const(pairs[-1][0]) == 0 and const(pairs[-1][1]) == 0:
                    pairs.pop()
                ps = []
                for v, a in pairs:
                    cv = const(v)
                    ps.append('{%s, %s}' % ('verb::' + vb[cv] if cv in vb else v, a))
                out.append('{%s}' % ', '.join(ps))
            else:
                out.append(vals[0])
        if k != len(args):
            return m.group(0)
        sm = re.search(r'("(?:[^"\\]|\\.)*")\s*$', com or '')
        return '%s%s(c, %s);%s' % (ind, w[0], ', '.join(out), ' // ' + sm.group(1) if sm else '')
    return re.sub(r'^(\s*)c\.callFar\((\d+), 0x([0-9A-F]+), Args\(\)(.*)\);( // .*)?$', sub, text, flags=re.M)


def addr_of(tok):
    """[0x23c3] or [g_flags] -> int"""
    t = tok.strip('[]')
    if t.startswith('0x'):
        return int(t, 16)
    if t in GLOB:
        return GLOB[t]
    raise ValueError('unknown global ' + t)


def func_of(name):
    m = re.match(r'sub_(\d+)_([0-9A-F]+)$', name)
    if m:
        return int(m.group(1)), int(m.group(2), 16)
    return FUNCS[name]


REL = {'je': '==', 'jne': '!=', 'jb': '<', 'jbe': '<=', 'ja': '>', 'jae': '>='}
NEG = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def test(x, rel, v):
    return {'==': x == v, '!=': x != v, '<': x < v, '<=': x <= v, '>': x > v, '>=': x >= v}[rel]


def split(rng, rel, v):
    """value range (lo, hi) -> (range if the jump is taken, range if not); None = impossible"""
    lo, hi = rng
    def cut(a, b):
        return (a, b) if a <= b else None
    t = {'==': cut(max(lo, v), min(hi, v)), '<': cut(lo, min(hi, v - 1)), '<=': cut(lo, min(hi, v)),
         '>': cut(max(lo, v + 1), hi), '>=': cut(max(lo, v), hi)}
    def without(v):  # the range minus one value (exact at the edges)
        if not lo <= v <= hi:
            return rng
        if lo == hi:
            return None
        return (lo + 1, hi) if v == lo else (lo, hi - 1) if v == hi else rng
    if rel == '!=':
        return without(v), t['==']
    if rel == '==':
        return t['=='], without(v)
    neg = {'<': '>=', '<=': '>', '>': '<=', '>=': '<'}[rel]
    return t[rel], t[neg]


def cond_str(addr, rel, val):
    g = addr if isinstance(addr, str) else 'c.g8(0x%04X)' % addr  # str: an indexed flag
    if val == 0 and rel in ('!=', '>'):
        return g
    if val == 0 and rel in ('==', '<='):
        return '!' + g
    return '%s %s %d' % (g, rel, val)


class Unsupported(Exception):
    pass


def disasm(seg, off):
    out = subprocess.run([os.path.join(HERE, 'fn.sh'), '%d:%04X' % (seg, off)], capture_output=True,
                         text=True, check=True).stdout
    ins = []
    for line in out.splitlines():
        m = re.match(r'\s+\d+:([0-9A-F]+)\s+[0-9a-f]+\s+(\S+)\s*([^;]*)(;\s*(.*))?$', line)
        if m:
            ins.append((int(m.group(1), 16), m.group(2), m.group(3).strip(), m.group(5) or ''))
    return ins


def num(s):
    return int(s.strip(), 0)


class Script:
    def __init__(self, seg, off):
        self.seg = seg
        self.ins = disasm(seg, off)
        self.idx = {a: i for i, (a, _, _, _) in enumerate(self.ins)}
        self.empty = None
        self.verbs, self.acts = set(), set()
        for a, op, arg, cm in self.ins:
            if op == 'mov' and arg.startswith('di, 0x') and cm == '""':
                self.empty = num(arg.split(',')[1])

    def tgt(self, s):
        return self.idx[int(s.split('_')[-1], 16)]

    def bool_arg(self, i, flags, al):
        """A boolean argument computed with jumps (Pascal "a and b", "not a").
        Walks every path from the branch at i to the "push ax" that consumes
        AL. Returns (C expression, index of the push) or None."""
        ends = []

        def walk(i, flags, al, conds, depth):
            if depth > 40:
                raise Unsupported('bool')
            while True:
                a, op, arg, cm = self.ins[i]
                if op == 'cmp' and arg.startswith('byte ptr ['):
                    m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                    flags = (addr_of(m.group(1)), num(m.group(2)))
                elif op in REL and flags:
                    rel = REL[op]
                    walk(self.tgt(arg), flags, al, conds + [(flags[0], rel, flags[1])], depth + 1)
                    conds = conds + [(flags[0], NEG[rel], flags[1])]
                elif op == 'mov' and re.match(r'al, (0x[0-9a-f]+|\d+)$', arg):
                    al = num(arg.split(',')[1])
                elif op == 'inc' and arg == 'ax' and al is not None:
                    al += 1
                elif op == 'jmp':
                    i = self.tgt(arg)
                    continue
                elif op == 'push' and arg == 'ax' and al is not None:
                    ends.append((conds, al, i))
                    return
                else:
                    raise Unsupported('bool')
                i += 1
        try:
            walk(i, flags, al, [], 0)
        except Unsupported:
            return None
        if len({e[2] for e in ends}) != 1 or any(e[1] not in (0, 1) for e in ends):
            return None
        terms = [' && '.join(cond_str(*c) for c in conds) or 'true' for conds, v, _ in ends if v == 1]
        if not terms:
            return '0', ends[0][2]
        if len(terms) == 1:
            return '(%s)' % terms[0], ends[0][2]
        return '(%s)' % ' || '.join('(%s)' % t for t in terms), ends[0][2]

    # explore: returns a tree: ('fx', [effects]) or ('if', (addr, val), tree_eq, tree_ne) with effects
    # before the branch kept as ('seq', [effects], tree)
    def run(self, verb, act, i=0, regs=None, pushes=None):
        regs = dict(regs or {})
        fx = []
        pushes = list(pushes or [])  # arguments pushed before a branch belong to both paths
        while True:
            a, op, arg, cm = self.ins[i]
            if op in ('push',) and arg == 'bp' and i == 0 or (op == 'mov' and arg == 'bp, sp') or op == 'enter':
                pass
            elif op == 'mov' and arg == 'ax, word ptr [g_verb]':
                regs['ax'] = verb
                regs['src'] = 'verb'
            elif op == 'mov' and arg == 'ax, word ptr [g_action]':
                regs['ax'] = act
                regs['src'] = 'act'
            elif op == 'cmp' and arg.startswith('ax,'):
                v = num(arg.split(',')[1])
                (self.verbs if regs['src'] == 'verb' else self.acts).add(v)
                regs['flags'] = ('const', regs['ax'], v)
            elif op == 'cmp' and re.match(r'word ptr \[g_(verb|action)\], ', arg):
                isverb = 'g_verb' in arg
                v = num(arg.split(',')[1])
                (self.verbs if isverb else self.acts).add(v)
                regs['flags'] = ('const', verb if isverb else act, v)
            elif op == 'mov' and arg == 'dx, ax' and regs.get('al', ('',))[0] == 'g8':
                regs['dx'] = regs.pop('al')
            elif op == 'imul' and re.match(r'di, ax, (0x[0-9a-f]+|\d+)$', arg) and regs.get('al', ('',))[0] == 'g8':
                regs['di'] = ('lin', [(regs.pop('al')[1], num(arg.split(',')[2]))])  # table index
            elif op == 'add' and arg == 'di, dx' and regs.get('di', ('',))[0] == 'lin' and regs.get('dx', ('',))[0] == 'g8':
                regs['di'] = ('lin', regs['di'][1] + [(regs.pop('dx')[1], 1)])
            elif op == 'mov' and re.match(r'al, byte ptr \[di [+-] 0x[0-9a-f]+\]$', arg) and regs.get('di', ('',))[0] in ('lin', 'idx'):
                m = re.match(r'al, byte ptr \[di ([+-]) (0x[0-9a-f]+)\]$', arg)
                base = num(m.group(2)) * (1 if m.group(1) == '+' else -1) & 0xFFFF
                terms = regs['di'][1] if regs['di'][0] == 'lin' else [(regs['di'][1], 1)]
                idx = ' + '.join(('c.g8(0x%04X)' % a if k == 1 else 'c.g8(0x%04X) * 0x%X' % (a, k)) for a, k in terms)
                regs['al'] = ('g8', 'c.g8((uint16_t)(0x%04X + %s))' % (base, idx))  # a table entry
            elif op == 'mov' and arg == 'di, ax' and regs.get('al', ('',))[0] == 'g8':
                regs['di'] = ('idx', regs.pop('al')[1])  # array index
            elif op == 'cmp' and re.match(r'byte ptr \[di \+ 0x[0-9a-f]+\], ', arg) and regs.get('di', ('',))[0] == 'idx':
                m = re.match(r'byte ptr \[di \+ (0x[0-9a-f]+)\], (\S+)$', arg)
                key = 'c.g8((uint16_t)(0x%04X + c.g8(0x%04X)))' % (num(m.group(1)), regs['di'][1])
                regs['flags'] = ('flag', key, num(m.group(2)))
            elif op == 'cmp' and arg.startswith('byte ptr ['):
                m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                regs['flags'] = ('flag', addr_of(m.group(1)), num(m.group(2)))
            elif op == 'cmp' and arg.startswith('al,') and regs.get('al', ('',))[0] == 'g8':
                regs['flags'] = ('flag', regs['al'][1], num(arg.split(',')[1]))
            elif op in REL:
                fl = regs['flags']
                rel = REL[op]
                if fl[0] == 'const':
                    if test(fl[1], rel, fl[2]):
                        i = self.tgt(arg)
                        continue
                else:
                    if pushes:  # a branch while arguments are pushed: a boolean argument?
                        al = regs['al'][1] if regs.get('al', ('',))[0] == 'imm' else None
                        b = self.bool_arg(i, (fl[1], fl[2]), al)
                        if b:
                            pushes.append(('expr', b[0]))
                            regs.pop('al', None)
                            i = b[1] + 1
                            continue
                    # flags are bytes: track the range each one can still have on this path
                    ranges = regs.get('ranges', {})
                    yes, no = split(ranges.get(fl[1], (0, 255)), rel, fl[2])
                    if yes is None or no is None:
                        if yes is not None:
                            i = self.tgt(arg)
                        else:
                            i += 1
                        continue
                    ry, rn = dict(regs), dict(regs)
                    ry['ranges'] = {**ranges, fl[1]: yes}
                    rn['ranges'] = {**ranges, fl[1]: no}
                    tree = ('if', (fl[1], rel, fl[2]), self.run(verb, act, self.tgt(arg), ry, pushes),
                            self.run(verb, act, i + 1, rn, pushes))
                    return ('seq', fx, tree)
            elif op == 'jmp':
                i = self.tgt(arg)
                continue
            elif op == 'mov' and re.match(r'di, (0x[0-9a-f]+|\d+)$', arg):
                regs['di'] = ('str', num(arg.split(',')[1]), cm)
            elif op == 'mov' and arg.startswith('byte ptr ['):
                m = re.match(r'byte ptr (\[[^\]]+\]), (\S+)$', arg)
                fx.append(('w8', addr_of(m.group(1)), num(m.group(2))))
                v8 = num(m.group(2)) & 0xFF
                regs['ranges'] = {**{k: v for k, v in regs.get('ranges', {}).items() if not isinstance(k, str)},
                                  addr_of(m.group(1)): (v8, v8)}
            elif op == 'xor' and arg == 'ax, ax':
                regs['ax'], regs['src'] = 0, 'const'
                regs.pop('al', None)
            elif op == 'mov' and re.match(r'word ptr \[[^\]]+\], ax$', arg) and regs.get('src') == 'const':
                fx.append(('w16', addr_of(arg[9:arg.index(']') + 1]), regs['ax']))
                w = addr_of(arg[9:arg.index(']') + 1])
                regs['ranges'] = {k: v for k, v in regs.get('ranges', {}).items()
                                  if k not in (w, w + 1) and not isinstance(k, str)}
            elif op == 'mov' and arg.startswith('word ptr ['):
                m = re.match(r'word ptr (\[[^\]]+\]), (\S+)$', arg)
                fx.append(('w16', addr_of(m.group(1)), num(m.group(2))))
                w = addr_of(m.group(1))
                regs['ranges'] = {k: v for k, v in regs.get('ranges', {}).items()
                                  if k not in (w, w + 1) and not isinstance(k, str)}
            elif op in ('inc', 'dec') and arg.startswith('byte ptr ['):
                fx.append((op + '8', addr_of(arg[9:])))
                regs['ranges'] = {k: v for k, v in regs.get('ranges', {}).items()
                                  if k != addr_of(arg[9:]) and not isinstance(k, str)}
            elif op == 'push' and arg == 'cs':
                pass
            elif op == 'push' and arg == 'di':
                pushes.append(regs['di'])
            elif op == 'push' and re.match(r'-?(0x[0-9a-f]+|\d+)$', arg):
                pushes.append(('imm', num(arg)))
            elif op == 'push' and arg.startswith('word ptr ['):
                pushes.append(('g16', addr_of(arg[9:])))
            elif op == 'mov' and re.match(r'al, (0x[0-9a-f]+|\d+)$', arg):
                regs['al'] = ('imm', num(arg.split(',')[1]))  # e.g. a boolean argument
            elif op == 'inc' and arg == 'ax' and regs.get('al', ('',))[0] == 'imm':
                regs['al'] = ('imm', regs['al'][1] + 1)  # boolean "not flag"
            elif op == 'mov' and arg.startswith('al, byte ptr ['):
                regs['al'] = ('g8', addr_of(arg[13:]))
            elif op == 'xor' and arg == 'ah, ah' and regs.get('al'):
                pass
            elif op == 'push' and arg == 'ax' and regs.get('al'):
                pushes.append(regs.pop('al'))
            elif op == 'callf':
                regs['ranges'] = {}  # a called function may change any flag
                fx.append(('call', arg, tuple(pushes)))
                pushes = []
            elif op in ('leave', 'retf'):
                return ('seq', fx, None)
            else:
                raise Unsupported('%d:%04X %s %s' % (self.seg, a, op, arg))
            i += 1


def same(a, b):
    return a == b


class Emit:
    def __init__(self, sc, name):
        self.sc = sc
        self.name = name
        self.lines = []

    def str_arg(self, p):
        return 'codeStr(c, SEG, 0x%04X)' % p[1]

    def effect(self, e, ind):
        o = []
        if e[0] == 'w8':
            o.append('c.s8(0x%04X, %d);' % (e[1], e[2]))
        elif e[0] in ('inc8', 'dec8'):
            o.append('c.s8(0x%04X, (uint8_t)(c.g8(0x%04X) %s 1));' % (e[1], e[1], '+' if e[0] == 'inc8' else '-'))
        elif e[0] == 'w16':
            o.append('c.s16(0x%04X, 0x%X);' % (e[1], e[2]))
        else:
            _, name, args = e
            if name == 'DefaultResponse' and not args:
                o.append('defaultResponse(c);')
            elif name == 'Say' and len(args) == 5 and all(a[0] == 'str' for a in args):
                ls = [a[1] for a in args]
                while ls and ls[-1] == self.sc.empty:
                    ls.pop()
                o.append('say({%s}); // %s' % (', '.join('0x%04X' % l for l in ls), args[0][2]))
            else:
                seg, off = func_of(name)
                parts = []
                for a in args:
                    if a[0] == 'str':
                        parts.append('.p(%s)' % self.str_arg(a))
                    elif a[0] == 'imm':
                        parts.append('.w(0x%X)' % (a[1] & 0xFFFF))
                    elif a[0] == 'g8':
                        parts.append('.w(%s)' % a[1] if isinstance(a[1], str) else '.w(c.g8(0x%04X))' % a[1])
                    elif a[0] == 'expr':
                        parts.append('.w(%s)' % a[1])
                    elif a[0] == 'g16':
                        parts.append('.w(c.g16(0x%04X))' % a[1])
                    elif a[0] == 'dptr':
                        parts.append('.p(c.ds(0x%04X))' % a[1])
                    elif a[0] == 'expr_p':
                        parts.append('.p(c.ds(%s))' % a[1])
                    else:
                        raise Unsupported('argument ' + repr(a))
                comment = ' // ' + name
                strs = [a[2] for a in args if a[0] == 'str' and a[2] != '""']
                if strs:
                    comment += ' ' + ' '.join(strs)
                o.append('c.callFar(%d, 0x%04X, Args()%s);%s' % (seg, off, ''.join(parts), comment))
        return [ind + x for x in o]

    def tree(self, t, ind):
        out = []
        if t is None:
            return out
        kind = t[0]
        if kind == 'seq':
            for e in t[1]:
                out += self.effect(e, ind)
            out += self.tree(t[2], ind)
        elif kind == 'if':
            (addr, rel, val), tt, tf = t[1], t[2], t[3]
            yes, no = self.tree(tt, ind + '\t'), self.tree(tf, ind + '\t')
            if not yes and not no:
                return out
            if not yes or (no and val == 0 and rel in ('==', '<=')):
                rel, yes, no = NEG[rel], no, yes
            out.append(ind + 'if (%s) {' % cond_str(addr, rel, val))
            out += yes
            if no:
                out.append(ind + '} else {')
                out += no
            out.append(ind + '}')
        return out


def main():
    seg, off = sys.argv[1].split(':')
    seg, off = int(seg), int(off, 16)
    name = sys.argv[2] if len(sys.argv) > 2 else 'Room_%d_%04X' % (seg, off)
    sc = Script(seg, off)
    OTHER = 0x7FFF
    # first pass collects the compared values
    sc.run(OTHER, OTHER)
    for _ in range(3):
        for v in list(sc.verbs) + [OTHER]:
            for a in list(sc.acts) + [OTHER]:
                sc.run(v, a)
    verbs = sorted(sc.verbs)
    # every value up to the largest small compared one, so that range
    # compares (jb/ja) are covered as well
    small = [v for v in sc.acts if v < 0x100]
    acts = sorted(set(sc.acts) | set(range(0, max(small, default=0) + 2)))
    em = Emit(sc, name)
    trees = {(v, a): sc.run(v, a) for v in verbs + [OTHER] for a in acts + [OTHER]}
    out = []
    out.append('// procedure %s   (%d:%04X), derived by tools/derive_room.py' % (name, seg, off))
    out.append('void %s(Ctx &c) {' % name)
    out.append('\tconstexpr int SEG = %d;' % seg)
    out.append('\tauto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x%04X, l); };' % (sc.empty or 0))
    out.append('\tuint16_t verb = c.g16(g_verb), act = c.g16(g_action);')
    out.append('\tswitch (verb) {')

    def body_for(v, ind):
        res = []
        default = em.tree(trees[(v, OTHER)], ind + '\t')
        cases = []
        for a in acts:
            b = em.tree(trees[(v, a)], ind + '\t')
            if b != default:
                cases.append((a, b))
        if not cases:
            return em.tree(trees[(v, OTHER)], ind)
        res.append(ind + 'switch (act) {')
        # group equal bodies
        done = set()
        for a, b in cases:
            if a in done:
                continue
            group = [x for x, y in cases if y == b]
            done.update(group)
            for x in group:
                res.append(ind + 'case 0x%X:' % x)
            res += b
            res.append(ind + '\tbreak;')
        if default:
            res.append(ind + 'default:')
            res += default
        res.append(ind + '}')
        return res

    other_body = body_for(OTHER, '\t\t')
    for v in verbs:
        b = body_for(v, '\t\t')
        if b == other_body:
            continue
        out.append('\tcase 0x%X:' % v)
        out += b
        out.append('\t\tbreak;')
    if other_body:
        out.append('\tdefault:')
        out += other_body
    out.append('\t}')
    out.append('}')
    if not any(l.lstrip().startswith('say(') for l in out):
        out = [l for l in out if not l.startswith('\tauto say = ')]  # a script without speech
    if not any('switch (act)' in l for l in out):
        out = [l.replace(', act = c.g16(g_action);', ';') for l in out]
    if not any('SEG' in l for l in out if not l.startswith('\tconstexpr int SEG')):
        out = [l for l in out if not l.startswith('\tconstexpr int SEG')]
    print(catalogue_names('\n'.join(out)))


if __name__ == '__main__':
    main()
