#!/usr/bin/env python3
"""A small decompiler for the 16-bit Turbo Pascal code of HW.EXE: turns one
function of the disassembly into C++ for the native port.

    tools/decomp.py 22:0849 Name > /tmp/x.cpp     (--ret ax|dxax|al)

Stages:
  1. parse the function (tools/fn.sh) and split it into basic blocks
  2. lift every instruction into assignments to variables: the registers
     (ax, bx, ...), the locals [bp-N] (or guest memory, see below), stack
     slots s0, s1, ... for pushed words (consumed by calls) and temporaries;
     compare/jump pairs become conditions
  3. per block: copy propagation and removal of dead assignments (liveness
     over the whole function), algebraic simplification (8-bit register
     halves, masks)
  4. structure: natural loops become "for (;;)" with break/continue, two-way
     branches "if/else" up to their immediate postdominator; whatever does
     not fit gets a goto, so every function can be emitted

Locals stay C++ variables unless their address is taken (lea, push ss,
nested procedures, mixed sizes); then the function allocates its frame on
the guest stack (c.frame) and the locals are memory like in the original.
SS = DS (DGROUP) is assumed, as in every Turbo Pascal program.

Instructions outside the supported subset abort with the address
(Unsupported), the generated code is checked by the verifier at runtime.
"""
import os
import re
import subprocess
import sys

import derive_room as dr
import gen_globals

HERE = os.path.dirname(os.path.abspath(__file__))
GLOB, FUNCS = dr.GLOB, dr.FUNCS
ADDR2NAME = {v: k for k, v in FUNCS.items()}


class Unsupported(Exception):
    pass


R16 = ('ax', 'cx', 'dx', 'bx', 'sp', 'bp', 'si', 'di')
R8 = {'al': ('ax', 0), 'ah': ('ax', 8), 'bl': ('bx', 0), 'bh': ('bx', 8),
      'cl': ('cx', 0), 'ch': ('cx', 8), 'dl': ('dx', 0), 'dh': ('dx', 8)}
SREG = ('es', 'ds', 'ss', 'cs', 'fs', 'gs')
JCC = {'je': '==', 'jne': '!=', 'jb': '<', 'jae': '>=', 'jbe': '<=', 'ja': '>',
       'jl': 's<', 'jge': 's>=', 'jle': 's<=', 'jg': 's>', 'js': 'neg', 'jns': 'pos'}
NEGREL = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '<=': '>', '>': '<=',
          's<': 's>=', 's>=': 's<', 's<=': 's>', 's>': 's<=', 'neg': 'pos', 'pos': 'neg'}
FLAG_WRITERS = {'cmp', 'test', 'add', 'sub', 'adc', 'sbb', 'and', 'or', 'xor', 'inc', 'dec', 'neg',
                'shl', 'shr', 'sar', 'rcl', 'rcr', 'imul', 'mul', 'div', 'idiv', 'callf', 'call', 'int'}
FLAG_READERS = set(JCC) | {'adc', 'sbb', 'rcl', 'rcr'}
FLAG_WRITERS |= {p + k + w for p in ('', 'repe ', 'repne ') for k in ('scas', 'cmps') for w in 'bw'}


# ---------------------------------------------------------------- parsing

def num(s):
    s = s.strip()
    neg = s.startswith('-')
    v = int(s.lstrip('-'), 0)
    return -v if neg else v


def parse_mem(s):
    """'byte ptr es:[di + 4]' -> ('m', size, seg, regs, disp, name)"""
    m = re.match(r'(?:(byte|word|dword) )?ptr (?:(\w\w):)?\[([^\]]*)\]$', s) or \
        re.match(r'()(?:(\w\w):)?\[([^\]]*)\]$', s)
    if not m:
        return None
    size = {'byte': 8, 'word': 16, 'dword': 32, '': 0, None: 0}[m.group(1)]
    regs, disp, name = [], 0, None
    for sign, t in re.findall(r'([+-]?)\s*([\w.]+)', m.group(3)):
        if t in R16:
            regs.append(t)
        elif re.match(r'(0x[0-9a-f]+|\d+)$', t):
            disp += -int(t, 0) if sign == '-' else int(t, 0)
        elif t in GLOB:
            disp += GLOB[t]
            name = t
        else:
            raise Unsupported('operand ' + s)
    return ('m', size, m.group(2), tuple(regs), disp, name)


def parse_op(s):
    s = s.strip()
    if s in R16 or s in SREG:
        return ('r', s)
    if s in R8:
        return ('r8', s)
    if re.match(r'-?(0x[0-9a-f]+|\d+)$', s):
        return ('i', num(s))
    if s.startswith('loc_'):
        return ('l', int(s.split('_')[-1], 16) & 0xFFFF)  # rel16 wraps
    mm = parse_mem(s)
    if mm:
        return mm
    return ('n', s)  # a name (call target)


ASM = {}  # seg -> {addr: (op, args, comment)}, NEXT: seg -> {addr: next addr}
NEXT = {}


def load_asm():
    if ASM:
        return
    import pickle
    src = os.path.join(HERE, '..', '..', 're', 'hw.asm')
    cache = os.path.join(os.environ.get('TMPDIR', '/tmp'), 'decomp_asm.pickle')
    try:
        if os.path.getmtime(cache) > os.path.getmtime(src):
            with open(cache, 'rb') as fh:
                a, n = pickle.load(fh)
            ASM.update(a)
            NEXT.update(n)
            return
    except OSError:
        pass
    last = {}
    for line in open(src, encoding='utf-8', errors='replace'):
        m = re.match(r'\s+(\d+):([0-9A-F]+)\s+([0-9a-f]+)\s+(\S+)\s*([^;]*)(;\s*(.*))?$', line)
        if not m or m.group(3) in ('db', 'dw', 'dd'):
            continue
        seg, a = int(m.group(1)), int(m.group(2), 16)
        ASM.setdefault(seg, {})[a] = (m.group(4), m.group(5).strip(), (m.group(7) or '').strip())
        if seg in last:
            NEXT.setdefault(seg, {})[last[seg]] = a
        last[seg] = a
    try:
        with open(cache, 'wb') as fh:
            pickle.dump((ASM, NEXT), fh)
    except OSError:
        pass


def make_ins(a, op, args, cm):
    if op in ('rep', 'repe', 'repne'):
        op2, _, args = args.partition(' ')
        op = op + ' ' + op2
        args = args.strip()
    ops = [x for x in re.split(r',\s*(?![^\[]*\])', args) if x] if args else []
    ops = [parse_op(x) for x in ops]
    m = re.search(r'reloc:(\S+)\(2\)', cm or '')
    if m:  # a segment selector the loader fills in
        ops = [('rs', m.group(1)) if x[0] == 'i' and x[1] & 0xFFFF == 0xFFFF else x for x in ops]
    return {'a': a, 'op': op, 'ops': ops, 'txt': op + ' ' + args, 'cm': cm}


def disasm(seg, off):
    """the instructions reachable from seg:off (jumps followed, calls not),
    in address order"""
    load_asm()
    code = ASM.get(seg, {})
    if off not in code:
        raise Unsupported('no disassembly for %d:%04X' % (seg, off))
    seen, todo = set(), [off]
    named = {}  # conditional jumps to a procedure entry (or a jump to our own): followed like labels
    while todo:
        a = todo.pop()
        while a is not None and a not in seen:
            if a not in code:
                raise Unsupported('%d:%04X jump into data' % (seg, a))
            seen.add(a)
            op, args, cm = code[a]
            if (op in JCC or op in ('jmp', 'loop', 'loope', 'loopne', 'jcxz')) and not args.startswith('loc_') and \
                    re.match(r'^[A-Za-z_]\w*$', args.strip()):
                try:
                    ts, to = target_of(args.strip(), seg)
                except Unsupported:
                    ts = None
                if ts == seg and (op != 'jmp' or to == off):
                    named[a] = to
                    todo.append(to)
            if (op in JCC or op in ('jmp', 'loop', 'loope', 'loopne', 'jcxz')) and args.startswith('loc_'):
                t_ = int(args.split('_')[-1], 16)
                if op == 'jmp' and (seg, t_) in JUMP_OUT:
                    break
                todo.append(t_)
            if op in ('jmp', 'ret', 'retf', 'iret') or is_noreturn(op, args) or isr_exit(seg, a):
                break
            a = NEXT.get(seg, {}).get(a)
    ins = [make_ins(a, *code[a]) for a in sorted(seen)]
    for i in ins:
        if i['a'] in named:
            i['ops'] = [('l', named[i['a']])]
    return ins


NORETURN = {'SYS_Halt', 'SYS_RunError'}  # end the program
# shared exits functions jump to with their entry stack (runtime error
# with the return address as error location): the native code leaves
# through c.jumpOut()
JUMP_OUT = {(25, 0x026D)}


def tail_jump(seg, i):
    """'jmp name' to another procedure of the segment: a tail call"""
    if i['op'] == 'jmp' and i['ops'] and i['ops'][0][0] == 'n':
        try:
            ts, to = target_of(i['ops'][0][1], seg)
        except Unsupported:
            return None
        if ts == seg:
            return to
    return None


# far calls through a pointer in memory: words the callee removes (Turbo
# Pascal conventions; the target is only known at run time)
LCALL_POP = {
    (25, 0x0927): 2,  # TextRec.InOutFunc(var F): Integer
    (25, 0x0935): 2,  # TextRec.FlushFunc(var F): Integer
    (25, 0x070A): 2,  # TextRec Open/Close function (var F): Integer
    (25, 0x0421): 1,  # HeapError(Size: Word): Integer
}


def jump_out(seg, i):
    if i['op'] == 'jmp' and i['ops'] and i['ops'][0][0] == 'l' and (seg, i['ops'][0][1]) in JUMP_OUT:
        return i['ops'][0][1]
    return None


def isr_exit(seg, a):
    """'leave' of an interrupt handler followed by 'pop ...; iret': the
    address of the first pop (the native code jumps there), else None"""
    code, nxt = ASM.get(seg, {}), NEXT.get(seg, {})
    if code.get(a, ('',))[0] != 'leave':
        return None
    b = nxt.get(a)
    first = b
    while b is not None and code[b][0] == 'pop':
        b = nxt.get(b)
    if b is not None and code[b][0] == 'iret' and first != b:
        return first
    return None


def is_noreturn(op, args):
    return op in ('call', 'callf') and args.strip() in NORETURN


_REGRES = {}
_NOWRITE = {'cmp', 'test', 'push', 'out', 'jmp', 'call', 'callf'}
_R8 = {'al': 'ax', 'ah': 'ax', 'bl': 'bx', 'bh': 'bx', 'cl': 'cx', 'ch': 'cx', 'dl': 'dx', 'dh': 'dx'}


def reg_result(seg, off):
    """True if the procedure at seg:off hands a DS back that it set without
    saving the old one: callers of it cannot be translated, since a call
    from native code keeps DS (other registers are read back after calls)"""
    if (seg, off) in _REGRES:
        return _REGRES[(seg, off)]
    if ADDR2NAME.get((seg, off), '').startswith('SYS_'):
        return False  # runtime: only its error exit (RunError) reloads DS
    try:
        ins = disasm(seg, off)
    except Unsupported:
        _REGRES[(seg, off)] = False
        return False
    ops_ = [(i['op'], i['ops']) for i in ins]
    res = any(o in ('mov', 'pop', 'lds') and ((x and x[0] == ('r', 'ds')) or o == 'lds') for o, x in ops_) \
        and not any((o == 'push' and x and x[0] == ('r', 'ds')) or
                    (o == 'mov' and len(x) == 2 and x[1] == ('r', 'ds')) for o, x in ops_)
    _REGRES[(seg, off)] = res
    return res


_POP = {}


_CF = {}


def uses_caller_frame(seg, off):
    """a near helper that addresses [bp+N] without a frame of its own"""
    if (seg, off) not in _CF:
        try:
            ins = disasm(seg, off)
        except Unsupported:
            ins = []
        own = any(i['op'] == 'enter' or (i['op'] == 'mov' and i['ops'] == [('r', 'bp'), ('r', 'sp')]) for i in ins)
        _CF[(seg, off)] = not own and any(x[0] == 'm' and 'bp' in x[3] for i in ins for x in i['ops'])
    return _CF[(seg, off)]


_BP = {}


