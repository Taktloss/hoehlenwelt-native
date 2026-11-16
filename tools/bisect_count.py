#!/usr/bin/env python3
"""Finds the native function that changes how often a guest address is
reached in a scenario (e.g. 19:ABBA DialogRun): bisects over the
registered functions, switching halves back to the original code.
    tools/bisect_count.py SCENARIO SEG:OFF EXPECTED   (TMPDIR for saves)"""
import os, re, shutil, subprocess, sys, tempfile

scen, bp, want = sys.argv[1], sys.argv[2], int(sys.argv[3])
env0 = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', HWSAGA_DETERMINISTIC='1')
quit = tempfile.NamedTemporaryFile('w', suffix='.txt', delete=False)
quit.write('100 quit\n')
quit.close()
st = subprocess.run(['build/hwsaga', '../HW.CUE'], env=dict(env0, HWSAGA_NATIVE_STATUS='1', HWSAGA_SCRIPT=quit.name),
                    capture_output=True, text=True, timeout=60).stderr
names = [m.group(1) for m in re.finditer(r'^\[hw\]   (\w+) +\d+:[0-9A-F]+  native', st, re.M)]
os.unlink(quit.name)

def count(off):
    d = tempfile.mkdtemp()
    for f in os.listdir('tests/saves'):
        shutil.copy(os.path.join('tests/saves', f), d)
    spec = 'all' if not off else ','.join('-' + n for n in off)
    try:
        r = subprocess.run(['build/hwsaga', '../HW.CUE'], capture_output=True, text=True, timeout=900,
                           env=dict(env0, HWSAGA_NATIVE=spec, HWSAGA_BREAK=bp, HWSAGA_SAVEDIR=d, HWSAGA_SCRIPT=scen))
        n = r.stderr.count('break at')
    except subprocess.TimeoutExpired:
        n = -1
    shutil.rmtree(d)
    return n

print('all native:', count([]), 'want', want, flush=True)
cand = names  # the culprit is among these; switching all of them off is good
while len(cand) > 1:
    half = cand[:len(cand) // 2]
    n = count(half)
    print('%d off -> %d' % (len(half), n), flush=True)
    cand = half if n == want else cand[len(cand) // 2:]
print('culprit:', cand, 'alone off ->', count(cand))
