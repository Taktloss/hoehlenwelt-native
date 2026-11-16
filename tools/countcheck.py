#!/usr/bin/env python3
"""Checks that the all-native game takes the same path as the original in
every scenario: counts how often key functions are entered (rooms loaded,
room actions, dialogues, texts, inventory changes) with HWSAGA_NATIVE=none
and =all (or a spec given as argument). Timing-tolerant shots (t*) do not
catch a native run that goes another way; these counts do.
    tools/countcheck.py [SPEC] [SCENARIO...]     (TMPDIR for the saves)"""
import concurrent.futures, glob, hashlib, json, os, re, shutil, subprocess, sys, tempfile

POINTS = {
    # (no pass-through hooks such as RoomLoop: their break fires twice natively)
    '2:3818': 'LoadRoom', '2:34B2': 'DispatchRoomAction',
    '19:76DF': 'StartDialog', '19:ABBA': 'DialogRun', '19:D62A': 'DialogRun010',
    '19:864B': 'DialogSpeakHero', '19:B2DC': 'DialogSpeakHero010',
    '22:54BE': 'PlaceSayText', '22:081C': 'InventoryAdd', '22:0849': 'InventoryRemove',
}
args = sys.argv[1:]
spec = 'all'
if args and not args[0].endswith('.txt'):
    spec = args.pop(0)
scens = args or sorted(glob.glob('tests/*.txt'))
env0 = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', HWSAGA_DETERMINISTIC='1',
            HWSAGA_BREAK=','.join(POINTS))

def counts(scen, native):
    d = tempfile.mkdtemp()
    try:
        for f in os.listdir('tests/saves'):
            shutil.copy(os.path.join('tests/saves', f), d)
        r = subprocess.run(['build/hwsaga', '../HW.CUE'], capture_output=True, text=True, timeout=1500,
                           env=dict(env0, HWSAGA_NATIVE=native, HWSAGA_SAVEDIR=d, HWSAGA_SCRIPT=scen))
        c = {}
        for m in re.finditer(r'break at seg(\d+):([0-9A-F]+)', r.stderr):
            k = '%s:%s' % (m.group(1), m.group(2))
            c[k] = c.get(k, 0) + 1
        return c
    except subprocess.TimeoutExpired:
        return None
    finally:
        shutil.rmtree(d)

def original(scen):
    # the original's counts depend only on the scenario (and the saves):
    # cached in TMPDIR like bisect_run.sh's reference shots
    h = hashlib.sha1(open(scen, 'rb').read() + ','.join(POINTS).encode())
    for f in sorted(os.listdir('tests/saves')):
        h.update(open(os.path.join('tests/saves', f), 'rb').read())
    cache = os.path.join(tempfile.gettempdir(), 'hwsaga-counts-%s.json' % h.hexdigest()[:16])
    try:
        return json.load(open(cache))
    except (OSError, ValueError):
        pass
    c = counts(scen, 'none')
    if c is not None:
        json.dump(c, open(cache, 'w'))
    return c

def check(scen):
    a, b = original(scen), counts(scen, spec)
    if a is None or b is None:
        return scen, ['timeout (%s)' % ('original' if a is None else 'native')]
    diff = ['%s %d/%d' % (POINTS.get(k, k), a.get(k, 0), b.get(k, 0))
            for k in POINTS if a.get(k, 0) != b.get(k, 0)]
    return scen, diff

bad = 0
with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
    for scen, diff in ex.map(check, scens):
        print('%-24s %s' % (scen, 'same' if not diff else 'DIFF ' + ', '.join(diff)), flush=True)
        bad += bool(diff)
print('OK' if not bad else 'FAILED (original/native)')
