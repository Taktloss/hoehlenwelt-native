#!/usr/bin/env python3
# Derives the table in src/native/rooms.cpp (CaveOverviewAction, 13:1A32)
# from the disassembly: runs the original's compare chain for every
# (position FC29, verb, action) and prints the walk-to moves plus all other
# non-default effects.
#   tools/fn.sh 13:1A32 > /tmp/r5.asm; tools/derive_overview.py /tmp/r5.asm
import sys,re,json
ins=[]
for line in open(sys.argv[1]):
    m=re.match(r'\s+13:([0-9A-F]+)\s+[0-9a-f]+\s+(\S+)\s*([^;]*)(;.*)?',line)
    if m: ins.append((int(m.group(1),16),m.group(2),m.group(3).strip(),(m.group(4) or '').strip('; ')))
idx={a:i for i,(a,_,_,_) in enumerate(ins)}
def tgt(s): return idx[int(s.split('_')[-1],16)]
def num(s): return int(s,0)
consts={'al':set(),'ax':set()}
def run(st,verb,act):
    al=ax=None; i=0; pushes=[]; eff=[]; di=None
    while True:
        a,op,arg,cm=ins[i]
        if op=='mov' and arg.startswith('al, byte ptr [0xfc29]'): al=st
        elif op=='mov' and arg=='ax, word ptr [g_verb]': ax=verb
        elif op=='mov' and arg=='ax, word ptr [g_action]': ax=act
        elif op=='mov' and arg.startswith('di,'): di=(num(arg.split(',')[1]),cm)
        elif op=='mov' and arg.startswith('byte ptr ['):
            dst,v=arg[10:].split('],'); eff.append(('w8',dst,num(v)))
        elif op=='cmp':
            r,v=arg.split(','); flags=((al if r=='al' else ax),num(v))
        elif op in('je','jne'):
            x,v=flags
            if (x==v)==(op=='je'): i=tgt(arg); continue
        elif op=='jmp': i=tgt(arg); continue
        elif op=='push':
            if arg=='cs': pass
            elif arg=='di': pushes.append(('str',)+di)
            elif arg=='bp': pass
            else: pushes.append(num(arg))
        elif op=='callf': eff.append(('call',arg,tuple(pushes))); pushes=[]
        elif op=='retf': return tuple(eff)
        elif op in('mov','leave') and arg in('bp, sp',''): pass
        else: raise Exception((hex(a),op,arg))
        i+=1
verbs=[1,4,0x63,0x7777]; acts=list(range(0x10,0x20))+[0x7777]
out={}
for st in range(256):
    for v in verbs:
        for ac in acts:
            out[(st,v,ac)]=run(st,v,ac)
DR = (('call', 'DefaultResponse', ()),)
for (st, v, ac), e in sorted(out.items()):
    if e in ((), DR):
        continue
    if v == 0x63 and len(e) == 3 and e[0] == ('w8', '0xfc2e', st) and e[1] == ('w8', 'g_leaveRoom', 1) \
            and e[2][:2] == ('w8', '0xfc29'):
        print('move  %02X %02X -> %02X' % (st, ac, e[2][2]))
    else:
        print('other %02X verb %X act %X:' % (st, v, ac), e)