def byte_params(seg, off):
    """bp offsets of the stack parameters a Pascal procedure only ever reads
    or writes as a byte (byte parameters are pushed as a word: the upper
    byte is never looked at). Empty when the frame can be reached in other
    ways (address taken, BP passed on to nested procedures, frameless
    helpers reading our frame)."""
    key = (seg, off)
    if key in _BP:
        return _BP[key]
    _BP[key] = res = set()
    try:
        ins = disasm(seg, off)
    except Unsupported:
        return res
    t0 = [i['txt'].split(';')[0].strip() for i in ins[:3]]
    if t0[:2] != ['push bp', 'mov bp, sp'] and t0 != ['inc bp', 'push bp', 'mov bp, sp']:
        return res
    acc = {}
    for k, i in enumerate(ins):
        o, ops = i['op'], i['ops']
        if k > 2 and (o == 'lea' or (o == 'push' and ops and ops[0] in (('r', 'bp'), ('r', 'ss')))
                      or (o in ('mov', 'xchg') and len(ops) == 2 and ('r', 'bp') in ops[1:]
                          and ops[0] != ('r', 'sp'))):
            return res
        if o in ('call', 'lcall') and ops and ops[0][0] in ('l', 'n'):
            try:
                t = (seg, ops[0][1]) if ops[0][0] == 'l' else target_of(ops[0][1], seg)
            except Unsupported:
                continue
            if uses_caller_frame(*t):
                return res
        for x in ops:
            if x[0] == 'm' and 'bp' in x[3]:
                if len(x[3]) != 1:
                    return res
                if x[4] <= 0:
                    continue
                sz = x[1]
                if not sz:
                    sz = 8 if any(y[0] == 'r8' for y in ops) else 16
                if o in ('les', 'lds', 'lfs', 'lgs'):
                    sz = 32
                for b in range(max(sz // 8, 1)):
                    acc.setdefault(x[4] + b, set()).add((x[4], sz))
    for d, ss in acc.items():
        if ss == {(d, 8)} and d + 1 not in acc:
            res.add(d)
    return res


def ret_kind(seg, off, depth=0):
    """(far, bytes popped) of a procedure's return; through tail calls"""
    ins = disasm(seg, off)
    for i in ins:
        if i['op'] in ('retf', 'ret'):
            return i['op'] == 'retf', (i['ops'][0][1] if i['ops'] else 0)
    if depth < 4:
        for i in ins:
            to = tail_jump(seg, i)
            if to is not None:
                return ret_kind(seg, to, depth + 1)
    return None


def callee_info(seg, off):
    """(bytes popped, is a Pascal procedure with a frame)"""
    if (seg, off) not in _POP:
        try:
            ins = disasm(seg, off)
        except Unsupported:
            raise Unsupported('callee %d:%04X not found' % (seg, off))
        rk = ret_kind(seg, off)
        if rk is None:
            raise Unsupported('callee %d:%04X without ret' % (seg, off))
        pop = rk[1]
        pascal = ins[0]['op'] == 'enter' or (ins[0]['txt'].strip() == 'push bp' and len(ins) > 1
                                             and ins[1]['txt'].strip() == 'mov bp, sp')
        _POP[(seg, off)] = (pop, pascal)
    return _POP[(seg, off)]


_INPUTS = {}
_BUSY = set()
SAVED = {}


def reg_of(x):
    if x[0] == 'r':
        return x[1]
    if x[0] == 'r8':
        return R8[x[1]][0]
    return None


E2R = {'eax': 'ax', 'ebx': 'bx', 'ecx': 'cx', 'edx': 'dx', 'esi': 'si', 'edi': 'di'}
STACK_ONLY = {'SYS_StrStore', 'SYS_StrLoad', 'SYS_StrConcat', 'SYS_Copy', 'SYS_StrCmp', 'SYS_Pos', 'SYS_Insert',
              'SYS_Move', 'SYS_CharToStr', 'SYS_WriteStr', 'SYS_WriteLn', 'SYS_WriteChar', 'SYS_WriteLong'}


HALVES = {'ax': ('al', 'ah'), 'bx': ('bl', 'bh'), 'cx': ('cl', 'ch'), 'dx': ('dl', 'dh')}
UNIT2REG = {'al': 'ax', 'ah': 'ax', 'bl': 'bx', 'bh': 'bx', 'cl': 'cx', 'ch': 'cx', 'dl': 'dx', 'dh': 'dx',
            'si': 'si', 'di': 'di', 'es': 'es', 'fs': 'fs', 'gs': 'gs'}
ALLUNITS = frozenset(UNIT2REG)


def units(x):
    if x is None:
        return set()
    if x[0] == 'r8':
        return {x[1]}
    name = x[1] if x[0] in ('r', 'n') else None
    name = E2R.get(name, name)
    if name in HALVES:
        return set(HALVES[name])
    if name in ('si', 'di', 'es', 'fs', 'gs'):
        return {name}
    return set()


def ins_ud(i, seg):
    """(units used, units defined) of one instruction, for the liveness of
    callee inputs"""
    o, ops = i['op'], i['ops']
    use, d = set(), set()
    for x in ops:
        if x[0] == 'm':
            for r in x[3]:
                use |= units(('r', r))
            if x[2] in ('es', 'fs', 'gs'):
                use.add(x[2])
    base = o.split()[-1]
    if base[:4] in ('lods', 'stos', 'movs', 'scas', 'cmps'):
        k, w = base[:4], base[4:]
        acc = {'al'} if w == 'b' else {'al', 'ah'}
        use |= {'si'} if k in ('lods', 'movs', 'cmps') else set()
        use |= {'di', 'es'} if k in ('stos', 'movs', 'scas', 'cmps') else set()
        use |= acc if k in ('stos', 'scas') else set()
        d |= acc if k == 'lods' else set()
        d |= {'si'} if k in ('lods', 'movs', 'cmps') else set()
        d |= {'di'} if k in ('stos', 'movs', 'scas', 'cmps') else set()
        if o.startswith('rep'):
            use |= {'cl', 'ch'}
            d |= {'cl', 'ch'}
        return use, d
    dst = ops[0] if ops else None
    src = ops[1:] if len(ops) > 1 else []
    for x in src:
        use |= units(x)
    if o in ('mov', 'movzx', 'movsx', 'lea', 'in'):
        d |= units(dst)
        if o == 'in' and ops[1] == ('r', 'dx'):
            use |= {'dl', 'dh'}
    elif o in ('les', 'lds'):
        d |= units(dst) | ({'es'} if o == 'les' else set())
    elif o == 'pop':
        d |= units(dst)
    elif o in ('xor', 'sub') and len(ops) == 2 and ops[0] == ops[1]:
        d |= units(dst)
        use -= units(dst)
    elif o == 'push':
        if not (dst and dst[0] == 'r' and dst[1] in SAVED.get(seg, ())):
            use |= units(dst)  # pushed to be popped back again: not an input
    elif o in ('cmp', 'test', 'out'):
        use |= units(dst)
    elif o == 'xchg':
        d.add('XCHG')
    elif o in ('mul', 'imul', 'div', 'idiv') and len(ops) == 1:
        use |= units(dst)
        r8 = dst[0] == 'r8' or (dst[0] == 'm' and dst[1] == 8)
        if r8:
            use |= {'al'} if o in ('mul', 'imul') else {'al', 'ah'}
            d |= {'al', 'ah'}
        else:
            use |= {'al', 'ah'} | ({'dl', 'dh'} if o in ('div', 'idiv') else set())
            d |= {'al', 'ah', 'dl', 'dh'}
    elif o == 'imul' and len(ops) == 3:
        d |= units(dst)
    elif o in ('cwd', 'cdq'):
        use |= {'ah'}
        d |= {'dl', 'dh'}
    elif o in ('cbw', 'cwde'):  # 98 in 16-bit code (the disassembler says cwde)
        use |= {'al'}
        d |= {'ah'}
    elif o in ('call', 'callf'):
        d |= ALLUNITS - {'es'}
        if dst and dst[0] == 'n' and dst[1] in IMPORT_POP and dst[1] not in IMPORT_REGS:
            pass  # KERNEL/RTM import: stack arguments only
        elif dst and dst[0] in ('n', 'l'):
            try:
                ts, to = (seg, dst[1]) if dst[0] == 'l' else target_of(dst[1], seg)
                for r in callee_inputs(ts, to):
                    use |= set(HALVES.get(r, (r,)))
            except Unsupported:
                use |= set(ALLUNITS)
        else:
            use |= set(ALLUNITS)
    elif o == 'int':
        use |= {'al', 'ah', 'bl', 'bh', 'cl', 'ch', 'dl', 'dh'}
        d |= ALLUNITS - {'es'}
    elif o in ('loop', 'loope', 'loopne', 'jcxz'):
        use |= {'cl', 'ch'}
        if o != 'jcxz':
            d |= {'cl', 'ch'}
    elif o in JCC or o in ('jmp', 'ret', 'retf', 'nop', 'cld', 'cli', 'sti', 'enter', 'leave'):
        pass
    elif dst:
        use |= units(dst)
        d |= units(dst)
    if o in ('shl', 'shr', 'sar', 'rol', 'ror', 'rcl', 'rcr', 'shld', 'shrd') and ('r8', 'cl') in ops:
        use.add('cl')
    return use, d


def callee_inputs(seg, off, ret_live=frozenset()):
    """registers (ax..di, es) whose value at entry the callee uses (liveness
    over its own code; calls inside count with their inputs)"""
    key = (seg, off) if not ret_live else (seg, off, 'ret')
    if key in _INPUTS:
        return _INPUTS[key]
    if not ret_live and ADDR2NAME.get((seg, off)) in STACK_ONLY:
        _INPUTS[(seg, off)] = set()
        return set()
    _INPUTS[key] = set()  # recursion: assume nothing
    load_asm()
    code, nxt = ASM.get(seg, {}), NEXT.get(seg, {})
    succ, ud, todo, seen, insn = {}, {}, [off], set(), {}
    while todo:
        a = todo.pop()
        if a in seen or a not in code:
            continue
        seen.add(a)
        i = make_ins(a, *code[a])
        o = i['op']
        ss = []
        if o in ('ret', 'retf', 'iret'):
            pass
        elif o == 'jmp':
            if i['ops'] and i['ops'][0][0] == 'l':
                ss = [i['ops'][0][1]]
            elif i['ops'] and i['ops'][0][0] == 'n':
                try:
                    ts, to = target_of(i['ops'][0][1], seg)
                    if ts == seg:
                        ss = [to]
                except Unsupported:
                    pass
        else:
            if (o in JCC or o in ('loop', 'loope', 'loopne', 'jcxz')) and i['ops'][0][0] == 'l':
                ss.append(i['ops'][0][1])
            if nxt.get(a) is not None:
                ss.append(nxt[a])
        succ[a] = [x for x in ss if x in code]
        todo += succ[a]
        insn[a] = i
    # registers popped somewhere in the callee: their pushes save them
    SAVED[seg] = {i['ops'][0][1] for i in insn.values() if i['op'] == 'pop' and i['ops'][0][0] == 'r'}
    for a, i in insn.items():
        ud[a] = ins_ud(i, seg)
    SAVED[seg] = ()
    npred, preds = {}, {}
    for a in seen:
        for x in succ[a]:
            npred[x] = npred.get(x, 0) + 1
            preds[x] = a
    preds = {x: p for x, p in preds.items() if npred[x] == 1 and nxt.get(p) == x}
    for a, i in insn.items():
        if i['op'] == 'int' and i['ops'] and i['ops'][0][0] == 'i':
            fn = int_function(seg, insn, preds, a)
            r = INT_READS.get((i['ops'][0][1], fn))
            if r is not None:
                ud[a] = (set(r) | {'al', 'ah'}, ud[a][1])
    live = {a: frozenset() for a in seen}
    changed = True
    while changed:
        changed = False
        for a in sorted(seen, reverse=True):
            out = set(ret_live) if insn[a]['op'] in ('ret', 'retf') else set()
            for x in succ[a]:
                out |= live[x]
            use, d = ud[a]
            if 'XCHG' in d:  # values swap between the operands
                x, y = units(insn[a]['ops'][0]), units(insn[a]['ops'][1])
                xs, ys = sorted(x), sorted(y)
                new = set(out - x - y) | use
                for ux, uy in zip(xs, ys):
                    if ux in out:
                        new.add(uy)
                    if uy in out:
                        new.add(ux)
                new = frozenset(new)
            else:
                new = frozenset((out - d) | use)
            if new != live[a]:
                live[a] = new
                changed = True
    res = {UNIT2REG[u] for u in live.get(off, ()) if u in UNIT2REG}
    _INPUTS[key] = res
    return res


_PIN = {}

# registers a software interrupt reads, by (number, function); AH/AL (AX)
# always count. Functions not in the table read everything.
_B, _C, _D = {'bl', 'bh'}, {'cl', 'ch'}, {'dl', 'dh'}
INT_READS = {
    (0x10, 0x12): _B | _C, (0x10, 0x4F): _B | _C | _D | {'di', 'es'},  # VESA
    (0x21, 0x09): _D, (0x21, 0x25): _D, (0x21, 0x2C): set(), (0x21, 0x35): set(),
    (0x21, 0x3D): _D, (0x21, 0x3E): _B, (0x21, 0x3F): _B | _C | _D,
    (0x21, 0x42): _B | _C | _D, (0x21, 0x4C): set(),
    (0x2F, 0xFB): _B,
    (0x31, 0x0002): _B, (0x31, 0x0201): _B | _C | _D, (0x31, 0x0203): _B | _C | _D,
    (0x31, 0x0205): _B | _C | _D, (0x31, 0x0300): _B | _C | {'di', 'es'},
    (0x31, 0x0303): {'si', 'di', 'es'}, (0x31, 0x0400): set(),
    (0x33, 0x0000): set(),
}


def int_function(seg, insn, preds, a):
    """AH (AX for int 31h/33h) set by a constant straight before the int at a"""
    n = insn[a]['ops'][0][1]
    x = a
    for _ in range(12):
        p = preds.get(x)
        if p is None:
            return None
        i = insn[p]
        o, ops = i['op'], i['ops']
        zero = o in ('xor', 'sub') and len(ops) == 2 and ops[0] == ops[1] and ops[0] in (('r', 'ax'), ('r8', 'ah'))
        if zero or (o == 'mov' and ops[0] in (('r', 'ax'), ('r8', 'ah')) and ops[1][0] == 'i'):
            v = 0 if zero else ops[1][1] & 0xFFFF
            if ops[0] == ('r', 'ax'):
                return v if n in (0x31, 0x33) else v >> 8
            return None if n in (0x31, 0x33) else v
        if o in ('call', 'callf', 'int', 'jmp') or o.startswith('rep') or \
                ins_ud(i, seg)[1] & {'al', 'ah', 'XCHG'}:
            return None
        x = p
    return None


def ends_program(seg, i):
    """a jump or call into the runtime error exit or Halt"""
    if i['op'] not in ('jmp', 'call', 'callf') or not i['ops']:
        return False
    x = i['ops'][0]
    if x[0] == 'l':
        return (seg, x[1]) in JUMP_OUT
    if x[0] == 'n':
        if x[1] in NORETURN:
            return True
        try:
            return target_of(x[1], seg) in JUMP_OUT
        except Unsupported:
            return False
    return False


def pass_inputs(seg, off, ret_live):
    """registers (ax..di, es, fs, gs) whose value at entry can matter when
    the units ret_live are read after the callee returns: used for side
    effects or flowing into ret_live. Unlike callee_inputs it never assumes
    that a call or interrupt inside overwrites a register (it may pass it
    through), follows tail jumps and takes everything for what it cannot
    follow, so it is safe for dropping register loads before callRegs."""
    ret_live = frozenset(ret_live)
    key = (seg, off, ret_live)
    if key in _PIN:
        return _PIN[key]
    _PIN[key] = frozenset(ALLUNITS)  # recursion: everything
    load_asm()
    code, nxt = ASM.get(seg, {}), NEXT.get(seg, {})
    if off not in code:
        return _PIN[key]
    succ, todo, seen, insn = {}, [off], set(), {}
    while todo:
        a = todo.pop()
        if a in seen or a not in code:
            continue
        seen.add(a)
        i = make_ins(a, *code[a])
        insn[a] = i
        o, ss = i['op'], []
        if o in ('ret', 'retf', 'iret'):
            pass
        elif o == 'jmp':
            if i['ops'] and i['ops'][0][0] == 'l':
                ss = [i['ops'][0][1]]
        else:
            if (o in JCC or o in ('loop', 'loope', 'loopne', 'jcxz')) and i['ops'][0][0] == 'l':
                ss.append(i['ops'][0][1])
            if nxt.get(a) is not None and o not in ('call', 'callf') or \
                    (o in ('call', 'callf') and nxt.get(a) is not None):
                ss.append(nxt[a])
        succ[a] = [x for x in ss if x in code]
        todo += succ[a]
    ALL = frozenset(ALLUNITS)
    preds, npred = {}, {}
    for a in seen:
        for x in succ[a]:
            npred[x] = npred.get(x, 0) + 1
            preds[x] = a
    preds = {x: p for x, p in preds.items() if npred[x] == 1 and nxt.get(p) == x}
    live = {a: frozenset() for a in seen}
    changed = True
    while changed:
        changed = False
        for a in sorted(seen, reverse=True):
            i = insn[a]
            o, ops = i['op'], i['ops']
            out = set()
            for x in succ[a]:
                out |= live[x]
            if o in ('ret', 'retf'):
                new = frozenset(ret_live)
            elif o == 'iret':
                new = ALL
            elif ends_program(seg, i):
                new = frozenset()  # runtime error: nothing is read afterwards
            elif o == 'jmp':
                if ops and ops[0][0] == 'l':
                    new = frozenset(out)
                elif ops and ops[0][0] == 'n':
                    try:
                        ts, to = target_of(ops[0][1], seg)
                        new = pass_inputs(ts, to, ret_live) | ret_live
                    except Unsupported:
                        new = ALL
                else:
                    new = ALL
            elif o in ('call', 'callf') and ops and ops[0][0] == 'n' and ops[0][1] in IMPORT_POP \
                    and ops[0][1] not in IMPORT_REGS:
                new = frozenset(out)  # KERNEL/RTM import: stack arguments only
            elif o in ('call', 'callf'):
                if ops and ops[0][0] in ('n', 'l'):
                    try:
                        ts, to = (seg, ops[0][1]) if ops[0][0] == 'l' else target_of(ops[0][1], seg)
                        new = frozenset(out) | pass_inputs(ts, to, frozenset(out))
                    except Unsupported:
                        new = ALL
                else:
                    new = ALL
            elif o == 'int' and ops and ops[0][0] == 'i':
                fn = int_function(seg, insn, preds, a)
                reads = INT_READS.get((ops[0][1], fn))
                new = ALL if reads is None else frozenset(out | reads | {'al', 'ah'})
            elif o in ('int', 'lcall') or o.startswith('lcall'):
                new = ALL
            else:
                use, d = ins_ud(i, seg)
                if o.startswith('rep'):  # nothing is written when cx = 0
                    new = frozenset(out | use)
                elif 'XCHG' in d:
                    new = frozenset(out) | units(ops[0]) | units(ops[1])
                else:
                    new = frozenset((out - d) | use)
            if new != live[a]:
                live[a] = new
                changed = True
    res = frozenset(live.get(off, ALL))
    _PIN[key] = res
    return res


def entry_ds_free(seg, off):
    """the procedure sets DS itself before it uses it (straight-line code
    from its entry)"""
    try:
        ins = disasm(seg, off)
    except Unsupported:
        return False
    for i in ins:
        o, ops = i['op'], i['ops']
        if (o in ('mov', 'pop') and ops and ops[0] == ('r', 'ds')) or o == 'lds':
            return not any(x[0] == 'm' and x[2] is None and 'bp' not in x[3] for x in ops[1:])
        if o in JCC or o in ('jmp', 'call', 'callf', 'int', 'ret', 'retf', 'loop', 'jcxz') or o[:4] in ('movs', 'lods', 'cmps') \
                or 'movs' in o or 'lods' in o or 'cmps' in o:
            return False
        if o == 'push' and ops == [('r', 'ds')]:
            continue
        if any(x[0] == 'm' and x[2] is None and 'bp' not in x[3] for x in ops):
            return False
        if any(x == ('r', 'ds') for x in ops):
            return False
    return False


_SITES = {}


def call_sites(seg, off):
    """(segment, return address) of every call of seg:off in HW.EXE"""
    if not _SITES:
        load_asm()
        _SITES[None] = []
        for sg, code in ASM.items():
            nxt = NEXT.get(sg, {})
            for a, (o, args, _) in code.items():
                if o not in ('call', 'callf'):
                    continue
                t = args.strip()
                try:
                    if t.startswith('loc_'):
                        tgt = (sg, int(t.split('_')[-1], 16) & 0xFFFF)
                    else:
                        tgt = target_of(t, sg)
                except (Unsupported, ValueError):
                    continue
                if nxt.get(a) is not None:
                    _SITES.setdefault(tgt, []).append((sg, nxt[a]))
    return _SITES.get((seg, off), [])


_OWNER = []


def owner_of(seg, a):
    """the catalogued procedure containing seg:a (the closest entry below)"""
    import bisect
    if not _OWNER:
        _OWNER.extend(sorted(FUNCS.values()))
    i = bisect.bisect_right(_OWNER, (seg, a)) - 1
    return _OWNER[i] if i >= 0 and _OWNER[i][0] == seg else None


_FBUSY = set()


def flags_read_after(seg, a, hops=3):
    """the caller tests the flags the callee left (CF/ZF results)"""
    load_asm()
    code, nxt = ASM.get(seg, {}), NEXT.get(seg, {})
    cf_only = False  # after inc/dec only CF still comes from the callee
    while a is not None and a in code:
        o, args, _ = code[a]
        if cf_only and o in FLAGS_OF:
            if 'C' in FLAGS_OF[o]:
                return True
            a = nxt.get(a)
            continue
        if o in FLAG_READERS or o in JCC or o in ('pushf', 'lahf', 'cmc', 'salc'):
            return True
        if o in ('ret', 'retf') and not cf_only:
            # a stub 'call helper; ret': the flags go on to its callers
            ow = owner_of(seg, a)
            if ow is None or ow in _FBUSY:
                return False
            _FBUSY.add(ow)
            try:
                return flags_result(*ow)
            finally:
                _FBUSY.discard(ow)
        if o in FLAG_WRITERS - FLAG_READERS - {'inc', 'dec'} or o in ('ret', 'retf', 'iret', 'popf'):
            return False
        if o in ('inc', 'dec'):
            cf_only = True
        if o == 'jmp':
            if hops == 0 or not args.startswith('loc_'):
                return False
            hops -= 1
            a = int(args.split('_')[-1], 16) & 0xFFFF
            continue
        a = nxt.get(a)
    return False


def flags_result(seg, off):
    return any(flags_read_after(sg, ra) for sg, ra in call_sites(seg, off))


FLAGS_OF = {'jb': 'C', 'jae': 'C', 'adc': 'C', 'sbb': 'C', 'rcl': 'C', 'rcr': 'C', 'je': 'Z', 'jne': 'Z',
            'js': 'S', 'jns': 'S', 'jbe': 'CZ', 'ja': 'CZ', 'jl': 'SO', 'jge': 'SO', 'jle': 'SOZ', 'jg': 'SOZ',
            'cmc': 'C', 'loope': 'Z', 'loopne': 'Z'}


def flags_needed(seg, off):
    """the flags (C, Z, S, O) callers test after a call; None if a caller
    uses them in another way"""
    need = set()
    load_asm()
    for sg, a in call_sites(seg, off):
        code, nxt = ASM.get(sg, {}), NEXT.get(sg, {})
        hops = 3
        only = set('CZSO')
        while a is not None and a in code:
            o, args, _ = code[a]
            if o in ('inc', 'dec'):
                only &= {'C'}
                a = nxt.get(a)
                continue
            if o in FLAGS_OF:
                need |= set(FLAGS_OF[o]) & only
                if o in ('adc', 'sbb', 'rcl', 'rcr'):
                    break
                a = nxt.get(a)
                continue
            if o in FLAG_READERS or o in JCC or o in ('pushf', 'lahf', 'cmc', 'salc', 'jo', 'jno', 'jp', 'jnp'):
                return None
            if o in ('ret', 'retf'):
                ow = owner_of(sg, a)
                if ow is not None and ow not in _FBUSY:
                    _FBUSY.add(ow)
                    try:
                        sub = flags_needed(*ow) if flags_result(*ow) else set()
                    finally:
                        _FBUSY.discard(ow)
                    if sub is None:
                        return None
                    need |= sub & only
                break
            if o in FLAG_WRITERS - FLAG_READERS - {'inc', 'dec'} or o in ('iret', 'popf'):
                break
            if o == 'jmp':
                if hops == 0 or not args.startswith('loc_'):
                    break
                hops -= 1
                a = int(args.split('_')[-1], 16) & 0xFFFF
                continue
            a = nxt.get(a)
    return need


def results_needed(seg, off):
    """registers a caller reads after a call of seg:off before it sets them
    (assembler helpers return values in any register)"""
    key = (seg, off)
    if key in _RN:
        return _RN[key]
    _RN[key] = set(REGVARS)  # a cycle: everything
    need = set()
    for sg, ra in call_sites(seg, off):
        # registers still unchanged at the caller's own return are its
        # results as well (assembler stubs: call helper; retf): what the
        # caller's callers need
        ow = owner_of(sg, ra) if RECURSIVE_RESULTS else None
        if ow is None:
            ret = ALLUNITS
        else:
            ret = set()
            for r in results_needed(*ow):
                ret |= set(HALVES.get(r, (r,)))
            ret = frozenset(ret | {u for u in ALLUNITS if u not in UNIT2REG})
        need |= callee_inputs(sg, ra, ret)
    _RN[key] = need
    return need


_RN = {}
RECURSIVE_RESULTS = not os.environ.get('DECOMP_FLAT_RESULTS')
MIXED_LOCALS = not os.environ.get('DECOMP_NO_MIXED_LOCALS')
SHORT_CIRCUIT = not os.environ.get('DECOMP_NO_SHORT_CIRCUIT')


def target_of(name, seg):
    m = re.match(r'(?:sub|loc)_(\d+)_([0-9A-F]+)$', name)
    if m:
        return int(m.group(1)), int(m.group(2), 16) & 0xFFFF
    if name in FUNCS:
        return FUNCS[name]
    raise Unsupported('call target ' + name)


# ---------------------------------------------------------------- expressions
# ('c', v)  ('v', name)  ('arg', bp, size)  ('m', size, seg, off)  ('op', o, a, b, size)
# ('un', o, a, size)  ('sel', 'DG'|'CS')  ('raw', text, size)  ('cpu', reg)
# ('rel', rel, a, b, size)  ('lnot', x)

MASK = {8: 0xFF, 16: 0xFFFF, 32: 0xFFFFFFFF}
VARSIZE = {}  # variable name -> 8/16/32 (default 16)


def C(v):
    return ('c', v)


def op(o, a, b, size=16):
    return simplify(('op', o, a, b, size))


def bits(e):
    k = e[0]
    if k == 'c':
        return e[1] & 0xFFFFFFFF
    if k == 'v':
        return MASK[VARSIZE.get(e[1], 16)]
    if k in ('arg', 'm'):
        return MASK[e[2] if k == 'arg' else e[1]]
    if k in ('rel', 'lnot'):
        return 1
    if k == 'op':
        o, a, b, size = e[1:]
        if o == '&':
            return bits(a) & bits(b)
        if o in ('|', '^'):
            return bits(a) | bits(b)
        if o == '>>' and b[0] == 'c':
            return bits(a) >> b[1]
        if o == '<<' and b[0] == 'c':
            return (bits(a) << b[1]) & MASK[size]
        if o == '+':
            x = bits(a) + bits(b)
            return min(MASK[size], (1 << x.bit_length()) - 1)
        return MASK[size]
    if k == 'un':
        return MASK[e[3]]
    if k == 'raw':
        return MASK[e[2]]
    return 0xFFFF


def and_mask(e, k):
    """e & k, simplified"""
    b = bits(e)
    if b & ~k == 0:
        return e
    if b & k == 0:
        return C(0)
    if e[0] == 'op' and e[1] in ('|', '^'):
        return op(e[1], and_mask(e[2], k), and_mask(e[3], k), e[4])
    if e[0] == 'op' and e[1] == '&' and e[3][0] == 'c':
        return and_mask(e[2], k & e[3][1])
    if e[0] == 'op' and e[1] in ('+', '-', '*') and k == 0xFF and e[4] == 16:
        return ('op', e[1], e[2], e[3], 8)  # low byte of a sum: the 8-bit sum
    return ('op', '&', e, C(k), 16)


def simplify(e):
    if e[0] != 'op':
        return e
    o, a, b, size = e[1:]
    m = MASK[size]
    if a[0] == 'c' and b[0] == 'c':
        x, y = a[1], b[1]
        v = {'+': lambda: x + y, '-': lambda: x - y, '*': lambda: x * y, '&': lambda: x & y,
             '|': lambda: x | y, '^': lambda: x ^ y, '<<': lambda: x << y, '>>': lambda: (x & m) >> y}.get(o)
        if v:
            return C(v() & m)
    if o == '&':
        if a[0] == 'c':
            a, b = b, a
        if b[0] == 'c':
            return and_mask(a, b[1] & m)
    if o in ('|', '^', '+') and a[0] == 'c' and a[1] == 0:
        return b
    if o in ('|', '^', '+', '-', '<<', '>>') and b[0] == 'c' and b[1] & m == 0:
        return a
    if o == '-' and b[0] == 'c' and a[0] == 'op' and a[1] in ('+', '-') and a[3][0] == 'c' and a[4] == size:
        d = (a[3][1] if a[1] == '+' else -a[3][1]) - b[1]
        return simplify(('op', '+' if d >= 0 else '-', a[2], C(abs(d)), size))
    if o == '+' and b[0] == 'c' and a[0] == 'op' and a[1] in ('+', '-') and a[3][0] == 'c' and a[4] == size:
        d = (a[3][1] if a[1] == '+' else -a[3][1]) + b[1]
        return simplify(('op', '+' if d >= 0 else '-', a[2], C(abs(d)), size))
    if o == '+' and b[0] == 'c' and b[1] & m > m // 2 and size == 16:
        return ('op', '-', a, C((-b[1]) & m), size)
    if o == '*' and b[0] == 'c' and b[1] == 1:
        return a
    if o == '>>' and b[0] == 'c' and a[0] == 'op' and a[1] == '<<' and a[3] == b and size == 16:
        return and_mask(a[2], 0xFFFF >> b[1])
    if o == '|' and a == b:
        return a
    return ('op', o, a, b, size)


def subst(e, var, val):
    if e[0] == 'v':
        return val if e[1] == var else e
    if e[0] == 'm':
        return ('m', e[1], subst(e[2], var, val) if isinstance(e[2], tuple) else e[2], subst(e[3], var, val))
    if e[0] == 'op':
        return simplify(('op', e[1], subst(e[2], var, val), subst(e[3], var, val), e[4]))
    if e[0] == 'un':
        return ('un', e[1], subst(e[2], var, val), e[3])
    if e[0] == 'rel':
        return ('rel', e[1], simplify(subst(e[2], var, val)), simplify(subst(e[3], var, val)), e[4])
    if e[0] == 'lnot':
        return ('lnot', subst(e[1], var, val))
    return e


def evars(e, acc=None):
    acc = set() if acc is None else acc
    k = e[0]
    if k == 'v':
        acc.add(e[1])
    elif k == 'm':
        if isinstance(e[2], tuple):
            evars(e[2], acc)
        evars(e[3], acc)
    elif k == 'op':
        evars(e[2], acc)
        evars(e[3], acc)
    elif k == 'un':
        evars(e[2], acc)
    elif k == 'rel':
        evars(e[2], acc)
        evars(e[3], acc)
    elif k == 'lnot':
        evars(e[1], acc)
    return acc


def reads_mem(e):
    k = e[0]
    if k in ('m', 'cpu', 'raw'):
        return True
    if k == 'op':
        return reads_mem(e[2]) or reads_mem(e[3])
    if k in ('un',):
        return reads_mem(e[2])
    if k == 'rel':
        return reads_mem(e[2]) or reads_mem(e[3])
    if k == 'lnot':
        return reads_mem(e[1])
    return False


def size_of(e):
    k = e[0]
    if k == 'c':
        return 16
    if k == 'v':
        return VARSIZE.get(e[1], 16)
    if k == 'arg':
        return e[2]
    if k == 'm':
        return e[1]
    if k == 'op':
        return e[4]
    if k == 'un':
        return e[3]
    if k == 'raw':
        return e[2]
    return 16


def hexs(v):
    return '%d' % v if 0 <= v < 10 else '0x%X' % v


GLOBALS = gen_globals.load()
import gen_flags  # noqa: E402
FLAG_NAMES = {off: name for off, name, _ in gen_flags.load()}


def load_catalogue():
    """(seg, off) -> name from docs/functions.tsv, the names printed for
    functions that the disassembly only knows as sub_SEG_OFF"""
    names = {}
    for line in open(os.path.join(HERE, '..', 'docs', 'functions.tsv'), encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        if len(f) >= 2 and ':' in f[0] and not f[0].startswith('#'):
            sg, of = f[0].split(':')
            names[(int(sg), int(of, 16))] = f[1]
    return names


CATALOGUE = load_catalogue()


def shown_name(seg, off, name):
    if re.match(r'sub_\d+_[0-9A-F]+$', name):
        return CATALOGUE.get((seg, off), name)
    return name


# object records (0x377 bytes, src/native/game.h): the globals that are
# object arrays or single object slots, and the named fields
OBJ_SIZE = 0x377
OBJ_BASES = {'g_objects', 'g_heroSprites', 'g_verbIconSet', 'g_invBarSet', 'g_uiObjects', 'g_hero', 'g_cursorObj', 'g_labelObj', 'g_tempObj'}
OBJ_FIELDS = [(0x000, 1, 'ACTIVE'), (0x001, 1, 'CHANGED'), (0x002, 1, 'LAYER'), (0x003, 1, 'MODE'),
              (0x008, 4, 'POS'), (0x00C, 0x220, 'FRAMES'), (0x230, 2, 'HOTSPOT_ID'), (0x340, 1, 'FRAME'),
              (0x341, 1, 'NUM_FRAMES'), (0x342, 1, 'DEPTH'), (0x343, 2, 'WIDTH'), (0x345, 1, 'HEIGHT'),
              (0x346, 2, 'X'), (0x348, 2, 'Y'), (0x34A, 4, 'ORIGIN'), (0x34E, 2, 'PERIOD'),
              (0x350, 2, 'CHANCE'), (0x352, 1, 'RUNNING'), (0x353, 1, 'EXTRA'), (0x354, 4, 'SOUNDS'),
              (0x358, 4, 'SOUND_FRAMES'), (0x35C, 1, 'MASKED'), (0x35D, 2, 'CLIP_LEFT'), (0x35F, 2, 'CLIP_RIGHT'),
              (0x361, 2, 'HSTEP'), (0x363, 2, 'VSTEP'), (0x365, 1, 'HDROP'), (0x366, 1, 'VDROP'),
              (0x367, 1, 'SEQ_POS'), (0x376, 1, 'SEQ_TABLE')]
OBJ_NAMES = not os.environ.get('DECOMP_NO_OBJ_FIELDS')


def obj_field(name, d):
    """'g_objects + 2 * obj::SIZE + obj::X' for offset d into an object array"""
    k, f = divmod(d, OBJ_SIZE)
    parts = [name]
    if k:
        parts.append('obj::SIZE' if k == 1 else '%d * obj::SIZE' % k)
    for fo, n, fname in OBJ_FIELDS:
        if fo <= f < fo + n and (fo or k == 0 or f):
            if fo or f:
                parts.append('obj::' + fname)
            if f - fo:
                parts.append(hexs(f - fo))
            return ' + '.join(parts)
    if f:
        parts.append(hexs(f))
    return ' + '.join(parts)


# element sizes of record arrays indexed from 1: an indexed access's base up
# to one element below the array is element 0 plus a field
RECORD_SIZE = {'g_dlgActors': 0x72, 'g_randomSeqs': 0x50, 'g_animBuffers': 0x54, 'g_shadeZones': 9}


import gen_items  # noqa: E402
ITEM_NAMES = {off: name for off, name, _ in gen_items.load()}
ITEM_SIZE = 0x29
ITEM_FIELDS = [(0x00, 0x16, 'NAME'), (0x16, 5, 'VERBS'), (0x1B, 5, 'VERB_ARGS')]


def item_field(d):
    """'itemOff(item::X) + item::VERBS + 1' for offset d into g_itemNames
    (the item records from id 1; itemOff(id) = g_items + id * item::SIZE)"""
    k, f = divmod(d, ITEM_SIZE)
    iid = k + 1
    parts = ['itemOff(%s)' % ('item::NONE' if iid == 1 else 'item::' + ITEM_NAMES[iid] if iid in ITEM_NAMES else hexs(iid))]
    for fo, n, fname in ITEM_FIELDS:
        if fo <= f < fo + n:
            if fo:
                parts.append('item::' + fname)
            if f - fo:
                parts.append(hexs(f - fo))
            return ' + '.join(parts)
    parts.append(hexs(f))
    return ' + '.join(parts)


def gname(v, indexed=False):
    """a DS offset as a named global (+/- a constant), or None; indexed: the
    base of an indexed access, which just below an array is element 0 of a
    Pascal array indexed from 1 even inside the array before it"""
    v &= 0xFFFF
    best = None
    for off, name, size in GLOBALS:
        if off <= v < off + max(size, 2) and (best is None or off > best[0]):
            best = (off, name)
    if indexed and (best is None or v != best[0]):
        for off, name, size in GLOBALS:
            if size and 0 < off - v <= max(8, RECORD_SIZE.get(name, 0)):
                return '%s - %s' % (name, hexs(off - v))
    if best is not None and OBJ_NAMES and best[1] in OBJ_BASES and v != best[0]:
        return obj_field(best[1], v - best[0])
    if best is not None and best[1] == 'g_itemNames' and OBJ_NAMES and not indexed:
        return item_field(v - best[0])
    if best is not None and best[1] == 'g_flags' and v - best[0] in FLAG_NAMES:
        return 'g_flags + flag::' + FLAG_NAMES[v - best[0]]
    if best is None:
        # element 0 of an array indexed from 1 (Pascal), or a base just below
        for off, name, size in GLOBALS:
            if size and 0 < off - v <= 4:
                return '%s - %s' % (name, hexs(off - v))
        return None
    return best[1] if v == best[0] else '%s + %s' % (best[1], hexs(v - best[0]))


class Render:
    def __init__(self, seg):
        self.seg = seg

    def sel(self, s):
        return {'DG': 'c.m.segSel[26]', 'SS': 'c.cpu.s[S_SS].sel', 'CS': 'c.m.segSel[SEG]'}[s]

    def goff(self, off):
        """an offset in the data segment, with the global's name"""
        if off[0] == 'c':
            return gname(off[1]) or hexs(off[1])
        if off[0] == 'op' and off[1] in ('+', '-') and off[3][0] == 'c' and off[4] == 16:
            n = gname(off[3][1] if off[1] == '+' else -off[3][1], indexed=True)
            if n:
                return '%s + %s' % (self.e(off[2]), n)
        return self.sink(off)

    def mem(self, e):
        _, size, seg, off = e
        if seg == 'DG':
            return 'c.%s(%s)' % ({8: 'g8', 16: 'g16', 32: 'g32'}[size], self.goff(off))
        base, k = off, 0
        if off[0] == 'op' and off[1] in ('+', '-') and off[3][0] == 'c':
            base, k = off[2], off[3][1] if off[1] == '+' else -off[3][1]
        f = {8: 'rb', 16: 'rw', 32: 'rd'}[size]
        if seg == ('sel', 'SS'):
            if k:
                return 'c.%s(c.ss(%s), %s)' % (f, self.sink(base), ('-' + hexs(-k)) if k < 0 else hexs(k))
            return 'c.%s(c.ss(%s))' % (f, self.sink(base))
        segt = self.e(seg) if isinstance(seg, tuple) else seg
        if k:
            return 'c.%s(P(%s, %s), %s)' % (f, segt, self.sink(base), ('-' + hexs(-k)) if k < 0 else hexs(k))
        return 'c.%s(P(%s, %s))' % (f, segt, self.sink(base))

    def sink(self, e):
        """an expression whose value is truncated to 16 bits by its consumer"""
        if e[0] == 'op' and e[1] in ('+', '-', '<<') and e[4] == 16:
            return '%s %s %s' % (self.e(e[2]), e[1], self.e(e[3], strong=True))
        return self.e(e, top=True)

    def e(self, e, top=False, strong=False):
        k = e[0]
        if k == 'c':
            return hexs(e[1])
        if k == 'v':
            return e[1]
        if k == 'arg':
            return 'c.arg%s(%d)' % ('B' if e[2] == 8 else 'W', e[1])
        if k == 'm':
            return self.mem(e)
        if k == 'sel':
            return self.sel(e[1])
        if k == 'cpu':
            return '(uint16_t)c.cpu.r[R_%s]' % e[1].upper()
        if k == 'raw':
            return e[1]
        if k == 'un':
            t = {8: 'uint8_t', 16: 'uint16_t'}[e[3]]
            return '(%s)%s%s' % (t, e[1], self.e(e[2], strong=True))
        if k == 'op':
            o, a, b, size = e[1:]
            t = {8: 'uint8_t', 16: 'uint16_t', 32: 'uint32_t'}[size]
            if o == '*':
                s = '(unsigned)%s * %s' % (self.e(a, strong=True), self.e(b, strong=True))
            else:
                s = '%s %s %s' % (self.e(a, strong=o not in ('+', '|', '&', '^')),
                                  o, self.e(b, strong=True))
            if o in ('+', '-', '*', '<<') or (size == 8 and bits(e) > 0xFF):
                return '(%s)(%s)' % (t, s)
            return s if top else '(%s)' % s
        if k == 'rel':
            return self.cond(e, top)
        if k == 'lnot':
            return '!' + self.e(e[1], strong=True)
        raise Unsupported('render ' + str(e))

    def cond(self, e, top=False):
        if e[0] in ('lor', 'land'):
            # '&&' inside '||' in parentheses (and for the reader)
            parts = [self.cond(x, top=x[0] == 'rel') if x[0] != e[0] else self.cond(x, top=True)
                     for x in e[1]]
            parts = ['(%s)' % q if x[0] in ('lor', 'land') and x[0] != e[0] else q for q, x in zip(parts, e[1])]
            s = (' || ' if e[0] == 'lor' else ' && ').join(parts)
            return s if top else '(%s)' % s
        _, rel, a, b, size = e
        if rel in ('neg', 'pos'):
            t = 'int8_t' if size == 8 else 'int16_t'
            s = '(%s)%s %s 0' % (t, self.e(a, strong=True), '<' if rel == 'neg' else '>=')
        elif rel.startswith('s'):
            t = 'int8_t' if size == 8 else 'int16_t'
            bb = b[1] - (MASK[size] + 1) if b[0] == 'c' and b[1] > MASK[size] // 2 else None
            s = '(%s)%s %s %s' % (t, self.e(a, strong=True), rel[1:],
                                  str(bb) if bb is not None else (hexs(b[1]) if b[0] == 'c' else '(%s)%s' % (t, self.e(b, strong=True))))
        elif b == C(0) and rel == '!=':
            s = self.e(a, top=top)
            return s
        elif b == C(0) and rel == '==':
            s = '!' + self.e(a, strong=True)
            return s
        elif b == C(0) and rel in ('<', '>='):
            # unsigned: never below zero (cmp x, 0; jb)
            return 'false' if rel == '<' else 'true'
        else:
            s = '%s %s %s' % (self.e(a, strong=True), rel, self.e(b, strong=True))
        return s if top else '(%s)' % s


def negate(c):
    if c[0] in ('lor', 'land'):
        return ('land' if c[0] == 'lor' else 'lor', tuple(negate(x) for x in c[1]))
    if c[0] == 'rel':
        return ('rel', NEGREL[c[1]], c[2], c[3], c[4])
    if c[0] == 'lnot':
        return c[1]
    return ('lnot', c)


# ---------------------------------------------------------------- statements
# ('set', var, e)  ('st', size, seg, off, e)  ('setarg', bp, size, e)
# ('call', far, seg, off, name, [args], regs)   regs: register convention
# ('out', port, val, size)   ('raw', text, uses, defs, mem)

# imports native code can call (Ctx::callImport): argument bytes
IMPORT_POP = {'KERNEL.15': 6, 'KERNEL.17': 2, 'KERNEL.18': 2, 'KERNEL.19': 2, 'KERNEL.21': 2, 'KERNEL.184': 4,
              'KERNEL.185': 2, 'KERNEL.91': 0, 'RTM.5': 14, 'RTM.6': 2, 'RTM.21': 4, 'RTM.35': 8, 'RTM.36': 2}
IMPORT_REGS = {'KERNEL.91'}  # InitTask: results in all registers

REGVARS = ('ax', 'bx', 'cx', 'dx', 'si', 'di', 'es', 'fs', 'gs')
PRECISE_CALLS = os.environ.get('DECOMP_COARSE_CALLS') is None


def st_uses(s):
    k = s[0]
    if k == 'set':
        return evars(s[2])
    if k == 'st':
        u = evars(s[3]) | evars(s[4])
        if isinstance(s[2], tuple):
            evars(s[2], u)
        return u
    if k == 'setarg':
        return evars(s[3])
    if k == 'call':
        u = set()
        for a in s[5]:
            evars(a, u)
        if s[6]:
            u |= set(REGVARS)
        return u
    if k == 'out':
        return evars(s[1]) | evars(s[2])
    if k == 'raw':
        return set(s[2])
    return set()


def st_defs(s):
    k = s[0]
    if k == 'set':
        return {s[1]}
    if k == 'call':
        return set(REGVARS) if s[6] else {'ax', 'dx', 'bx', 'cx', 'si', 'di', 'es'}
    if k == 'raw':
        return set(s[3])
    return set()


def st_writes_mem(s):
    return s[0] in ('st', 'setarg', 'call', 'out') or (s[0] == 'raw' and s[4]) or \
        (s[0] == 'set' and s[2][0] in ('cpu', 'raw'))


# ---------------------------------------------------------------- lifting

class Block:
    def __init__(self, start):
        self.start = start      # instruction index
        self.ins = []
        self.succ = []          # block indices
        self.pred = []
        self.stmts = []
        self.term = None        # ('ret',) ('jmp', b) ('cond', expr, tb, fb)
        self.depth = None       # symbolic stack depth at entry
        self.ds = None          # DS at entry ('sel','DG') or ('v','ds')


class Func:
    def __init__(self, seg, off, name, ret=None):
        self.seg, self.off, self.name = seg, off, name
        ins = disasm(seg, off)
        # code below the entry (a shared exit the function jumps back to)
        # goes behind it: the entry has to be the first block
        self.ins = [i for i in ins if i['a'] >= off] + [i for i in ins if i['a'] < off]
        self.ret = ret
        self.ntemp = 0
        self.locals = {}       # bp offset -> size (C++ variables)
        self.frame = None      # frame size if the locals live in guest memory
        self.far = True
        self.pop = 0
        self.uses_regs_call = False
        self.strings = {}
        self.ds_calls = set()
        self.exit_jump = None  # interrupt handler: offset of its epilogue
        self.bp_gpr = False    # BP used as an ordinary register
        self.has_std = any(i['op'] == 'std' for i in self.ins)
        self.analyse_frame()
        self.build_blocks()
        self.lift()

    # -- frame: C++ locals or guest memory
    def analyse_frame(self):
        size, acc = 0, {}
        for k, i in enumerate(self.ins):
            o, ops = i['op'], i['ops']
            if o == 'enter':
                size = ops[0][1] & 0xFFFF
            elif o == 'sub' and ops and ops[0] == ('r', 'sp'):
                size = ops[1][1] & 0xFFFF
            elif o in ('retf', 'ret'):
                self.far = o == 'retf'
                self.pop = ops[0][1] if ops else 0
        if not any(i['op'] in ('retf', 'ret') for i in self.ins):
            rk = ret_kind(self.seg, self.off)
            if rk is not None:
                self.far, self.pop = rk
        ins0 = [i['txt'].split(';')[0].strip() for i in self.ins[:3]]
        # Borland far frame marker: inc bp; push bp; mov bp, sp ... pop bp; dec bp
        self.farmark = ins0 == ['inc bp', 'push bp', 'mov bp, sp']
        own = any(i['op'] == 'enter' for i in self.ins) or ins0[:2] == ['push bp', 'mov bp, sp'] or \
            self.farmark or \
            (any(i['op'] == 'mov' and i['ops'] == [('r', 'bp'), ('r', 'sp')] for i in self.ins) and
             not any(i['op'] in ('mov', 'xchg') and i['ops'] and i['ops'][0] == ('r', 'bp') and i['ops'][1] != ('r', 'sp')
                     for i in self.ins))
        self.caller_frame = False
        self.own = own
        bp_written = any(i['op'] in ('mov', 'xchg', 'pop', 'add', 'sub', 'inc', 'dec', 'xor', 'and', 'or', 'shl', 'shr', 'lea')
                         and i['ops'] and ('r', 'bp') in i['ops'][:1 if i['op'] != 'xchg' else 2] for i in self.ins)
        self.bp_saved = False
        bp_other = [i for i in self.ins if i['txt'].split(';')[0].strip() not in ('push bp', 'pop bp') and
                    (any(x == ('r', 'bp') for x in i['ops']) or any(x[0] == 'm' and 'bp' in x[3] for x in i['ops']))]
        if not own and bp_written and not bp_other:
            # BP only saved and restored (around int 10h, which may use it):
            # the CPU keeps the caller's BP while native code runs
            self.bp_saved = True
            self.frame = None
            return
        if not own and bp_written:
            # an assembler routine that uses BP as an ordinary register
            if any(i['op'] in ('call', 'callf', 'int', 'lcall') for i in self.ins):
                raise Unsupported('BP as a register around calls')
            self.caller_frame = True
            self.bp_gpr = True
            self.frame = None
            return
        if not own and any(x[0] == 'm' and 'bp' in x[3] for i in self.ins for x in i['ops']):
            # [bp+N] without its own frame: the caller's locals (nested asm
            # helper); BP at entry points to them in guest memory
            if self.far or any(i['op'] in ('push', 'pop') and i['ops'] and i['ops'][0] == ('r', 'bp') for i in self.ins):
                raise Unsupported('uses the caller frame')
            self.caller_frame = True
            self.frame = None
            return
        need = False
        for i in self.ins:
            if i['op'] == 'call' and i['ops'] and i['ops'][0][0] in ('l', 'n'):
                try:
                    t = (self.seg, i['ops'][0][1]) if i['ops'][0][0] == 'l' else target_of(i['ops'][0][1], self.seg)
                except Unsupported:
                    continue
                if uses_caller_frame(*t):
                    need = True  # the helper reads our locals: keep them in guest memory
        for k, i in enumerate(self.ins):
            o, ops = i['op'], i['ops']
            if o == 'lea' or (o == 'push' and ops[0] in (('r', 'ss'), ('r', 'bp')) and k > 0) \
                    or (o == 'mov' and len(ops) == 2 and ops[1] in (('r', 'ss'), ('r', 'bp')) and ops[0] != ('r', 'bp')):
                need = True
            for x in ops:
                if x[0] == 'm' and 'bp' in x[3]:
                    if len(x[3]) != 1:
                        need = True
                    elif x[4] < 0:
                        sz = x[1] or (32 if o in ('les', 'lds') else 0)
                        if o in ('les', 'lds'):
                            sz = 32
                        if sz == 0:
                            for y in ops:
                                if y[0] == 'r8':
                                    sz = 8
                                elif y[0] == 'r':
                                    sz = 16
                        for b in range(sz // 8):
                            acc.setdefault(x[4] + b, set()).add((x[4], sz))
        # slots read with different sizes (a word and its bytes): one 16-bit
        # variable each, the bytes are its halves. Anything wider or
        # overlapping in another way stays in guest memory.
        self.lgroup = {}
        spans = set()
        for off, s in acc.items():
            for o2, sz in s:
                if sz == 32:
                    spans |= {(o2, 2), (o2 + 2, 2)}
                else:
                    spans.add((o2, sz // 8))
        byte_span = {}
        for o2, n in spans:
            for b in range(n):
                byte_span.setdefault(o2 + b, set()).add((o2, n))
        for off, ss in byte_span.items():
            if len(ss) > 1:
                lo_ = min(o2 for o2, n in ss)
                hi_ = max(o2 + n for o2, n in ss)
                if hi_ - lo_ != 2 or not MIXED_LOCALS:
                    need = True
                else:
                    self.lgroup[lo_] = self.lgroup[lo_ + 1] = lo_
        if need:
            self.frame = size
            self.lgroup = {}
        else:
            for o2, n in spans:
                if o2 in self.lgroup:
                    self.locals[self.lgroup[o2]] = 16
                else:
                    self.locals[o2] = n * 8

    def build_blocks(self):
        ins = self.ins
        idx = {i['a']: k for k, i in enumerate(ins)}
        self.idx = idx
        starts = {0}
        nxt = NEXT.get(self.seg, {})
        for k, i in enumerate(ins):
            if k > 0 and nxt.get(ins[k - 1]['a']) != i['a']:
                starts.add(k)  # not the fallthrough of the previous one
            o = i['op']
            if jump_out(self.seg, i) is not None or tail_jump(self.seg, i) is not None:
                if k + 1 < len(ins):
                    starts.add(k + 1)
            elif o in JCC or o in ('jmp', 'loop', 'loope', 'loopne', 'jcxz'):
                if i['ops'][0][0] != 'l':
                    raise Unsupported('%04X indirect jump' % i['a'])
                t = i['ops'][0][1]
                if t not in idx:
                    raise Unsupported('%04X jump outside the function' % i['a'])
                starts.add(idx[t])
                if k + 1 < len(ins):
                    starts.add(k + 1)
            elif (o in ('retf', 'ret') or is_noreturn(o, i['txt'][len(o):]) or isr_exit(self.seg, i['a'])) \
                    and k + 1 < len(ins):
                starts.add(k + 1)
        starts = sorted(starts)
        self.blocks = [Block(s) for s in starts]
        bof = {s: n for n, s in enumerate(starts)}
        self.bof_ins = bof
        for n, b in enumerate(self.blocks):
            end = starts[n + 1] if n + 1 < len(starts) else len(ins)
            b.ins = list(range(b.start, end))
            last = ins[end - 1]
            o = last['op']
            if o in ('retf', 'ret') or is_noreturn(o, last['txt'][len(o):]) or isr_exit(self.seg, last['a']) or \
                    jump_out(self.seg, last) is not None or tail_jump(self.seg, last) is not None:
                b.succ = []
            elif o == 'jmp':
                b.succ = [bof[idx[last['ops'][0][1]]]]
            else:
                na = nxt.get(last['a'])
                if na not in idx:
                    raise Unsupported('falls off the end')
                ft = bof[idx[na]]
                if o in JCC or o in ('loop', 'loope', 'loopne', 'jcxz'):
                    b.succ = [bof[idx[last['ops'][0][1]]], ft]
                else:
                    b.succ = [ft]
        for n, b in enumerate(self.blocks):
            for s in b.succ:
                self.blocks[s].pred.append(n)

    def temp(self, size=16):
        self.ntemp += 1
        t = 't%d' % self.ntemp
        VARSIZE[t] = size
        return t

    # -- operand access
    def addr(self, x, st):
        """memory operand -> ('m'-style seg, offset expression)"""
        _, size, sego, regs, disp, name = x
        if 'bp' in regs and self.frame is None and not self.caller_frame:
            raise Unsupported('bp operand without frame')
        off = C(disp & 0xFFFF)
        for r in regs:
            off = op('+', ('v', r), off) if off != C(0) else ('v', r)
        if regs and disp:
            off = op('+', ('v', regs[0]) if len(regs) == 1 else
                     op('+', ('v', regs[0]), ('v', regs[1])), C(disp & 0xFFFF))
        if sego in ('es', 'fs', 'gs'):
            seg = ('v', sego)
        elif sego == 'cs':
            seg = ('sel', 'CS')
        elif sego == 'ss' or ('bp' in regs and sego is None):
            seg = ('sel', 'SS')
        else:
            seg = 'DG' if st['ds'] == ('sel', 'DG') else ('v', 'ds')
        return seg, off

    def read(self, x, st, size=None):
        k = x[0]
        if k == 'i':
            return C(x[1] & 0xFFFF)
        if k == 'rs':
            if x[1] == 'DGROUP':
                return ('sel', 'DG')
            if x[1] not in FUNCS and not re.match(r'sub_\d+_', x[1]):
                raise Unsupported('relocation ' + x[1])
            return ('raw', 'c.m.segSel[%d]' % target_of(x[1], self.seg)[0], 16)
        if k == 'r':
            r = x[1]
            if r == 'ds':
                return st['ds']
            if r == 'cs':
                return ('sel', 'CS')
            if r == 'ss':
                return ('sel', 'SS')
            if r == 'sp':
                raise Unsupported('sp as a value')
            if st.get('spreg') and st['spreg'][0] == r:
                raise Unsupported('copy of sp as a value')
            return ('v', r)
        if k == 'r8':
            r, sh = R8[x[1]]
            v = ('v', r)
            return and_mask(op('>>', v, C(8)), 0xFF) if sh else and_mask(v, 0xFF)
        if k == 'm':
            sz = x[1] or size
            regs, disp = x[3], x[4]
            d = self.sp_arg(x, st)
            if isinstance(d, tuple):
                if sz == 8:
                    v = ('v', d[1])
                    return and_mask(op('>>', v, C(8)), 0xFF) if d[2] else and_mask(v, 0xFF)
                if sz == 16 and d[2] == 0:
                    return ('v', d[1])
                raise Unsupported('unaligned access to a pushed word')
            if d is not None:
                return ('arg', d, sz)
            if self.caller_frame:
                seg, off = self.addr(x, st)
                return ('m', sz, seg, off)
            if regs == ('bp',) and self.frame is None:
                if disp > 0:
                    return ('arg', disp, sz)
                part = self.local_part(disp, sz)
                if part:
                    v = ('v', part[0])
                    return and_mask(op('>>', v, C(8)), 0xFF) if part[1] else and_mask(v, 0xFF)
                if sz == 16 and disp in getattr(self, 'lgroup', {}):
                    return ('v', self.local(self.lgroup[disp], 16))
                return ('v', self.local(disp, sz))
            if regs == ('bp',) and disp > 0:
                return ('arg', disp, sz)
            seg, off = self.addr(x, st)
            return ('m', sz, seg, off)
        raise Unsupported('read ' + str(x))

    def sp_arg(self, x, st):
        """ss:[bx + N] after 'mov bx, sp': an argument ([bp + N'] terms),
        or ('slot', name, byte) for a word pushed by the function itself"""
        sp = st.get('spreg')
        if sp and sp[1] is None and sp[0] in x[3]:
            raise Unsupported('copy of sp on one path only')
        if sp and x[3] == (sp[0],) and (x[2] == 'ss' or (sp[0] == 'bp' and x[2] is None)):
            n = x[4]
            if n < 2 * sp[1]:
                if n < 0:
                    raise Unsupported('below the stack pointer')
                return ('slot', 's%d' % (sp[1] - 1 - n // 2), n % 2)
            return n + 2 - 2 * sp[1]
        return None

    def local(self, disp, sz):
        n = 'l%X' % -disp
        VARSIZE[n] = sz
        return n

    def local_part(self, disp, sz):
        """(word variable, shift) when the byte slot disp is half of a
        16-bit local that is also read as a word, else None"""
        b = getattr(self, 'lgroup', {}).get(disp)
        if b is None or sz != 8:
            return None
        return self.local(b, 16), 8 * (disp - b)

    def write(self, x, val, st, out, size=None):
        k = x[0]
        if k in ('r', 'r8') and st.get('spreg') and st['spreg'][0] == (x[1] if k == 'r' else R8.get(x[1], (None,))[0]):
            st['spreg'] = None
        if k in ('r', 'r8'):
            r = x[1] if k == 'r' else {'al': 'ax', 'ah': 'ax', 'bl': 'bx', 'bh': 'bx', 'cl': 'cx', 'ch': 'cx', 'dl': 'dx', 'dh': 'dx'}.get(x[1], x[1])
            if r in st.get('popped', ()):
                # restored from the stack and then changed: a register result
                # if it reaches the return like this
                st['late'].add(r)
        if k == 'r':
            r = x[1]
            isdg = val == ('sel', 'DG') or (val[0] == 'v' and val[1] in st['dg'])
            if r != 'ds':
                if isdg:
                    st['dg'].add(r)
                else:
                    st['dg'].discard(r)
            if r == 'ds':
                if isdg:
                    val = ('sel', 'DG')
                st['ds'] = val if val == ('sel', 'DG') else ('v', 'ds')
                if val != ('sel', 'DG'):
                    out.append(('set', 'ds', val))
                return
            if r in ('sp', 'ss', 'cs') or (r == 'bp' and not self.bp_gpr):
                raise Unsupported('write ' + r)
            out.append(('set', r, val))
            return
        if k == 'r8':
            r, sh = R8[x[1]]
            v = ('v', r)
            val = and_mask(val, 0xFF)
            if sh:
                nv = op('|', and_mask(v, 0x00FF), op('<<', val, C(8)))
            else:
                nv = op('|', and_mask(v, 0xFF00), val)
            out.append(('set', r, nv))
            return
        if k == 'm':
            sz = x[1] or size
            regs, disp = x[3], x[4]
            d = self.sp_arg(x, st)
            if isinstance(d, tuple):
                raise Unsupported('write to a pushed word')
            if d is not None:
                out.append(('setarg', d, sz, val))
                return
            if self.caller_frame:
                seg, off = self.addr(x, st)
                out.append(('st', sz, seg, off, and_mask(val, MASK[sz])))
                return
            if regs == ('bp',) and disp > 0:
                out.append(('setarg', disp, sz, val))
                return
            if regs == ('bp',) and self.frame is None:
                part = self.local_part(disp, sz)
                if part:
                    v = ('v', part[0])
                    val = and_mask(val, 0xFF)
                    nv = op('|', and_mask(v, 0x00FF), op('<<', val, C(8))) if part[1] else \
                        op('|', and_mask(v, 0xFF00), val)
                    out.append(('set', part[0], nv))
                    return
                if sz == 16 and disp in getattr(self, 'lgroup', {}):
                    out.append(('set', self.local(self.lgroup[disp], 16), and_mask(val, 0xFFFF)))
                    return
                out.append(('set', self.local(disp, sz), and_mask(val, MASK[sz])))
                return
            seg, off = self.addr(x, st)
            out.append(('st', sz, seg, off, and_mask(val, MASK[sz])))
            return
        raise Unsupported('write ' + str(x))

    def opsize(self, i):
        ops = i['ops']
        for x in ops:
            if x[0] == 'r8':
                return 8
            if x[0] == 'r' and x[1] not in SREG:
                return 16
            if x[0] == 'm' and x[1]:
                return x[1]
        raise Unsupported('%04X operand size' % i['a'])

    # -- which flags does the next consumer need?
    def ret_flags(self):
        if not hasattr(self, '_ret_flags'):
            self._ret_flags = (flags_needed(self.seg, self.off) or set('CZSO')) \
                if flags_result(self.seg, self.off) else set()
        return self._ret_flags

    def consumer(self, k):
        for j in range(k + 1, len(self.ins)):
            o = self.ins[j]['op']
            if o in FLAG_READERS:
                return o
            if o in ('ret', 'retf') and 'C' in self.ret_flags():
                return 'jb'  # the callers test CF
            if o in FLAG_WRITERS or o in ('jmp', 'ret', 'retf'):
                return None
            if self.ins[j]['a'] in self.jump_targets:
                return None
        return None

    def flag_writeback(self, k, st, out):
        """the flags the callers test, from the last flag record"""
        need = flags_needed(self.seg, self.off)
        if need is None:
            raise Unsupported('callers use the flags it returns')
        f = st['flags']
        if f is None:
            if st['cpuf']:
                return  # still the flags of the last guest call
            raise Unsupported('flags as result without a flag record')
        if f[0] == 'cpu':
            # flags of a guest call or interrupt: still in the CPU unless a
            # later guest call replaced them
            if any(s[0] in ('call',) or (s[0] == 'raw' and 'c.call' in s[1]) for s in out[f[4]:]):
                raise Unsupported('flags of a call as result')
            return
        bit = {'C': ('F_CF', 'jb'), 'Z': ('F_ZF', 'je'), 'S': ('F_SF', 'js')}
        parts, mask, uses = [], [], []
        for fl in 'CZSO':
            if fl not in need:
                continue
            if fl == 'O':
                try:
                    a_, b_ = self.cond('jl', st, out), self.cond('js', st, out)
                except Unsupported:
                    if f[0] == 'res':
                        mask.append('F_OF')
                        continue
                    raise
                t = self.temp(16)
                out.append(('set', t, op('^', a_, b_, 16)))
                parts.append('(%s ? (uint32_t)F_OF : 0u)' % t)
                mask.append('F_OF')
                uses.append(t)
                continue
            name, j = bit[fl]
            try:
                e = self.cond(j, st, out)
            except Unsupported:
                if f[0] == 'res' and fl == 'C':
                    mask.append(name)  # logic operations clear CF
                    continue
                raise
            t = self.temp(16)
            out.append(('set', t, e))
            parts.append('(%s ? (uint32_t)%s : 0u)' % (t, name))
            mask.append(name)
            uses.append(t)
        if mask:
            out.append(('raw', 'c.cpu.flags = (c.cpu.flags & ~(uint32_t)(%s))%s;' %
                        (' | '.join(mask), ''.join(' | ' + p for p in parts)), uses, [], True))

    def reg_writeback(self, st, out, need=None):
        defined = set()
        for i in self.ins:
            if i['op'] in ('call', 'callf', 'int'):
                defined |= set(REGVARS)
            defined |= {UNIT2REG[u] for u in ins_ud(i, self.seg)[1] if u in UNIT2REG}
        if need is not None:
            need = {UNIT2REG.get(u, u) for u in need}
        defined &= set(REGVARS) & (results_needed(self.seg, self.off) if need is None else need)
        rs = [r for r in REGVARS if r in defined]
        text = []
        for r in rs:
            if r in ('es', 'fs', 'gs'):
                text.append('c.cpu.loadSeg(S_%s, %s);' % (r.upper(), r))
            else:
                text.append('c.cpu.set16(R_%s, %s);' % (r.upper(), r))
        uses = list(rs)
        if self.ds_result:
            if st['ds'] == ('sel', 'DG'):
                text.append('c.cpu.loadSeg(S_DS, c.m.segSel[26]);')
            else:
                text.append('c.cpu.loadSeg(S_DS, ds);')
                uses.append('ds')
        if text:
            out.append(('raw', ' '.join(text), uses, [], True))

    def flags_need_at(self, n, seen=None, have=frozenset()):
        """the flags (C, Z, S, O) block n reads before it sets them"""
        seen = seen if seen is not None else set()
        if (n, have) in seen:
            return set()
        seen.add((n, have))
        b = self.blocks[n]
        need, have = set(), set(have)
        ALL = {'C', 'Z', 'S', 'O'}
        for k in b.ins:
            o = self.ins[k]['op']
            if o in FLAGS_OF:
                need |= set(FLAGS_OF[o]) - have
            elif o in FLAG_READERS or o in JCC:
                raise Unsupported('%s reads flags' % o)
            if o in ('ret', 'retf'):
                return need | (self.ret_flags() - have)
            if o in ('inc', 'dec'):
                have |= {'Z', 'S', 'O'}
            elif o in ('clc', 'stc', 'cmc'):
                if o == 'cmc':
                    need |= {'C'} - have
                have |= {'C'}
            elif o in FLAG_WRITERS or o in ('popf', 'sahf') or o.split()[-1][:4] in ('scas', 'cmps'):
                have |= ALL
            if have >= ALL:
                return need
        for s_ in b.succ:
            need |= self.flags_need_at(s_, seen, frozenset(have))
        return need

    def cf_read_in_block(self, k):
        """an instruction after k (up to the next CF writer) reads CF"""
        for j in range(k + 1, len(self.ins)):
            o = self.ins[j]['op']
            if o in FLAGS_OF:
                if 'C' in FLAGS_OF[o]:
                    return True
                if o in JCC:
                    return False
                continue
            if o in ('inc', 'dec'):
                continue
            if o in FLAG_WRITERS or o in ('clc', 'stc', 'cmc', 'popf', 'sahf', 'ret', 'retf', 'jmp', 'call'):
                return False
        return False

    def store_flags(self, st, out, need):
        """fC/fZ/fS/fO for a successor that reads them"""
        f = st['flags']
        for fl in 'CZSO':
            VARSIZE['f' + fl] = 8
        if f is None:
            if not st['cpuf']:
                raise Unsupported('flags for a successor without a flag record')
            for fl in sorted(need):
                bit = {'C': 'F_CF', 'Z': 'F_ZF', 'S': 'F_SF', 'O': 'F_OF'}[fl]
                out.append(('set', 'f' + fl, ('raw', '(uint8_t)((c.cpu.flags & %s) != 0)' % bit, 8)))
            return
        if f[0] == 'fv' and f[5] is out:
            return  # unchanged since the block start: the variables hold them
        vals = {}
        for fl in sorted(need):
            if fl == 'O':
                try:
                    vals['O'] = op('^', self.cond('jl', st, out), self.cond('js', st, out), 8)
                except Unsupported:
                    if f[0] != 'res':
                        raise
                    vals['O'] = C(0)
                continue
            j = {'C': 'jb', 'Z': 'je', 'S': 'js'}[fl]
            try:
                vals[fl] = self.cond(j, st, out)
            except Unsupported:
                if f[0] == 'res' and fl == 'C':
                    vals[fl] = C(0)
                else:
                    raise
        # compute all first, then assign (a condition may read fX itself)
        tmp = {}
        for fl, e in vals.items():
            t = self.temp(8)
            out.append(('set', t, e))
            tmp[fl] = t
        for fl, t in tmp.items():
            out.append(('set', 'f' + fl, ('v', t)))

    def carry_dead(self, k):
        cf_writers = FLAG_WRITERS - FLAG_READERS - {'inc', 'dec'}
        for j in range(k + 1, len(self.ins)):
            i = self.ins[j]
            if i['a'] in self.jump_targets:
                return False
            o = i['op']
            if o in FLAG_READERS or o in JCC or o in ('jmp', 'ret', 'retf', 'loop', 'jcxz'):
                return False
            if o in cf_writers:
                return True
        return False

    def lift(self):
        # DS set but never saved: the new DS is a result for the caller
        ops_ = [(i['op'], i['ops']) for i in self.ins]
        self.ds_result = any(o in ('mov', 'pop', 'lds') and ((x and x[0] == ('r', 'ds')) or o == 'lds') for o, x in ops_) \
            and not any((o == 'push' and x and x[0] == ('r', 'ds')) or
                        (o == 'mov' and len(x) == 2 and x[1] == ('r', 'ds')) for o, x in ops_)
        self.jump_targets = set()
        for i in self.ins:
            if (i['op'] in JCC or i['op'] in ('jmp', 'loop', 'loope', 'loopne', 'jcxz')) and i['ops'][0][0] == 'l':
                self.jump_targets.add(i['ops'][0][1])
        # which blocks read flags set by their predecessor
        self.flag_in = set()
        for n, b in enumerate(self.blocks):
            for k in b.ins:
                o = self.ins[k]['op']
                if o in FLAG_READERS:
                    self.flag_in.add(n)
                    break
                if o in FLAG_WRITERS:
                    break
        # blocks whose flags come from several places (or from a block that
        # does not end in a conditional jump): the predecessors store the
        # flags the block needs in fC/fZ/fS/fO
        self.fvar = {}
        for n, b in enumerate(self.blocks):
            need = self.flags_need_at(n)
            if not need:
                continue
            simple = len(b.pred) == 1 and self.ins[self.blocks[b.pred[0]].ins[-1]]['op'] in JCC
            if not simple:
                self.fvar[n] = need
        # reverse postorder
        order, seen = [], set()

        def dfs(n):
            seen.add(n)
            for s in self.blocks[n].succ:
                if s not in seen:
                    dfs(s)
            order.append(n)
        sys.setrecursionlimit(10000)
        dfs(0)
        self.rpo = order[::-1]
        self.reach = seen
        self.blocks[0].depth = 0
        # DS at entry: DGROUP, or whatever the caller set (--any-ds, for
        # procedures that some callers enter with another DS)
        self.blocks[0].ds = ('v', 'ds') if ANY_DS else ('sel', 'DG')
        self.exit_flags = {}
        for n in self.rpo:
            b = self.blocks[n]
            if b.depth is None:
                raise Unsupported('block %04X without known stack state' % self.ins[b.start]['a'])
            self.lift_block(n)
        for n in self.rpo:
            for s in self.blocks[n].succ:
                ds_ok = self.blocks[s].ds == self.blocks[n].out_ds or \
                    (self.blocks[s].ds == ('v', 'ds') and getattr(self.blocks[n], 'ds_set', False))
                if self.blocks[s].depth != self.blocks[n].out_depth or not ds_ok:
                    raise Unsupported("stack or DS differ at %04X (%s/%s from %04X: %s/%s)" % (self.ins[self.blocks[s].start]["a"], self.blocks[s].depth, self.blocks[s].ds, self.ins[self.blocks[n].start]["a"], self.blocks[n].out_depth, self.blocks[n].out_ds))

    def ds_to_var(self, n):
        """block n ends with DS = DGROUP: store the selector in 'ds' for a
        successor that takes DS from the variable"""
        b = self.blocks[n]
        if getattr(b, 'ds_set', False):
            return
        if b.term and b.term[0] == 'cond' and 'ds' in evars(b.term[1]):
            raise Unsupported('DS switch before a condition that reads it')
        b.stmts.append(('set', 'ds', ('sel', 'DG')))
        b.ds_set = True

    def lift_block(self, n):
        b = self.blocks[n]
        out = []
        st = {'depth': b.depth, 'ds': b.ds, 'flags': None, 'popped': set(), 'late': set(),
              'dg': set(getattr(b, 'dg', None) or ()),  # registers/slots holding DGROUP
              'spreg': getattr(b, 'spreg', None),  # register holding a copy of SP
              'cpuf': getattr(b, 'cpuf', False)}  # the CPU flags are those of the last guest call
        if n in self.fvar:
            st['flags'] = ('fv', None, None, 8, 0, out)
        elif self.flags_need_at(n):
            if len(b.pred) != 1 or b.pred[0] not in self.exit_flags:
                raise Unsupported('flags from several predecessors at %04X' % self.ins[b.start]['a'])
            st['flags'] = self.exit_flags[b.pred[0]]
        for k in b.ins:
            self.lift_ins(k, st, out, b, n)
        for s_ in b.succ:
            if s_ in self.fvar:
                self.store_flags(st, out, self.fvar[s_])
        b.stmts = out
        b.out_depth = st['depth']
        b.out_ds = st['ds']
        for s in b.succ:
            sb = self.blocks[s]
            if sb.depth is None:
                sb.depth, sb.ds = st['depth'], st['ds']
                sb.dg = set(st['dg'])
                sb.spreg = st['spreg']
                sb.cpuf = st['cpuf']
            else:
                DG, VDS = ('sel', 'DG'), ('v', 'ds')
                if sb.ds != st['ds'] and {sb.ds, st['ds']} == {DG, VDS}:
                    # DGROUP on one path, another DS on the other: the
                    # DGROUP paths put the selector into the variable
                    if st['ds'] == DG:
                        self.ds_to_var(n)
                    elif getattr(sb, 'out_depth', None) is None:
                        sb.ds = VDS
                        for p_ in sb.pred:
                            pb = self.blocks[p_]
                            if getattr(pb, 'out_ds', None) == DG:
                                self.ds_to_var(p_)
                    else:
                        raise Unsupported('DS differs at the loop head %04X' % self.ins[sb.start]['a'])
                if getattr(sb, 'cpuf', False) and not st['cpuf']:
                    if getattr(sb, 'out_depth', None) is not None:
                        sb.cpuf_broken = True
                    sb.cpuf = False
                if getattr(sb, 'dg', None) is not None:
                    sb.dg &= st['dg']
                if getattr(sb, 'spreg', None) != st['spreg']:
                    if getattr(sb, 'out_depth', None) is not None:
                        raise Unsupported('copy of sp differs at %04X' % self.ins[sb.start]['a'])
                    # the register holds a copy of SP on one path only: it
                    # must not be used before it is set again
                    r_ = (sb.spreg or st['spreg'])[0]
                    sb.spreg = (r_, None)

    def flags_valid(self, f, out):
        """the operands of a flag record must still hold their values when
        the condition is evaluated; otherwise copy them at the compare"""
        if f is None:
            return f
        kind, a, b, size, at, outref = f
        later = set()
        for s in outref[at:]:
            later |= st_defs(s)
        if outref is not out:
            for s in out:
                later |= st_defs(s)
        res = []
        for x in (a, b):
            if x is not None and (evars(x) & later):
                t = self.temp(size)
                outref.insert(at, ('set', t, x))
                at += 1
                x = ('v', t)
            res.append(x)
        nf = (kind, res[0], res[1], size, at, outref)
        if id(f) in PREVF:
            PREVF[id(nf)] = (nf, PREVF[id(f)][1])
        return nf

    def cond(self, o, st, out):
        f = st['flags']
        if f is None and st.get('cpuf'):
            # the flags of the last guest call are still in the CPU
            f = ('cpu', ('raw', '(uint16_t)c.cpu.flags', 16), None, 16, len(out), out)
        if f is None:
            raise Unsupported('condition without flags')
        f = self.flags_valid(f, out)
        st['flags'] = f
        kind, a, b, size = f[:4]
        rel = JCC[o]
        if kind == 'fw':
            w = a
            v = lambda x: ('rel', '!=', and_mask(w, {'C': 1, 'Z': 0x40, 'S': 0x80, 'O': 0x800}[x]), C(0), 16)
            nz = lambda e: e
            z = lambda e: ('rel', '==', e, C(0), 8)
            return {'<': v('C'), '>=': z(v('C')), '==': v('Z'), '!=': z(v('Z')),
                    'neg': v('S'), 'pos': z(v('S')),
                    's<': ('rel', '!=', v('S'), v('O'), 8), 's>=': ('rel', '==', v('S'), v('O'), 8),
                    '<=': op('|', v('C'), v('Z'), 8), '>': z(op('|', v('C'), v('Z'), 8)),
                    's<=': op('|', v('Z'), ('rel', '!=', v('S'), v('O'), 8), 8),
                    's>': z(op('|', v('Z'), ('rel', '!=', v('S'), v('O'), 8), 8))}[rel]
        if kind == 'fv':
            v = lambda x: ('v', 'f' + x)
            nz = lambda e: ('rel', '!=', e, C(0), 8)
            z = lambda e: ('rel', '==', e, C(0), 8)
            return {'<': nz(v('C')), '>=': z(v('C')), '==': nz(v('Z')), '!=': z(v('Z')),
                    'neg': nz(v('S')), 'pos': z(v('S')),
                    's<': nz(op('^', v('S'), v('O'), 8)), 's>=': z(op('^', v('S'), v('O'), 8)),
                    '<=': nz(op('|', v('C'), v('Z'), 8)), '>': z(op('|', v('C'), v('Z'), 8)),
                    's<=': nz(op('|', v('Z'), op('^', v('S'), v('O'), 8), 8)),
                    's>': z(op('|', v('Z'), op('^', v('S'), v('O'), 8), 8))}[rel]
        if kind == 'cmp':
            if rel in ('neg', 'pos'):
                return ('rel', rel, op('-', a, b, size), C(0), size)
            return ('rel', rel, a, b, size)
        if kind == 'res':  # logic result: CF = OF = 0
            r = {'==': '==', '!=': '!=', 'neg': 'neg', 'pos': 'pos', '>': '!=', '<=': '==',
                 's<': 'neg', 's>=': 'pos', 's>': 's>', 's<=': 's<='}.get(rel)
            if rel in ('<', '>='):  # CF = 0
                return ('rel', '!=' if rel == '<' else '==', C(0), C(0), 8)
            if r is None:
                raise Unsupported('%s after a logic operation' % o)
            if r in ('neg', 'pos'):
                return ('rel', r, a, C(0), size)
            return ('rel', r, a, C(0), size)
        if kind == 'zres':  # inc/dec/add result: only ZF and SF are usable
            if rel in ('==', '!=', 'neg', 'pos'):
                return ('rel', rel, a, C(0), size)
            if b is not None:  # inc/dec: OF from the result, CF from before
                if rel in ('<', '>='):
                    if b[1] is None:
                        raise Unsupported('%s after inc/dec (carry from before)' % o)
                    return ('rel', '!=' if rel == '<' else '==', b[1], C(0), 16)
                hi = 1 << (size - 1)
                of = ('rel', '==', a, C(hi if b[0] == 'inc' else hi - 1), size)
                lt = ('rel', '!=', ('rel', 'neg', a, C(0), size), of, 8)
                if rel == 's<':
                    return lt
                if rel == 's>=':
                    return ('rel', '==', lt, C(0), 8)
                le = op('|', ('rel', '==', a, C(0), size), lt, 8)
                if rel == 's<=':
                    return ('rel', '!=', le, C(0), 8)
                if rel == 's>':
                    return ('rel', '==', le, C(0), 8)
            raise Unsupported('%s after inc/dec/add' % o)
        if kind == 'zf':  # only the zero flag (string compares)
            if rel in ('==', '!='):
                return ('rel', '!=' if rel == '==' else '==', a, C(0), 8)
            raise Unsupported('%s after a string compare' % o)
        if kind == 'cf':  # carry in a variable
            if rel == '<':
                return ('rel', '!=', a, C(0), 16)
            if rel == '>=':
                return ('rel', '==', a, C(0), 16)
            if rel in ('==', '!=', 'neg', 'pos'):
                if b is not None:
                    return ('rel', rel, b, C(0), size)
                prev = PREVF.get(id(f), (None, None))[1]
                if prev is not None:
                    sub = dict(st)
                    sub['flags'] = prev
                    return self.cond(o, sub, out)
            raise Unsupported('%s after a carry' % o)
        if kind == 'cpu':
            m = {'==': 0x40, '!=': 0x40, '<': 1, '>=': 1, '<=': 0x41, '>': 0x41}.get(rel)
            if m is None:
                raise Unsupported('%s after a call' % o)
            e = op('&', a, C(m))
            return ('rel', '!=' if rel in ('==', '<', '<=') else '==', e, C(0), 16)
        raise Unsupported('flags ' + kind)

    def set_cf(self, st, out, result=None, size=16):
        """CF in the variable cf; ZF/SF from the result, or (instructions
        that only change CF) from the flag record before"""
        prev = st['flags']
        self.setflags(st, out, 'cf', ('v', 'cf'), result, size if result is not None else 16)
        if result is None and prev is not None:
            PREVF[id(st['flags'])] = (st['flags'], prev)  # the key object kept alive: ids are reused

    def setflags(self, st, out, kind, a, b, size):
        st['flags'] = (kind, a, b, size, len(out), out)

    def lift_ins(self, k, st, out, blk, n):
        i = self.ins[k]
        o, ops, a = i['op'], i['ops'], i['a']
        where = '%d:%04X %s' % (self.seg, a, i['txt'])
        try:
            if o in ('ret', 'retf') and getattr(blk, 'cpuf_broken', False):
                raise Unsupported('flags of a call on one path only')
            self._lift(k, i, o, ops, st, out, blk, n)
            if o in ('call', 'callf', 'int', 'lcall'):
                st['cpuf'] = True
            elif self.farmark and o in ('inc', 'dec') and ops == [('r', 'bp')]:
                pass  # far frame marker, not lifted
            elif o in FLAG_WRITERS or o in ('clc', 'stc', 'cmc', 'popf', 'sahf') or o.split()[-1][:4] in ('scas', 'cmps'):
                st['cpuf'] = False
            if is_noreturn(o, i['txt'][len(o):]):
                blk.term = ('ret',)
        except Unsupported as e:
            if str(e).startswith(str(self.seg) + ':'):
                raise
            raise Unsupported('%s (%s)' % (where, e))

    def push(self, st, out, v):
        slot = 's%d' % st['depth']
        if v == ('sel', 'DG') or (v[0] == 'v' and v[1] in st['dg']):
            st['dg'].add(slot)
        else:
            st['dg'].discard(slot)
        out.append(('set', slot, v))
        st['depth'] += 1

    def pop_(self, st):
        if st['depth'] == 0:
            raise Unsupported('pop below the frame')
        st['depth'] -= 1
        return ('v', 's%d' % st['depth'])

    def _lift(self, k, i, o, ops, st, out, blk, n):
        a = i['a']
        if o == 'enter':
            if ops[1][1] != 0:
                raise Unsupported('nested enter')
            if self.frame is not None:
                out.append(('raw', 'bp = c.frame(%s).off;' % hexs(self.frame), [], ['bp'], True))
            return
        if self.farmark and ((k == 0 and o == 'inc') or (k == 1 and o == 'push')):
            return
        if self.farmark and o == 'dec' and ops == [('r', 'bp')] and k > 0 and \
                self.ins[k - 1]['txt'].split(';')[0].strip() == 'pop bp':
            return
        if o == 'push' and ops[0] == ('r', 'bp') and not self.bp_gpr and self.own and \
                (k == 0 or (k + 1 < len(self.ins) and self.ins[k + 1]['ops'] == [('r', 'bp'), ('r', 'sp')]
                            and self.ins[k + 1]['op'] == 'mov')):
            if st['depth'] != 0:
                raise Unsupported('frame below pushed words')
            return
        if o == 'mov' and ops == [('r', 'bp'), ('r', 'sp')] and not self.bp_gpr:
            if self.frame is not None and not any(x['op'] == 'sub' and x['ops'][0] == ('r', 'sp') for x in self.ins):
                out.append(('raw', 'bp = c.frame(0).off;', [], ['bp'], True))
            return
        if o == 'add' and ops[0] == ('r', 'sp') and ops[1][0] == 'i' and k > 0:
            n = ops[1][1] // 2  # the caller removes pushed words
            if n > st['depth']:
                raise Unsupported('add sp below the frame')
            st['depth'] -= n
            return
        if o == 'sub' and ops[0] == ('r', 'sp'):
            if self.frame is not None:
                out.append(('raw', 'bp = c.frame(%s).off;' % hexs(self.frame), [], ['bp'], True))
            return
        if o == 'leave' and isr_exit(self.seg, a):
            ex = isr_exit(self.seg, a)
            if self.exit_jump not in (None, ex):
                raise Unsupported('interrupt handler with several exits')
            self.exit_jump = ex
            self.reg_writeback(st, out)
            blk.term = ('ret',)
            return
        if self.bp_saved and o in ('push', 'pop') and ops == [('r', 'bp')]:
            if o == 'push':
                self.push(st, out, ('raw', '(uint16_t)c.cpu.r[R_BP]', 16))
            else:
                self.pop_(st)
            return
        if not self.bp_gpr and (o == 'leave' or (o == 'mov' and ops == [('r', 'sp'), ('r', 'bp')]) or
                                (o == 'pop' and ops == [('r', 'bp')])):
            if o != 'pop' and self.own:
                st['depth'] = 0  # words pushed after the frame are dropped
            return
        if o in ('retf', 'ret'):
            prev = self.ins[k - 1]['op'] if (k - 1) in blk.ins else None
            if st['depth'] != 0:
                raise Unsupported('return with pushed words')
            # registers the callers read afterwards (assembler helpers return
            # values anywhere) and a new DS go back to the CPU
            if flags_result(self.seg, self.off):
                self.flag_writeback(k, st, out)
            self.reg_writeback(st, out)
            blk.term = ('ret',)
            return
        if o in ('cld', 'std') and self.has_std:
            VARSIZE['df'] = 16
            out.append(('set', 'df', C(1 if o == 'std' else 0)))  # direction flag
            return
        if o in ('nop', 'cld', 'cli', 'sti', 'wait'):
            return
        if o == 'clc' and self.carry_dead(k):
            return  # the carry is set anew before anything reads it
        if o in ('clc', 'stc', 'cmc'):
            if o == 'cmc':
                t = self.temp(16)
                out.append(('set', t, op('^', self.cond('jb', st, out), C(1), 16)))
                v = ('v', t)
            else:
                v = C(1 if o == 'stc' else 0)
            out.append(('set', 'cf', v))
            self.set_cf(st, out)
            return
        if jump_out(self.seg, i) is not None:
            if st['depth'] != 0:
                raise Unsupported('jump out with pushed words')
            tgt = jump_out(self.seg, i)
            self.reg_writeback(st, out, callee_inputs(self.seg, tgt))
            out.append(('raw', 'c.jumpOut(0x%04X);' % tgt, [], [], True))
            blk.term = ('ret',)
            return
        if o == 'jmp' and tail_jump(self.seg, i) is not None:
            # tail call: the callee returns to our caller with its results
            to = tail_jump(self.seg, i)
            if st['depth'] != 0:
                raise Unsupported('tail call with pushed words')
            far, pop_ = ret_kind(self.seg, to) or (None, None)
            if far != self.far or pop_ != self.pop:
                raise Unsupported('tail call to a procedure with another return')
            self._lift(k, i, 'callf' if far else 'call', ops, st, out, blk, n)
            if any(s_[0] == 'call' and not s_[6] for s_ in out[-3:]):
                raise Unsupported('tail call without register results')
            blk.term = ('ret',)
            return
        if o == 'jmp':
            blk.term = ('jmp', blk.succ[0])
            return
        if o in JCC:
            blk.term = ('cond', self.cond(o, st, out), blk.succ[0], blk.succ[1])
            self.exit_flags[n] = st['flags']
            return
        if o in ('loope', 'loopne'):
            z = self.cond('je' if o == 'loope' else 'jne', st, out)
            t = self.temp(8)
            out.append(('set', t, z))  # the flags before the decrement (loop leaves them alone)
            out.append(('set', 'cx', op('-', ('v', 'cx'), C(1))))
            # logical and: !(!cx | !z) (a bitwise & of the values would be wrong)
            blk.term = ('cond', ('rel', '==', op('|', ('lnot', ('v', 'cx')), ('lnot', ('v', t)), 8), C(0), 8),
                        blk.succ[0], blk.succ[1])
            return
        if o == 'loop':
            out.append(('set', 'cx', op('-', ('v', 'cx'), C(1))))
            blk.term = ('cond', ('rel', '!=', ('v', 'cx'), C(0), 16), blk.succ[0], blk.succ[1])
            return
        if o == 'jcxz':
            blk.term = ('cond', ('rel', '==', ('v', 'cx'), C(0), 16), blk.succ[0], blk.succ[1])
            return
        if o == 'pushf':
            t = self.temp()
            f = st['flags']
            nxt_lcall = k + 1 < len(self.ins) and self.ins[k + 1]['op'] == 'lcall'
            if f is None or nxt_lcall:
                out.append(('set', t, ('raw', '(uint16_t)c.cpu.flags', 16)))
            else:
                # C/Z/S/O from the flag record, the rest (IF, DF) from the CPU
                bits = []
                for fl, j, bit in (('C', 'jb', 0x1), ('Z', 'je', 0x40), ('S', 'js', 0x80)):
                    try:
                        e = self.cond(j, st, out)
                    except Unsupported:
                        if f[0] == 'res' and fl == 'C':
                            continue
                        raise
                    bits.append((e, bit))
                if f[0] not in ('res', 'zres'):
                    e = op('^', self.cond('jl', st, out), self.cond('js', st, out), 8)
                    bits.append((e, 0x800))
                R = Render(self.seg)
                expr = '((uint16_t)c.cpu.flags & 0xF73E)' + ''.join(
                    ' | (%s ? 0x%X : 0)' % (R.e(e, strong=True), bit) for e, bit in bits)
                uses = set()
                for e, _ in bits:
                    uses |= evars(e)
                out.append(('set', t, ('raw', '(uint16_t)(%s)' % expr, 16)))
                self.raw_uses(out[-1], sorted(uses))
            self.push(st, out, ('v', t))
            return
        if o == 'popf':
            v = self.pop_(st)
            t = self.temp()
            out.append(('set', t, v))
            st['flags'] = ('fw', ('v', t), None, 16, len(out), out)
            st['cpuf'] = False
            return
        if o == 'lcall' and ops and ops[0][0] == 'm':
            x = ops[0]
            lo = self.read(x[:1] + (16,) + x[2:], st)
            hi = self.read(x[:1] + (16,) + x[2:4] + (x[4] + 2,) + x[5:], st)
            prev = self.ins[k - 1]['op'] if k > 0 else None
            if prev != 'pushf' and (self.seg, i['a']) in LCALL_POP:
                nw = LCALL_POP[(self.seg, i['a'])]
                if st['depth'] < nw:
                    raise Unsupported('far call through memory with %d words, %d pushed' % (nw, st['depth']))
                args = ['s%d' % d for d in range(st['depth'] - nw, st['depth'])]
                st['depth'] -= nw
                R = Render(self.seg)
                t = self.temp(32)
                out.append(('raw', '%s = c.callFarPtr(P(%s, %s), Args()%s);' % (
                    t, R.sink(hi), R.sink(lo), ''.join('.w(%s)' % a for a in args)),
                    sorted(evars(lo) | evars(hi)) + args, [t], True))
                out.append(('set', 'ax', and_mask(('v', t), 0xFFFF)))
                out.append(('set', 'dx', op('>>', ('v', t), C(16), 32)))
                st['flags'] = None
                st['late'] = set()
                return
            if prev != 'pushf':
                raise Unsupported('far call through memory')
            arg = self.pop_(st)
            R = Render(self.seg)
            t = self.temp()
            out.append(('raw', 'c.callFarPtr(P(%s, %s), Args().w(%s));' % (R.sink(hi), R.sink(lo), arg[1]),
                        sorted(evars(lo) | evars(hi)) + [arg[1]], list(REGVARS), True))
            st['flags'] = None
            return
        if o == 'push' and i['txt'].split(';')[0].strip() == 'push cs' and k + 1 < len(self.ins) and \
                self.ins[k + 1]['op'] == 'call' and NEXT.get(self.seg, {}).get(i['a']) == self.ins[k + 1]['a']:
            st['pushcs'] = True  # push cs; call near: a far call of a far procedure
            return
        if o == 'push':
            x = ops[0]
            if x[0] == 'm' and x[1] == 0:
                x = x[:1] + (16,) + x[2:]
            self.push(st, out, self.read(x, st, 16))
            return
        if o == 'pop':
            v = self.pop_(st)
            self.write(ops[0], v, st, out, 16)
            if ops[0][0] == 'r':
                st['popped'].add(ops[0][1])
                st['late'].discard(ops[0][1])
            return
        if o == 'mov' and len(ops) == 2 and ops[1] == ('r', 'sp') and ops[0][0] == 'r' and \
                (ops[0][1] in ('bx', 'si', 'di') or (ops[0][1] == 'bp' and self.bp_gpr)):
            st['spreg'] = (ops[0][1], st['depth'])
            if ops[0][1] != 'bp':
                # the register also holds the value (dead unless read as such)
                out.append(('set', ops[0][1], ('raw', '(uint16_t)(c.cpu.r[R_SP] - %d)' % (2 * st['depth']), 16)))
            return
        if o == 'mov':
            size = 16 if ops[0][0] == 'r' else (8 if ops[0][0] == 'r8' else None)
            if size is None:
                size = self.opsize(i)
            v = self.read(ops[1], st, size)
            if ops[1][0] == 'i' and i['cm'].startswith('"'):
                self.strings[ops[1][1]] = i['cm']
            self.write(ops[0], v, st, out, size)
            return
        if o in ('les', 'lds'):
            x = ops[1]
            lo = self.read(x[:1] + (16,) + x[2:], st)
            hi_x = x[:1] + (16,) + x[2:4] + (x[4] + 2,) + x[5:]
            hi = self.read(hi_x, st)
            t = None
            if ops[0][1] in evars(hi) or o == 'lds':
                t = self.temp()
                out.append(('set', t, hi))
                hi = ('v', t)
            self.write(ops[0], lo, st, out)
            if o == 'les':
                out.append(('set', 'es', hi))
            else:
                st['ds'] = ('v', 'ds')
                out.append(('set', 'ds', hi))
            return
        if o == 'lea':
            x = ops[1]
            seg, off = self.addr(x, st)
            self.write(ops[0], off, st, out)
            return
        if o == 'xchg':
            x, y = ops
            size = self.opsize(i)
            vx, vy = self.read(x, st, size), self.read(y, st, size)
            t = self.temp(size)
            out.append(('set', t, vx))
            self.write(x, vy, st, out, size)
            self.write(y, ('v', t), st, out, size)
            return
        if o in ('cbw', 'cwde'):
            out.append(('set', 'ax', ('raw', '(uint16_t)(int8_t)ax', 16)))
            self.raw_uses(out[-1], ['ax'])
            return
        if o in ('cdq', 'cwd'):
            out.append(('set', 'dx', ('raw', '(uint16_t)((int16_t)ax < 0 ? 0xFFFF : 0)', 16)))
            self.raw_uses(out[-1], ['ax'])
            return
        if o in ('add', 'sub', 'and', 'or', 'xor', 'cmp', 'test', 'adc', 'sbb'):
            size = self.opsize(i)
            x, y = ops
            va, vb = self.read(x, st, size), self.read(y, st, size)
            m = MASK[size]
            cons = self.consumer(k) if o not in ('cmp', 'test') else None
            if o == 'cmp':
                self.setflags(st, out, 'cmp', va, vb, size)
                return
            if o == 'test':
                r = va if va == vb else op('&', va, vb, size)
                self.setflags(st, out, 'res', r, None, size)
                return
            if o in ('xor', 'sub') and x == y:
                self.write(x, C(0), st, out, size)
                self.setflags(st, out, 'res', C(0), None, size)
                return
            if o in ('adc', 'sbb'):
                f = st['flags']
                if f and f[0] == 'cf':
                    cf = f[1]
                elif f:
                    # the carry of a compare or another flag record: CF = "below"
                    t = self.temp(16)
                    out.append(('set', t, self.cond('jb', st, out)))
                    cf = ('v', t)
                else:
                    raise Unsupported('%s without a carry' % o)
                r = op('+' if o == 'adc' else '-', op('+' if o == 'adc' else '-', va, vb, size), cf, size)
                if cons in ('adc', 'sbb', 'jb', 'jae', 'rcl', 'rcr'):
                    t = self.temp(32)
                    if o == 'adc':
                        out.append(('set', t, ('op', '+', ('op', '+', va, vb, 32), cf, 32)))
                        out.append(('set', 'cf', op('>>', ('v', t), C(size), 32)))
                    else:
                        # borrow: the 32-bit difference wraps to all ones above bit 'size'
                        out.append(('set', t, ('op', '-', ('op', '-', va, vb, 32), cf, 32)))
                        out.append(('set', 'cf', and_mask(op('>>', ('v', t), C(size), 32), 1)))
                    # the 32-bit sum carries the carry in bit 16: only the low
                    # word goes into the register
                    self.write(x, and_mask(('v', t), MASK[size]), st, out, size)
                    self.set_cf(st, out, self.read(x, st, size), size)
                else:
                    self.write(x, r, st, out, size)
                    self.setflags(st, out, 'zres', self.read(x, st, size), None, size)
                return
            if o in ('add', 'sub') and cons in ('adc', 'sbb', 'jb', 'jae', 'rcl', 'rcr'):
                if o == 'add':
                    cf = ('rel', '>', ('op', '+', va, vb, 32), C(m), 32)
                else:
                    cf = ('rel', '<', va, vb, size)
                out.append(('set', 'cf', cf))
                if cf[0] == 'raw':
                    self.raw_uses(out[-1], list(evars(va) | evars(vb)))
                self.write(x, op('+' if o == 'add' else '-', va, vb, size), st, out, size)
                self.set_cf(st, out, self.read(x, st, size), size)
                return
            if o == 'sub' and cons in JCC and JCC[cons] not in ('==', '!=', 'neg', 'pos'):
                t = self.temp(size)
                out.append(('set', t, va))
                self.write(x, op('-', ('v', t), vb, size), st, out, size)
                self.setflags(st, out, 'cmp', ('v', t), vb, size)
                return
            r = op({'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}[o], va, vb, size)
            if o == 'or' and va == vb:
                r = va
            self.write(x, r, st, out, size)
            self.setflags(st, out, 'res' if o in ('and', 'or', 'xor') else 'zres', self.read(x, st, size), None, size)
            return
        if o in ('inc', 'dec', 'neg', 'not'):
            size = self.opsize(i)
            x = ops[0]
            v = self.read(x, st, size)
            if o == 'inc':
                r = op('+', v, C(1), size)
            elif o == 'dec':
                r = op('-', v, C(1), size)
            elif o == 'neg':
                r = op('-', C(0), v, size)
            else:
                r = op('^', v, C(MASK[size]), size)
            if o == 'neg' and self.consumer(k) in ('adc', 'sbb', 'jb', 'jae', 'rcl', 'rcr'):
                # neg: CF = operand != 0 (32-bit negation: neg ax; sbb dx, 0)
                t = self.temp(16)
                out.append(('set', t, ('rel', '>', v, C(0), size)))  # as a value: 0/1
                self.write(x, r, st, out, size)
                out.append(('set', 'cf', ('v', t)))
                self.set_cf(st, out, self.read(x, st, size), size)
                return
            prevcf = None
            if o in ('inc', 'dec') and self.cf_read_in_block(k):
                # inc/dec keep CF: the carry of the record before
                t = self.temp(16)
                out.append(('set', t, self.cond('jb', st, out)))
                prevcf = ('v', t)
            self.write(x, r, st, out, size)
            if o != 'not':
                self.setflags(st, out, 'zres', self.read(x, st, size),
                              (o, prevcf) if o in ('inc', 'dec') else None, size)
            return
        if o in ('shl', 'shr', 'sar', 'rcl', 'rcr', 'rol', 'ror'):
            size = self.opsize(i)
            x, y = ops
            v = self.read(x, st, size)
            if y[0] != 'i':
                if y == ('r8', 'cl') and o in ('shl', 'shr'):
                    cnt = and_mask(('v', 'cx'), 0x1F)
                    self.write(x, op('<<' if o == 'shl' else '>>', v, cnt, size), st, out, size)
                    st['flags'] = None
                    return
                if y == ('r8', 'cl') and o in ('rol', 'ror') and self.consumer(k) is None:
                    t = 'uint8_t' if size == 8 else 'uint16_t'
                    R = Render(self.seg)
                    cnt = '(%s & 0x1F) %% %d' % (R.e(('v', 'cx'), strong=True), size)
                    vv = R.e(v, strong=True)
                    sh1, sh2 = ('<<', '>>') if o == 'rol' else ('>>', '<<')
                    e = ('raw', '(%s)((%s)%s %s (%s) | (%s)%s %s ((%d - (%s)) %% %d))' %
                         (t, t, vv, sh1, cnt, t, vv, sh2, size, cnt, size), size)
                    RAWUSES[id(e)] = evars(v) | {'cx'}
                    self.write(x, e, st, out, size)
                    st['flags'] = None
                    return
                raise Unsupported('shift count')
            nn = y[1]
            cons = self.consumer(k)
            if o in ('rcl', 'rcr'):
                f = st['flags']
                if nn != 1 or not f:
                    raise Unsupported('rotate through carry')
                if f[0] == 'cf':
                    cf = f[1]
                else:
                    t0 = self.temp(16)
                    out.append(('set', t0, self.cond('jb', st, out)))
                    cf = ('v', t0)
                hi = size - 1
                if cons in ('rcl', 'rcr', 'adc', 'sbb', 'jb', 'jae'):
                    t = self.temp()
                    out.append(('set', t, op('>>', v, C(hi)) if o == 'rcl' else op('&', v, C(1))))
                    newcf = ('v', t)
                else:
                    newcf = None
                r = op('|', op('<<', v, C(1), size), cf, size) if o == 'rcl' else \
                    op('|', op('>>', v, C(1), size), op('<<', cf, C(hi), size), size)
                self.write(x, r, st, out, size)
                if newcf:
                    out.append(('set', 'cf', newcf))
                    self.set_cf(st, out)
                else:
                    st['flags'] = None
                return
            if o in ('rol', 'ror'):
                if nn == 8 and size == 16:
                    r = op('|', op('<<', v, C(8)), op('>>', v, C(8)))
                    self.write(x, r, st, out, size)
                    st['flags'] = None
                    return
                raise Unsupported('rotate')
            if cons in ('rcl', 'rcr', 'adc', 'sbb', 'jb', 'jae'):
                if o == 'shl':
                    out.append(('set', 'cf', and_mask(op('>>', v, C(size - nn)), 1)))
                else:
                    out.append(('set', 'cf', and_mask(op('>>', v, C(nn - 1)), 1)))
                fl = 'cf'
            else:
                fl = None
            if o == 'sar':
                t = 'int8_t' if size == 8 else 'int16_t'
                r = ('raw', '(uint%d_t)((%s)%s >> %d)' % (size, t, Render(self.seg).e(v, strong=True), nn), size)
                RAWUSES[id(r)] = set(evars(v))  # on the node: write() may wrap it (8-bit registers)
                self.write(x, r, st, out, size)
            else:
                self.write(x, op('<<' if o == 'shl' else '>>', v, C(nn), size), st, out, size)
            if fl:
                self.set_cf(st, out, self.read(x, st, size), size)
            else:
                self.setflags(st, out, 'res', self.read(x, st, size), None, size)
            return
        if o == 'imul' and len(ops) == 3:
            v = self.read(ops[1], st, 16)
            self.write(ops[0], op('*', v, C(ops[2][1] & 0xFFFF)), st, out)
            st['flags'] = None
            return
        if o == 'imul' and len(ops) == 2:
            self.write(ops[0], op('*', self.read(ops[0], st, 16), self.read(ops[1], st, 16)), st, out)
            st['flags'] = None
            return
        if o in ('mul', 'imul', 'div', 'idiv'):
            size = self.opsize(i)
            v = self.read(ops[0], st, size)
            R = Render(self.seg)
            if size == 8:
                if o == 'mul':
                    out.append(('set', 'ax', op('*', and_mask(('v', 'ax'), 0xFF), v)))
                elif o == 'div':
                    t = self.temp()
                    out.append(('set', t, v))
                    out.append(('raw', 'ax = (uint16_t)(((ax %% %s) << 8) | (ax / %s));' % (t, t), ['ax', t], ['ax'], False))
                else:
                    raise Unsupported('signed 8-bit ' + o)
            else:
                t = self.temp()
                out.append(('set', t, v))
                if o == 'mul':
                    s = '{ uint32_t p = (uint32_t)ax * %s; ax = (uint16_t)p; dx = (uint16_t)(p >> 16); }' % t
                elif o == 'imul':
                    s = '{ int32_t p = (int32_t)(int16_t)ax * (int16_t)%s; ax = (uint16_t)p; dx = (uint16_t)(p >> 16); }' % t
                elif o == 'div':
                    s = '{ uint32_t n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(n / %s); dx = (uint16_t)(n %% %s); }' % (t, t)
                else:
                    s = '{ int32_t n = (int32_t)(((uint32_t)dx << 16) | ax); ax = (uint16_t)(n / (int16_t)%s); dx = (uint16_t)(n %% (int16_t)%s); }' % (t, t)
                out.append(('raw', s, ['ax', 'dx', t], ['ax', 'dx'], False))
            st['flags'] = None
            return
        if o in ('callf', 'call'):
            st['late'] = set()  # the callee defines the registers anew
            name = ops[0][1] if ops[0][0] == 'n' else None
            if ops[0][0] == 'l':
                tseg, toff = self.seg, ops[0][1]
                name = 'sub_%d_%04X' % (tseg, toff)
            elif name is None:
                raise Unsupported('indirect call')
            elif name in IMPORT_POP:
                nw = IMPORT_POP[name] // 2
                if st['depth'] < nw:
                    raise Unsupported('import call with %d words, %d pushed' % (nw, st['depth']))
                args = [('v', 's%d' % d) for d in range(st['depth'] - nw, st['depth'])]
                st['depth'] -= nw
                regs = name in IMPORT_REGS
                if regs:
                    self.uses_regs_call = True
                out.append(('call', True, -1, 0, name, args, regs))
                if not regs:
                    for rg in ('ax', 'dx'):
                        out.append(('set', rg, ('cpu', rg)))
                st['flags'] = None  # the import's flags stay in the CPU (cpuf)
                return
            else:
                tseg, toff = target_of(name, self.seg)
            ds_call = st['ds'] != ('sel', 'DG')
            ds_ret = reg_result(tseg, toff)
            pop, pascal = callee_info(tseg, toff)
            nw = pop // 2
            if st['depth'] < nw:
                raise Unsupported('call with %d words, %d pushed' % (nw, st['depth']))
            # all pushed words: string functions of the runtime read their
            # destination above their own arguments (and leave it there)
            args = [('v', 's%d' % d) for d in range(0, st['depth'])]
            st['depth'] -= nw
            regs = bool(callee_inputs(tseg, toff)) or ds_call or ds_ret
            if regs:
                self.uses_regs_call = True
            if ds_call and not entry_ds_free(tseg, toff):
                # the callee runs with this DS (callRegs loads r.ds); it must
                # stay original or be written for it (decomp_all checks)
                self.ds_calls.add((tseg, toff))
                out.append(('raw', 'r.ds = ds;', ['ds'], [], False))
            out.append(('call', o == 'callf' or st.pop('pushcs', False), tseg, toff,
                        ADDR2NAME.get((tseg, toff), name), args, regs))
            if ds_call:
                out.append(('raw', 'r.ds = 0;', [], [], False))
            if ds_ret:
                # a helper that hands a new DS back (bank switching)
                out.append(('raw', 'ds = r.dsOut;', [], ['ds'], False))
                st['ds'] = ('v', 'ds')
            if not regs:  # results (and whatever else the callee left in registers)
                for rg in ('ax', 'dx', 'bx', 'cx', 'si', 'di'):
                    out.append(('set', rg, ('cpu', rg)))
            st['flags'] = None
            if self.consumer(k) in JCC:
                t = self.temp()
                out.append(('set', t, ('raw', '(uint16_t)c.cpu.flags', 16)))
                self.setflags(st, out, 'cpu', ('v', t), None, 16)
            return
        if o == 'int':
            self.uses_regs_call = True
            VARSIZE['fl'] = 16
            if st['ds'] != ('sel', 'DG'):
                out.append(('raw', 'r.ds = ds; fl = c.intRegs(0x%02X, r); r.ds = 0;' % ops[0][1],
                            list(REGVARS) + ['ds'], list(REGVARS) + ['fl'], True))
            else:
                out.append(('raw', 'fl = c.intRegs(0x%02X, r);' % ops[0][1], list(REGVARS), list(REGVARS) + ['fl'], True))
            self.setflags(st, out, 'cpu', ('v', 'fl'), None, 16)
            return
        if o == 'out':
            port = self.read(ops[0], st, 16)
            size = 8 if ops[1][0] == 'r8' else 16
            out.append(('out', port, self.read(ops[1], st, size), size))
            return
        if o == 'in':
            port = self.read(ops[1], st, 16)
            t = self.temp()
            R = Render(self.seg)
            out.append(('set', t, ('raw', 'c.in8(%s)' % R.sink(port), 8)))
            self.raw_uses(out[-1], list(evars(port)))
            self.write(ops[0], ('v', t), st, out, 8)
            return
        m = re.match(r'(repne |repe )?(scas|cmps)([bw])$', o)
        if m:
            rep, kind, w = m.group(1), m.group(2), m.group(3)
            sz = 1 if w == 'b' else 2
            f = 'b' if w == 'b' else 'w'
            dsel = 'c.m.segSel[26]' if st['ds'] == ('sel', 'DG') else 'ds'
            a_ = '(uint8_t)ax' if w == 'b' else 'ax'
            if kind == 'scas':
                cmp_ = '%s == c.r%s(P(es, di))' % (a_, f)
                step = 'di += %d;' % sz
                uses = ['ax', 'di', 'es', 'cx']
                defs = ['di']
            else:
                cmp_ = 'c.r%s(P(%s, si)) == c.r%s(P(es, di))' % (f, dsel, f)
                step = 'si += %d; di += %d;' % (sz, sz)
                uses = ['si', 'di', 'es', 'cx'] + ([] if st['ds'] == ('sel', 'DG') else ['ds'])
                defs = ['si', 'di']
            if rep:
                stop = 'zf' if rep == 'repne ' else '!zf'
                body = 'while (cx) { zf = %s; %s cx--; if (%s) break; }' % (cmp_, step, stop)
                defs = defs + ['cx', 'zf']
            else:
                body = 'zf = %s; %s' % (cmp_, step)
                defs = defs + ['zf']
            VARSIZE['zf'] = 8
            out.append(('raw', body, uses + ['zf'], defs, False))
            self.setflags(st, out, 'zf', ('v', 'zf'), None, 8)
            return
        m = re.match(r'(rep )?(movs|stos|lods)([bw])$', o) or re.match(r'(rep )?(movs)(d)$', o)
        if m:
            rep, kind, w = m.group(1), m.group(2), m.group(3)
            sz = {'b': 1, 'w': 2, 'd': 4}[w]
            f = {'b': 'b', 'w': 'w', 'd': 'd'}[w]
            src = 'P(%s, si)' % ('c.m.segSel[26]' if st['ds'] == ('sel', 'DG') else 'ds')
            srcuse = [] if st['ds'] == ('sel', 'DG') else ['ds']
            ovr = [x[2] for x in ops if x[0] == 'm' and 'si' in x[3] and x[2]]
            if ovr:  # segment override on the source (fs:[si])
                if ovr[0] not in ('es', 'fs', 'gs'):
                    raise Unsupported('string source override ' + ovr[0])
                src, srcuse = 'P(%s, si)' % ovr[0], [ovr[0]]
            if kind == 'movs':
                body = 'c.w%s(P(es, di), 0, c.r%s(%s)); si += %d; di += %d;' % (f, f, src, sz, sz)
                uses, defs = ['si', 'di', 'es'] + srcuse, ['si', 'di']
            elif kind == 'stos':
                val = 'ax' if w == 'w' else '(uint8_t)ax'
                body = 'c.w%s(P(es, di), 0, %s); di += %d;' % (f, val, sz)
                uses, defs = ['ax', 'di', 'es'], ['di']
            else:
                if rep:
                    raise Unsupported('rep lods')
                if w == 'b':
                    body = 'ax = (uint16_t)((ax & 0xFF00) | c.rb(%s)); si += 1;' % src
                else:
                    body = 'ax = c.rw(%s); si += 2;' % src
                uses, defs = ['ax', 'si'] + srcuse, ['ax', 'si']
            if self.has_std:  # backwards when the direction flag is set
                body = re.sub(r'(si|di) \+= (\d);', r'\1 += df ? -\2 : \2;', body)
                uses = uses + ['df']
            if rep:
                body = 'for (; cx; cx--) { %s }' % body
                uses, defs = uses + ['cx'], defs + ['cx']
            out.append(('raw', body, uses, defs, True))
            return
        raise Unsupported('instruction')

    def rr(self, *es):
        R = Render(self.seg)
        return tuple(R.e(x, strong=True) for x in es)

    def raw_uses(self, s, uses):
        """a 'set' whose value is raw text: remember the variables it reads"""
        RAWUSES[id(s[2])] = set(uses)


RAWUSES = {}
PREVF = {}  # CF-only flag record -> the record ZF/SF come from


# patch the recursive helpers to see raw uses inside nested expressions
def _ev(e, acc):
    k = e[0]
    if k == 'raw':
        acc |= RAWUSES.get(id(e), set())
    elif k == 'v':
        acc.add(e[1])
    elif k == 'm':
        if isinstance(e[2], tuple):
            _ev(e[2], acc)
        _ev(e[3], acc)
    elif k in ('op', 'rel'):
        _ev(e[2], acc)
        _ev(e[3], acc)
    elif k == 'un':
        _ev(e[2], acc)
    elif k == 'lnot':
        _ev(e[1], acc)
    return acc


def evars(e, acc=None):  # noqa: F811
    return _ev(e, set() if acc is None else acc)


# ---------------------------------------------------------------- optimisation

def term_uses(t):
    if t and t[0] == 'cond':
        return evars(t[1])
    return set()


def fill(m):
    return (1 << m.bit_length()) - 1


def demand(e, mask, acc):
    """adds to acc (var -> bit mask) the bits of variables that the value
    bits 'mask' of e depend on"""
    if mask == 0:
        return acc
    k = e[0]
    if k == 'v':
        acc[e[1]] = acc.get(e[1], 0) | (mask & MASK[VARSIZE.get(e[1], 16)])
    elif k == 'm':
        if isinstance(e[2], tuple):
            demand(e[2], 0xFFFF, acc)
        demand(e[3], 0xFFFF, acc)
    elif k == 'op':
        o, a, b, size = e[1:]
        mask &= MASK[size]
        if o == '&' and b[0] == 'c':
            demand(a, mask & b[1], acc)
        elif o in ('&', '|', '^'):
            demand(a, mask, acc)
            demand(b, mask, acc)
        elif o == '>>' and b[0] == 'c':
            demand(a, (mask << b[1]) & MASK[size], acc)
        elif o == '<<' and b[0] == 'c':
            demand(a, mask >> b[1], acc)
        elif o in ('+', '-', '*'):
            demand(a, fill(mask), acc)
            demand(b, fill(mask), acc)
        else:
            demand(a, MASK[size], acc)
            demand(b, MASK[size], acc)
    elif k == 'un':
        demand(e[2], fill(mask) if e[1] == '-' else mask, acc)
    elif k == 'rel':
        sz = MASK[e[4]]
        demand(e[2], sz, acc)
        demand(e[3], sz, acc)
    elif k == 'lnot':
        demand(e[1], 1, acc)
    elif k == 'raw':
        for v in RAWUSES.get(id(e), ()):
            acc[v] = acc.get(v, 0) | MASK[VARSIZE.get(v, 16)]
    return acc


FULL = 0xFFFFFFFF


def call_arg_demand(s, live):
    """the bits of the argument words the callee looks at: only the low
    byte of a byte parameter"""
    bps = byte_params(s[2], s[3]) if s[2] != -1 else set()
    n = len(s[5])
    base = 6 if s[1] else 4
    for k, a in enumerate(s[5]):
        demand(a, 0xFF if base + 2 * (n - 1 - k) in bps else 0xFFFF, live)


def st_demand(s, live):
    """backward transfer of one statement over live (var -> mask); returns
    the new map"""
    k = s[0]
    live = dict(live)
    if k == 'call' and s[6] and s[2] != -1 and PRECISE_CALLS:
        # register convention: only the callee's inputs (for what is read
        # afterwards) are needed; every register live afterwards stays live
        # (the callee may pass it through unchanged)
        after = set()
        for v, m in live.items():
            if v in HALVES:
                lo, hi = HALVES[v]
                if m & 0xFF:
                    after.add(lo)
                if m & 0xFF00:
                    after.add(hi)
            elif v in UNIT2REG and m:
                after.add(v)
        for u in pass_inputs(s[2], s[3], frozenset(after)):
            v = UNIT2REG[u]
            if v in HALVES:
                live[v] = live.get(v, 0) | (0xFF if HALVES[v][0] == u else 0xFF00)
            else:
                live[v] = live.get(v, 0) | 0xFFFF
        call_arg_demand(s, live)
        return live
    if k == 'call' and s[2] != -1:
        for d in st_defs(s):
            live.pop(d, None)
        acc = {}
        call_arg_demand(s, acc)
        if s[6]:
            for v in REGVARS:
                acc[v] = acc.get(v, 0) | MASK[VARSIZE.get(v, 16)]
        for v, m in acc.items():
            live[v] = live.get(v, 0) | m
        return live
    if k == 'set':
        m = live.pop(s[1], 0)
        if m:
            demand(s[2], m & MASK[VARSIZE.get(s[1], 16)], live)
        elif s[2][0] == 'raw' and 'c.in8' in s[2][1]:
            demand(s[2], FULL, live)
        return live
    for d in st_defs(s):
        live.pop(d, None)
    acc = {}
    if k == 'st':
        demand(s[4], MASK[s[1]], acc)
        demand(s[3], 0xFFFF, acc)
        if isinstance(s[2], tuple):
            demand(s[2], 0xFFFF, acc)
    elif k == 'setarg':
        demand(s[3], MASK[s[2]], acc)
    elif k == 'out':
        demand(s[1], 0xFFFF, acc)
        demand(s[2], MASK[s[3]], acc)
    else:
        for v in st_uses(s):
            acc[v] = MASK[VARSIZE.get(v, 16)]
    for v, m in acc.items():
        live[v] = live.get(v, 0) | m
    return live


def term_demand(t, live):
    live = dict(live)
    if t and t[0] == 'cond':
        demand(t[1], 1, live)
    return live


def merge(a, b):
    r = dict(a)
    for v, m in b.items():
        r[v] = r.get(v, 0) | m
    return r


def liveness_masks(f, exit_live):
    blocks = f.blocks
    live_in = [{} for _ in blocks]
    live_out = [{} for _ in blocks]
    changed = True
    while changed:
        changed = False
        for n in reversed(f.rpo):
            b = blocks[n]
            out = {v: 0xFFFF for v in exit_live} if not b.succ else {}
            for s in b.succ:
                out = merge(out, live_in[s])
            live = term_demand(b.term, out)
            for s in reversed(b.stmts):
                live = st_demand(s, live)
            if out != live_out[n] or live != live_in[n]:
                live_out[n], live_in[n] = out, live
                changed = True
    return live_in, live_out


def liveness(f, exit_live):
    li, lo = liveness_masks(f, exit_live)
    return [set(v for v, m in x.items() if m) for x in li], [set(v for v, m in x.items() if m) for x in lo]


def size_nodes(e):
    if e[0] in ('op', 'rel'):
        return 1 + size_nodes(e[2]) + size_nodes(e[3])
    if e[0] == 'm':
        return 1 + size_nodes(e[3])
    if e[0] in ('un',):
        return 1 + size_nodes(e[2])
    return 1


def narrow(f, exit_live):
    """assignments whose upper (or lower) bits are never read: drop the
    part that keeps them (8-bit register writes)"""
    li, lo = liveness_masks(f, exit_live)
    changed = False
    for n in f.rpo:
        b = f.blocks[n]
        live = term_demand(b.term, lo[n])
        for k in range(len(b.stmts) - 1, -1, -1):
            s = b.stmts[k]
            if s[0] == 'set' and s[2][0] == 'op':
                m = live.get(s[1], 0)
                if m and m != MASK[VARSIZE.get(s[1], 16)]:
                    e2 = and_mask(s[2], m)
                    if size_nodes(e2) < size_nodes(s[2]):
                        b.stmts[k] = s = ('set', s[1], e2)
                        changed = True
            live = st_demand(s, live)
    return changed


def subst_stmt(s, var, val):
    k = s[0]
    if k == 'set':
        return ('set', s[1], subst(s[2], var, val))
    if k == 'st':
        return ('st', s[1], subst(s[2], var, val) if isinstance(s[2], tuple) else s[2],
                subst(s[3], var, val), subst(s[4], var, val))
    if k == 'setarg':
        return ('setarg', s[1], s[2], subst(s[3], var, val))
    if k == 'call':
        return s[:5] + ([simplify(subst(a, var, val)) for a in s[5]], s[6])
    if k == 'out':
        return ('out', subst(s[1], var, val), subst(s[2], var, val), s[3])
    return s


def raw_vars(x):
    """variables read by raw text nodes inside a statement or expression:
    they cannot be substituted"""
    acc = set()
    if isinstance(x, tuple):
        if x and x[0] == 'raw' and id(x) in RAWUSES:
            acc |= RAWUSES[id(x)]
        for y in x:
            if isinstance(y, (tuple, list)):
                acc |= raw_vars(y)
    elif isinstance(x, list):
        for y in x:
            acc |= raw_vars(y)
    return acc


def can_subst(s):
    return s[0] in ('set', 'st', 'setarg', 'call', 'out') and not (s[0] == 'call' and s[6])


def is_simple(e):
    return e[0] in ('c', 'v', 'arg', 'sel') or (size_nodes(e) <= 3 and not reads_mem(e))


def constprop(f):
    """constants assigned in one block and read in its successors"""
    exit_k = {}
    changed = False
    for n in f.rpo:
        b = f.blocks[n]
        preds = [p for p in b.pred if p in f.reach]
        if n == 0 or not preds or any(p not in exit_k for p in preds):
            known = {}
        else:
            known = dict(exit_k[preds[0]])
            for p in preds[1:]:
                known = {v: c for v, c in known.items() if exit_k[p].get(v) == c}
        for k, st in enumerate(b.stmts):
            for v, cval in known.items():
                if v in st_uses(st) and can_subst(st):
                    st2 = subst_stmt(st, v, cval)
                    if st2 != st:
                        b.stmts[k] = st = st2
                        changed = True
            for d in st_defs(st):
                known.pop(d, None)
            if st[0] == 'set' and st[2][0] == 'c':
                known[st[1]] = st[2]
        if b.term and b.term[0] == 'cond':
            for v, cval in known.items():
                if v in term_uses(b.term):
                    b.term = ('cond', subst(b.term[1], v, cval)) + b.term[2:]
                    changed = True
        exit_k[n] = known
    return changed


def optimise(f, exit_live):
    for _ in range(50):
        changed = narrow(f, exit_live)
        changed |= constprop(f)
        li, f.lo_masks = liveness_masks(f, exit_live)
        live_in = [set(v for v, m in x.items() if m) for x in li]
        live_out = [set(v for v, m in x.items() if m) for x in f.lo_masks]
        for n in f.rpo:
            b = f.blocks[n]
            stmts = b.stmts
            # liveness after each statement
            after = [None] * len(stmts)
            lm = term_demand(b.term, f.lo_masks[n])
            for k in range(len(stmts) - 1, -1, -1):
                after[k] = set(v for v, m in lm.items() if m)
                lm = st_demand(stmts[k], lm)
            k = 0
            while k < len(stmts):
                s = stmts[k]
                if s[0] == 'set' and s[1] not in after[k] \
                        and not (s[2][0] == 'raw' and 'c.in8' in s[2][1]):
                    del stmts[k]
                    del after[k]
                    changed = True
                    continue
                if s[0] == 'set' and s[2][0] not in ('raw', 'cpu'):
                    x, e = s[1], s[2]
                    ev, mem = evars(e), reads_mem(e)
                    uses, ok, j, redef = [], True, k + 1, False
                    while j < len(stmts):
                        t = stmts[j]
                        if x in st_uses(t):
                            if (not can_subst(t) and not (t[0] == 'call' and x not in REGVARS)) or \
                                    x in raw_vars(t):
                                ok = False
                                break
                            uses.append(j)
                        if x in st_defs(t):
                            redef = True
                            break
                        if (st_defs(t) & ev) or (mem and st_writes_mem(t)):
                            # later uses would see other values
                            if any(x in st_uses(u) for u in stmts[j + 1:]) or (x in term_uses(b.term)):
                                if not redef:
                                    jj = j + 1
                                    rest_uses = False
                                    while jj < len(stmts):
                                        if x in st_uses(stmts[jj]):
                                            rest_uses = True
                                            break
                                        if x in st_defs(stmts[jj]):
                                            break
                                        jj += 1
                                    if rest_uses or (jj == len(stmts) and x in term_uses(b.term)):
                                        ok = False
                            break
                        j += 1
                    in_term = not redef and j >= len(stmts) and x in term_uses(b.term)
                    if ok and not redef and x in live_out[n]:
                        ok = False
                    if ok and in_term:
                        # the condition is evaluated after the whole block
                        for t in stmts[k + 1:]:
                            if (st_defs(t) & ev) or (mem and st_writes_mem(t)):
                                ok = False
                    nuses = len(uses) + (1 if in_term else 0)
                    if ok and nuses >= 1 and (nuses == 1 or is_simple(e)):
                        for j in uses:
                            stmts[j] = subst_stmt(stmts[j], x, e)
                        if in_term:
                            b.term = ('cond', subst(b.term[1], x, e)) + b.term[2:]
                        del stmts[k]
                        del after[k]
                        changed = True
                        continue
                k += 1
        if not changed:
            break


def thread_jumps(f):
    """blocks without statements that only jump on: their predecessors
    jump to the target directly"""
    def final(b, seen=()):
        blk = f.blocks[b]
        if b != 0 and not blk.stmts and len(blk.succ) == 1 and (blk.term is None or blk.term[0] == 'jmp') \
                and blk.succ[0] != b and b not in seen:
            return final(blk.succ[0], seen + (b,))
        return b
    for n in f.rpo:
        b = f.blocks[n]
        b.succ = [final(s) for s in b.succ]
        if b.term and b.term[0] == 'jmp':
            b.term = ('jmp', b.succ[0])
        elif b.term and b.term[0] == 'cond':
            b.term = ('cond', b.term[1], final(b.term[2]), final(b.term[3]))
            if b.term[2] == b.term[3]:
                b.term = ('jmp', b.term[2])
                b.succ = [b.term[1]]
    for b in f.blocks:
        b.pred = []
    order, seen = [], set()

    def dfs(n):
        seen.add(n)
        for s in f.blocks[n].succ:
            if s not in seen:
                dfs(s)
        order.append(n)
    dfs(0)
    f.rpo = order[::-1]
    f.reach = seen
    for n in f.rpo:
        for s in f.blocks[n].succ:
            f.blocks[s].pred.append(n)


# ---------------------------------------------------------------- structuring

def dominators(f):
    n = len(f.blocks)
    order = f.rpo
    pos = {b: k for k, b in enumerate(order)}
    idom = {order[0]: order[0]}

    def inter(a, b):
        while a != b:
            while pos[a] > pos[b]:
                a = idom[a]
            while pos[b] > pos[a]:
                b = idom[b]
        return a
    changed = True
    while changed:
        changed = False
        for b in order[1:]:
            ps = [p for p in f.blocks[b].pred if p in idom]
            new = ps[0]
            for p in ps[1:]:
                new = inter(p, new)
            if idom.get(b) != new:
                idom[b] = new
                changed = True
    return idom


def dominates(idom, a, b):
    while True:
        if a == b:
            return True
        if idom[b] == b:
            return False
        b = idom[b]


def postdoms(f):
    """immediate postdominators (None: only the exit postdominates)"""
    EXIT = -1
    nodes = list(f.rpo)
    succ = {b: (f.blocks[b].succ or [EXIT]) for b in nodes}
    # reverse graph rpo from EXIT
    pred = {b: [] for b in nodes + [EXIT]}
    for b in nodes:
        for s in succ[b]:
            pred[s].append(b)
    order, seen = [], set()

    def dfs(x):
        seen.add(x)
        for p in pred[x]:
            if p not in seen:
                dfs(p)
        order.append(x)
    dfs(EXIT)
    order = order[::-1]
    pos = {b: k for k, b in enumerate(order)}
    ip = {EXIT: EXIT}

    def inter(a, b):
        while a != b:
            while pos[a] > pos[b]:
                a = ip[a]
            while pos[b] > pos[a]:
                b = ip[b]
        return a
    changed = True
    while changed:
        changed = False
        for b in order[1:]:
            ss = [s for s in succ[b] if s in ip]
            if not ss:
                continue
            new = ss[0]
            for s in ss[1:]:
                new = inter(s, new)
            if ip.get(b) != new:
                ip[b] = new
                changed = True
    return {b: (None if ip.get(b, EXIT) == EXIT else ip[b]) for b in nodes}


class Emitter:
    def __init__(self, f, R, live_out):
        self.f, self.R = f, R
        self.idom = dominators(f)
        self.ipdom = postdoms(f)
        self.live_out = live_out
        self.loops = {}
        for b in f.rpo:
            for s in f.blocks[b].succ:
                if dominates(self.idom, s, b):  # back edge b -> s
                    body = self.loops.setdefault(s, {s})
                    stack = [b]
                    while stack:
                        x = stack.pop()
                        if x not in body:
                            body.add(x)
                            stack += [p for p in f.blocks[x].pred if p in f.reach]
        self.follow = {}
        for h, body in self.loops.items():
            exits = sorted({s for x in body for s in f.blocks[x].succ if s not in body},
                           key=lambda s: f.blocks[s].start)
            p = self.ipdom.get(h)
            self.follow[h] = p if p in exits else (exits[0] if exits else None)
        self.emitted = set()
        self.labels = set()
        self.ctx = []  # (header, follow, body)
        self.active = set()

    def label(self, b):
        return 'L_%04X' % self.f.ins[self.f.blocks[b].start]['a']

    def jump(self, s, stop):
        """text for a jump to block s, or None to continue there"""
        if self.ctx:
            h, fo, body = self.ctx[-1]
            if s == h:
                return 'continue;'
            if s == fo:
                return 'break;'
        if s == stop:
            return ''
        if s in self.emitted or s in self.active:
            self.labels.add(s)
            return 'goto %s;' % self.label(s)
        if self.ctx and s not in self.ctx[-1][2]:
            self.labels.add(s)
            self.pending.append(s)
            return 'goto %s;' % self.label(s)
        return None

    def chain_block(self, n):
        """block n is only a further compare: no statements, one
        predecessor, not a loop header, not emitted yet"""
        if not SHORT_CIRCUIT:
            return None
        b = self.f.blocks[n]
        if b.stmts or not b.term or b.term[0] != 'cond' or len(set(b.pred)) != 1 \
                or n in self.loops or n in self.emitted or n in self.active:
            return None
        if any(isinstance(x, str) or x[0] not in ('rel', 'lor', 'land') for x in (b.term[1],)):
            return None
        return b.term

    def short_circuit(self, cond, tb, fb):
        """'if (a) T; else if (b) T; ...' -> 'if (a || b) T' and the same
        for '&&': compares that lead to the same block become one condition"""
        def join(k, a, b):
            xs = (a[1] if a[0] == k else (a,)) + (b[1] if b[0] == k else (b,))
            return (k, xs)
        changed = True
        while changed:
            changed = False
            t = self.chain_block(fb)
            if t is not None and tb in (t[2], t[3]) and fb != tb:
                c2 = t[1] if t[2] == tb else negate(t[1])
                cond, fb = join('lor', cond, c2), (t[3] if t[2] == tb else t[2])
                changed = True
                continue
            t = self.chain_block(tb)
            if t is not None and fb in (t[2], t[3]) and fb != tb:
                c2 = t[1] if t[3] == fb else negate(t[1])
                cond, tb = join('land', cond, c2), (t[2] if t[3] == fb else t[3])
                changed = True
        return cond, tb, fb

    def probe(self, s, stop):
        """the jump text if a jump to s leaves the current region"""
        if self.ctx:
            h, fo, body = self.ctx[-1]
            if s == h:
                return 'continue;'
            if s == fo:
                return 'break;'
        if s == stop:
            return None
        if s in self.emitted or s in self.active or (self.ctx and s not in self.ctx[-1][2]):
            return self.jump(s, stop)
        return None

    def seq(self, b, stop, ind):
        out = []
        while b is not None and b != stop:
            if b in self.emitted:
                self.labels.add(b)
                out.append(ind + 'goto %s;' % self.label(b))
                return out
            if b in self.loops and self.loops[b] == {b} and not self.f.blocks[b].stmts \
                    and self.f.blocks[b].term and self.f.blocks[b].term[0] == 'cond' and b not in self.active:
                # busy-wait on memory that an interrupt handler changes
                _, cond, tb, fb = self.f.blocks[b].term
                if fb == b:
                    cond, tb, fb = negate(cond), fb, tb
                self.emitted.add(b)
                out.append('@%d' % b)
                out.append(ind + 'while (%s)' % self.R.cond(cond, top=True))
                out.append(ind + '\tc.poll();')
                j = self.jump(fb, stop)
                if j is not None:
                    if j:
                        out.append(ind + j)
                    return out
                b = fb
                continue
            if b in self.loops and b not in self.active:
                h, body = b, self.loops[b]
                fo = self.follow[h]
                self.active.add(h)
                self.ctx.append((h, fo, body))
                out.append('@%d' % h)
                out.append(ind + 'for (;;) {')
                inner = self.seq_block(h, None, ind + '\t')
                if '@%d' % h in inner:
                    inner.remove('@%d' % h)  # the label goes before the loop
                while inner and isinstance(inner[-1], str) and inner[-1].strip() == 'continue;':
                    inner.pop()
                out += inner
                out.append(ind + '}')
                self.ctx.pop()
                self.active.discard(h)
                if fo is None:
                    return out
                j = self.jump(fo, stop)
                if j is not None:
                    if j:
                        out.append(ind + j)
                    return out
                b = fo
                continue
            r = self.seq_block(b, stop, ind)
            out += r[0] if isinstance(r, tuple) else r
            return out
        return out

    def seq_block(self, b, stop, ind):
        """emit block b and what follows it up to stop"""
        out = []
        while True:
            if b in self.emitted:
                self.labels.add(b)
                out.append(ind + 'goto %s;' % self.label(b))
                return out
            if b in self.loops and b not in self.active:
                return out + self.seq(b, stop, ind)
            self.emitted.add(b)
            blk = self.f.blocks[b]
            out.append('@%d' % b)
            out += [ind + l for l in self.f.render_stmts(blk.stmts)]
            t = blk.term
            if t is None:
                t = ('jmp', blk.succ[0])
            if t[0] == 'ret':
                out += [ind + l for l in self.f.render_ret()]
                return out
            if t[0] == 'jmp':
                j = self.jump(t[1], stop)
                if j is not None:
                    if j:
                        out.append(ind + j)
                    return out
                b = t[1]
                if b in self.loops and b not in self.active:
                    return out + self.seq(b, stop, ind)
                continue
            # two-way branch
            cond, tb, fb = self.short_circuit(t[1], t[2], t[3])
            jt = self.probe(tb, stop)
            jf = self.probe(fb, stop) if jt is None else None
            if jt is not None or jf is not None:
                # one side leaves the region: "if (c) break;" and go on
                if jt is None:
                    cond, jt, tb, fb = negate(cond), jf, fb, tb
                out.append(('IF1', ind, cond, jt))
                j = self.jump(fb, stop)
                if j is not None:
                    if j:
                        out.append(ind + j)
                    return out
                b = fb
                if b in self.loops and b not in self.active:
                    return out + self.seq(b, stop, ind)
                continue
            m = self.ipdom.get(b)
            if m is not None and self.ctx and m not in self.ctx[-1][2] and m != self.ctx[-1][1]:
                m = None
            if m is not None and m in self.emitted:
                m = None
            yes = self.branch(tb, m, ind + '\t')
            no = self.branch(fb, m, ind + '\t')
            if not [l for l in yes if not (isinstance(l, str) and l.startswith('@'))]:
                cond, yes, no = negate(cond), no, yes
            elif single_if(yes, ind + '\t') and no and not single_if(no, ind + '\t'):
                # "if (a) { if (b) ... } else X" -> "if (!a) X else if (b) ...":
                # chains of compares stay flat
                cond, yes, no = negate(cond), no, yes
            out.append(ind + 'if (%s) {' % self.R.cond(cond, top=True))
            out += yes
            if [l for l in no if not (isinstance(l, str) and l.startswith('@'))]:
                out.append(ind + '} else {')
                out += no
            out.append(ind + '}')
            if m is None:
                return out
            j = self.jump(m, stop)
            if j is not None:
                if j:
                    out.append(ind + j)
                return out
            b = m
            if b in self.loops and b not in self.active:
                return out + self.seq(b, stop, ind)

    def loops_text(self, res):
        """for (;;) { if (c) break; ... } -> while (!c) { ... }, and
        for (;;) { ... if (c) continue; break; } -> do { ... } while (c);"""
        def is_cont(l):
            return (isinstance(l, tuple) and l[3] == 'continue;') or (isinstance(l, str) and l.strip() == 'continue;')
        k = 0
        while k < len(res):
            l = res[k]
            if isinstance(l, str) and l.strip() == 'for (;;) {':
                ind = l[:len(l) - len(l.lstrip())]
                end = k + 1
                while not (isinstance(res[end], str) and res[end] == ind + '}'):
                    end += 1
                nx = res[k + 1]
                if isinstance(nx, tuple) and nx[3] == 'break;' and nx[1] == ind + '\t':
                    res[k] = ind + 'while (%s) {' % self.R.cond(negate(nx[2]), top=True)
                    del res[k + 1]
                    if isinstance(res[k + 1], str) and res[k + 1] == ind + '}':
                        # an empty loop (a condition over several blocks):
                        # busy-wait on memory an interrupt handler changes
                        res.insert(k + 1, ind + '\tc.poll();')
                    continue
                if end - k >= 3 and isinstance(res[end - 2], tuple) and res[end - 2][3] == 'continue;' \
                        and res[end - 2][1] == ind + '\t' and res[end - 1] == ind + '\tbreak;' \
                        and not any(is_cont(x) for x in res[k + 1:end - 2]):
                    c = res[end - 2][2]
                    res[end] = ind + '} while (%s);' % self.R.cond(c, top=True)
                    del res[end - 2:end]
                    res[k] = ind + 'do {'
                    continue
            k += 1
        out = []
        for l in res:
            if isinstance(l, tuple):
                out.append('%sif (%s) %s' % (l[1], self.R.cond(l[2], top=True), l[3]))
            else:
                out.append(l)
        return out

    def branch(self, s, m, ind):
        if s == m:
            return []
        j = self.jump(s, m)
        if j is not None:
            return [ind + j] if j else []
        return self.seq(s, m, ind)

    def run(self):
        self.pending = []
        out = self.seq(0, None, '\t')
        while True:
            rest = [b for b in self.labels | set(self.pending) if b not in self.emitted]
            if not rest:
                break
            b = min(rest, key=lambda x: self.f.blocks[x].start)
            self.ctx = []
            out += self.seq(b, None, '\t')
        res = []
        for l in out:
            if isinstance(l, tuple):
                res.append(l)
                continue
            if l.startswith('@'):
                b = int(l[1:])
                if b in self.labels:
                    res.append(self.label(b) + ':')
                continue
            res.append(l)
        res = self.loops_text(res)
        # a label right before a closing brace needs a statement
        fixed = []
        for k, l in enumerate(res):
            fixed.append(l)
            if l.endswith(':') and l.startswith('L_') and (k + 1 == len(res) or res[k + 1].strip() == '}'):
                fixed.append('\t;')
        while fixed and fixed[-1].strip() == 'return;':
            fixed.pop()
        return fixed


# ---------------------------------------------------------------- output

def single_if(lines, ind):
    """the block is one if statement (with else / else if parts); block
    markers (@n) do not count, unless they turn into labels inside"""
    lines = [l for l in lines if not (isinstance(l, str) and l.startswith('@'))]
    if not lines or not isinstance(lines[0], str) or not lines[0].startswith(ind + 'if (') \
            or not lines[0].endswith('{') or lines[-1] != ind + '}':
        return False
    for l in lines[1:]:
        if not isinstance(l, str):
            if l[1] == ind:
                return False
            continue
        if l.startswith(ind) and not l.startswith(ind + '\t'):
            if l != ind + '}' and not l.startswith(ind + '} else'):
                return False
        elif not l.startswith(ind):
            return False
    return True


def flatten_else_if(body):
    """'} else { if (x) {...} }' -> '} else if (x) {...}': an else block
    whose only statement is an if (chain) loses one level of nesting"""
    def ind(l):
        return len(l) - len(l.lstrip('\t'))
    changed = True
    while changed:
        changed = False
        i = 0
        while i < len(body) - 1:
            l = body[i]
            t = ind(l)
            nx = body[i + 1]
            if l.strip() != '} else {' or ind(nx) != t + 1 or not nx.strip().startswith('if (') \
                    or not nx.rstrip().endswith('{'):
                i += 1
                continue
            k, ok = i + 2, False
            while k < len(body):
                lk = body[k]
                d = ind(lk)
                if d <= t:
                    ok = lk.strip() == '}' and d == t and body[k - 1].strip() == '}' and ind(body[k - 1]) == t + 1
                    break
                if d == t + 1 and not (lk.strip() == '}' or lk.strip().startswith('} else')):
                    break
                k += 1
            if not ok:
                i += 1
                continue
            body[i:k + 1] = [l.rstrip()[:-1] + nx.strip()] + [x[1:] for x in body[i + 2:k]]
            changed = True
        # keep scanning from the start until nothing changes
    return body


def drop_dead_results(body):
    """'v = c.call(...);' where v is never read: keep only the call (the
    flags of an interrupt nobody tests, a port read that is discarded, a
    frame whose address is not needed)"""
    assign = re.compile(r'^(\s*)([a-z]\w*) = (c\.[^;]*);(.*)$')
    count = {}
    for l in body:
        for v in re.findall(r'\b[a-z]\w*\b', l):
            count[v] = count.get(v, 0) + 1
    defs = {}
    for l in body:
        for m in re.finditer(r'(?:^\s*|;\s*)([a-z]\w*) = c\.(?:intRegs|in8|frame)\(', l):
            defs[m.group(1)] = defs.get(m.group(1), 0) + 1
    dead = {v for v, n in defs.items() if count.get(v) == n and v not in ('c', 'r')}
    if not dead:
        return body
    out = []
    for l in body:
        for v in dead:
            l = re.sub(r'(^\s*|;\s*)%s = (c\.(?:intRegs|in8|frame)\()' % v, r'\1\2', l)
        l = re.sub(r'^(\s*)(c\.frame\([^;]*\))\.off;', r'\1\2;', l)
        out.append(l)
    return out


def render_func(f):
    R = Render(f.seg)
    exit_live = set()
    if f.ret in ('ax', 'al', 'dxax'):
        exit_live.add('ax')
    if f.ret == 'dxax':
        exit_live.add('dx')
    optimise(f, exit_live)
    thread_jumps(f)
    live_in, live_out = liveness(f, exit_live)

    def rstmts(stmts):
        out = []
        k = 0
        while k < len(stmts):
            s = stmts[k]
            if s[0] == 'call' and not s[6]:
                res = []
                j = k + 1
                while j < len(stmts) and stmts[j][0] == 'set' and stmts[j][2][0] == 'cpu':
                    res.append(stmts[j])
                    j += 1
                call = render_stmt(f, R, s)
                text, _, cm = call.partition(';')
                names = {x[2][1]: x[1] for x in res}
                if set(names) <= {'ax'} and res:
                    out.append('%s = (uint16_t)%s;%s' % (names['ax'], text, cm))
                elif set(names) <= {'ax', 'dx'} and res:
                    f.need_res = True
                    out.append('res = %s;%s' % (text, cm))
                    if 'ax' in names:
                        out.append('%s = (uint16_t)res;' % names['ax'])
                    out.append('%s = (uint16_t)(res >> 16);' % names['dx'])
                else:
                    out.append(call)
                    for x in res:
                        out.append(render_stmt(f, R, x))
                k = j
                continue
            out.append(render_stmt(f, R, s))
            k += 1
        return out
    f.render_stmts = rstmts

    def rret():
        if f.ret == 'ax':
            return ['c.retW(ax);', 'return;']
        if f.ret == 'al':
            return ['c.retB((uint8_t)ax);', 'return;']
        if f.ret == 'dxax':
            return ['c.retD(((uint32_t)dx << 16) | ax);', 'return;']
        return ['return;']
    f.render_ret = rret
    em = Emitter(f, R, live_out)
    body = em.run()
    # declarations
    used = set()
    for b in f.blocks:
        for s in b.stmts:
            used |= st_uses(s) | st_defs(s)
        used |= term_uses(b.term)
    if not getattr(f, 'caller_frame', False):
        used.discard('bp')
    body = flatten_else_if(drop_dead_results(body))
    text = '\n'.join(body)
    used = {v for v in used if re.search(r'\b%s\b' % v, text)}
    decl = []
    entry = live_in[0]
    if f.uses_regs_call:
        decl.append('Regs r = c.entryRegs();')
        refs = ['&%s = r.%s' % (v, v) for v in REGVARS if v in used]
        if refs:
            decl.append('uint16_t %s;' % ', '.join(refs))
        used -= set(REGVARS)
    regs = [r for r in ('ax', 'bx', 'cx', 'dx', 'si', 'di', 'bp') if r in used]
    init = {'ax': 'R_AX', 'bx': 'R_BX', 'cx': 'R_CX', 'dx': 'R_DX', 'si': 'R_SI', 'di': 'R_DI', 'bp': 'R_BP'}
    for r in regs:
        if r in entry:
            decl.append('uint16_t %s = (uint16_t)c.entryR[%s];' % (r, init[r]))
    rest = [r for r in regs if r not in entry]
    if rest:
        decl.append('uint16_t %s;' % ', '.join('%s = 0' % r for r in rest))
    for r in ('es', 'ds', 'fs', 'gs'):
        if r in used:
            decl.append('uint16_t %s = c.cpu.s[S_%s].sel;' % (r, r.upper()))
    if f.frame is not None and re.search(r'\bbp\b', text):
        decl.append('uint16_t bp; // frame in guest memory')
    if getattr(f, 'need_res', False):
        decl.append('uint32_t res; // result of a call (dx:ax)')
    others = sorted(used - set(regs) - {'es', 'ds', 'fs', 'gs'})
    typ = {8: 'uint8_t', 16: 'uint16_t', 32: 'uint32_t'}
    bytype = {}
    for v in others:
        bytype.setdefault(typ[VARSIZE.get(v, 16)], []).append(v)
    for t in sorted(bytype):
        decl.append('%s %s;' % (t, ', '.join('%s = 0' % v for v in bytype[t])))
    lines = ['// procedure %s   (%d:%04X), derived by tools/decomp.py' % (f.name, f.seg, f.off),
             'void %s(Ctx &c) {' % f.name]
    if any('SEG' in l for l in body):
        lines.append('\tconstexpr int SEG = %d;' % f.seg)
    lines += ['\t' + d for d in decl] + body + ['}']
    return '\n'.join(lines)


def render_stmt(f, R, s):
    k = s[0]
    if k == 'set':
        v, e = s[1], s[2]
        if e[0] == 'op' and e[1] in ('+', '-') and e[2] == ('v', v) and e[3] == C(1) and VARSIZE.get(v, 16) == e[4]:
            return '%s%s;' % (v, '++' if e[1] == '+' else '--')
        if e[0] == 'op' and e[1] in ('+', '-', '|', '&', '^') and e[2] == ('v', v) and VARSIZE.get(v, 16) >= e[4]:
            return '%s %s= %s;' % (v, e[1], R.e(e[3], top=True))
        return '%s = %s;' % (v, R.sink(e) if VARSIZE.get(v, 16) == 16 else R.e(e, top=True))
    if k == 'st':
        _, size, seg, off, e = s
        val = R.sink(e)
        if seg == 'DG':
            return 'c.%s(%s, %s);' % ({8: 's8', 16: 's16', 32: 's32'}[size], R.goff(off), val)
        base, kk = off, 0
        if off[0] == 'op' and off[1] in ('+', '-') and off[3][0] == 'c':
            base, kk = off[2], off[3][1] if off[1] == '+' else -off[3][1]
        if seg == ('sel', 'SS'):
            return 'c.%s(c.ss(%s), %s, %s);' % ({8: 'wb', 16: 'ww', 32: 'wd'}[size], R.sink(base),
                                                ('-' + hexs(-kk)) if kk < 0 else hexs(kk), val)
        segt = R.e(seg) if isinstance(seg, tuple) else seg
        return 'c.%s(P(%s, %s), %s, %s);' % ({8: 'wb', 16: 'ww', 32: 'wd'}[size], segt, R.sink(base),
                                            ('-' + hexs(-kk)) if kk < 0 else hexs(kk), val)
    if k == 'setarg':
        return 'c.setArg%s(%d, %s);' % ('B' if s[2] == 8 else 'W', s[1], R.sink(s[3]))
    if k == 'call':
        _, far, seg, off, name, args, regs = s
        a = render_args(f, R, args)
        if seg != -1:
            name = shown_name(seg, off, name)
        if seg == -1:
            mod, ordn = name.split('.')
            if regs:
                return 'c.callImportRegs("%s", %s, r%s);' % (mod, ordn, ', ' + a if a != 'Args()' else '')
            return 'c.callImport("%s", %s%s);' % (mod, ordn, ', ' + a if a != 'Args()' else '')
        if name == 'SYS_RangeCheckLong':
            # reads its bounds from the caller's code segment (return address)
            return 'rangeCheck(c, SEG, r);'
        if regs:
            return 'c.callRegs(%d, 0x%04X, %s, r%s); // %s' % (seg, off, 'true' if far else 'false',
                                                             ', ' + a if a != 'Args()' else '', name)
        return 'c.call%s(%d, 0x%04X%s); // %s' % ('Far' if far else 'Near', seg, off,
                                               ', ' + a if a != 'Args()' else '', name)
    if k == 'out':
        return 'c.out8(%s, %s);' % (R.sink(s[1]), R.sink(s[2]))
    if k == 'raw':
        return s[1]
    raise Unsupported('stmt ' + k)


def render_args(f, R, args):
    out, k = [], 0
    while k < len(args):
        a = args[k]
        if a[0] == 'sel' and k + 1 < len(args):
            o = args[k + 1]
            if a[1] == 'DG':
                out.append('.p(c.ds(%s))' % R.goff(o))
            elif a[1] == 'SS':
                out.append('.p(c.ss(%s))' % R.sink(o))
            else:
                cm = f.strings.get(o[1]) if o[0] == 'c' else None
                out.append('.p(P(c.m.segSel[SEG], %s))%s' % (R.sink(o), ' /* %s */' % cm if cm else ''))
            k += 2
            continue
        out.append('.w(%s)' % R.sink(a))
        k += 1
    return 'Args()' + ''.join(out)


def detect_ret(f):
    """Pascal functions load their result from the result local right
    before the epilogue: al = byte, ax = word, dx:ax = longint/pointer"""
    res = set()
    for k, i in enumerate(f.ins):
        if i['op'] not in ('ret', 'retf'):
            continue
        j = k - 1
        while j >= 0 and (f.ins[j]['op'] in ('leave', 'pop') or f.ins[j]['txt'].startswith('mov sp, bp')):
            j -= 1
        seen = set()
        while j >= 0 and f.ins[j]['op'] in ('mov', 'les', 'xor') and f.ins[j]['ops'] and f.ins[j]['ops'][0][0] in ('r', 'r8'):
            seen.add(f.ins[j]['ops'][0][1])
            j -= 1
        if 'dx' in seen and ('ax' in seen):
            res.add('dxax')
        elif 'ax' in seen:
            res.add('ax')
        elif 'al' in seen:
            res.add('al')
    if not res:
        return None
    for r in ('dxax', 'ax', 'al'):
        if r in res:
            return r


ANY_DS = False


def main():
    global ANY_DS
    if '--any-ds' in sys.argv:
        sys.argv.remove('--any-ds')
        ANY_DS = True
    ret = None
    if '--ret' in sys.argv:
        k = sys.argv.index('--ret')
        ret = sys.argv[k + 1]
        del sys.argv[k:k + 2]
    seg, off = sys.argv[1].split(':')
    name = sys.argv[2] if len(sys.argv) > 2 else 'sub_%s_%s' % (seg, off)
    f = Func(int(seg), int(off, 16), name, ret)
    if ret is None:
        f.ret = detect_ret(f)
    print(render_func(f))
    fl = 'FAR' if f.far else 'NEAR'
    if f.exit_jump is not None:
        fl, f.pop = 'NEAR | EXIT_JUMP | NO_VERIFY', f.exit_jump
    if f.ret:
        fl += ' | ' + {'al': 'RET_AL', 'ax': 'RET_AX', 'dxax': 'RET_DXAX'}[f.ret]
    for t in sorted(f.ds_calls):
        print('// dscall: %d:%04X' % t)
    print('// register: {"%s", %d, 0x%04X, %d, %s, %s},' % (name, f.seg, f.off, f.pop, fl, name))


if __name__ == '__main__':
    try:
        main()
    except Unsupported as e:
        sys.exit('Unsupported: %s' % e)
