#!/usr/bin/env python3
"""Gate of scripts/target_sweep.py (2026-12-06, 191st; each check prints one line, the last line is GATE PASSED or GATE FAILED (n)).
usage (repo root): .venv/bin/python -I scripts/probes/target_sweep_gate.py [--scratch DIR]     (about 90 s; scratch default work/t191/target_sweep/gate)
Checks: (a1) --tier swapped --every 33: 435 functions, 0 WRONG, 0 UNKNOWN; (a2) the three seeded wrong targets of the first build (built here by
text edits of recon/ copies in the scratch folder) found with the right names; (b) the extern compareNames (a name another swapped file
defines at 0x4aedb4; the 1999 local one is at 0x530f68) is WRONG with both addresses; (b2) a swaps list that defines the name in two swapped
files reads WRONG "defined by two swapped files"; (c) displaced targets: gSaveGame.flag16f0 (retail 0x74d85c = base + 0x16f0) reads OK, the
index changed to 0x16f1 reads WRONG (the OMF displacement field is empty in Borland objects: the addend is the dword in the data, which
fixups() returns); (d) the second no-false-alarm set, --tier swapped --every 33 --start 16 (every 33rd active line from line 17): 0 WRONG;
(e) the last line of every run counts the drops ("left out:"); (f) the name truth sees data names: the sweep of a file that reaches 0x74c2dc
under another name than our records give prints INCONSISTENT with both names."""
import os, re, subprocess, sys, shutil
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
PY = ROOT + '/.venv/bin/python'; fails = 0
SC = os.path.abspath(sys.argv[sys.argv.index('--scratch') + 1] if '--scratch' in sys.argv else 'work/t191/target_sweep/gate')
CODE = SC + '/program/code'; os.makedirs(CODE, exist_ok=True); os.makedirs(SC + '/w', exist_ok=True)
def run(*a):
    env = dict(os.environ, SS_WORK=SC + '/w')
    return subprocess.run([PY, '-I', 'scripts/target_sweep.py', '--out', SC + '/out.csv'] + list(a), capture_output=True, text=True, env=env).stdout
def seed(name, src, edit):
    t = open('recon/program/code/' + src).read(); n = edit(t); assert n != t, name
    open('%s/%s.cpp' % (CODE, name), 'w').write(n); return '%s/%s.cpp' % (CODE, name)
def check(label, ok, detail=''):
    global fails
    print('%-4s %s %s' % ('ok' if ok else 'FAIL', label, detail)); fails += not ok
def left_line(o): return bool(re.search(r'^left out: .*map ', o, re.M))
# (a1) and (d)
o = run('--tier', 'swapped', '--every', '33')
m = re.search(r'tier swapped: (\d+) functions', o); u = re.search(r'unknown (\d+) ', o)
check('a1 swapped every 33: 435 functions, 0 WRONG, 0 UNKNOWN', bool(m) and m.group(1) == '435' and re.search(r'WRONG\s+0 functions', o) and u and u.group(1) == '0', (m.group(0) if m else 'no tier line') + ' ' + (re.search(r'fixups.*', o).group(0)[:90] if m else ''))
check('e  swapped: leave-out line present', left_line(o), re.search(r'^left out: .{0,60}', o, re.M).group(0) if left_line(o) else '')
o = run('--tier', 'swapped', '--every', '33', '--start', '16'); m = re.search(r'tier swapped: (\d+) functions', o)
check('d  swapped every 33 from line 17: 0 WRONG', bool(m) and re.search(r'WRONG\s+0 functions', o) is not None, m.group(0) if m else 'no tier line')
# (a2) seeds
s1 = seed('seed1', 'herc_p1f.cpp', lambda t: t.replace('stepIfDue();', 'tick();', 1) if False else t.replace('stepIfDue();', 'tick();'))
s2 = seed('seed2', 'herc_p1f.cpp', lambda t: t.replace('return Vehicle::processQuery(q)', 'return SimMovement::processQuery(q)'))
s3 = seed('seed3', 'simGuiHudChat_p3.cpp', lambda t: t.replace('if (hudChatShowAlways)', 'if (hudChatShowOverride)', 1))
for s, want in ((s1, ('Herc::tick', '0x49af74')), (s2, ('processQuery', '0x46c7dc')), (s3, ('0x6dc6f5', '0x6dc6f4'))):
    o = run('--file', s); w = [l for l in o.splitlines() if l.startswith('WRONG ')]
    check('a2 seeded wrong target ' + os.path.basename(s), bool(w) and all(x in w[0] for x in want), (w[0][:120] if w else 'no WRONG row'))
# (b) compareNames
s = seed('seed_cmp', 'hostDelegate_x1f.cpp', lambda t: t.replace('compareNames_530f68', 'compareNames'))
o = run('--file', s); w = [l for l in o.splitlines() if l.startswith('WRONG ')]
check('b  compareNames extern -> WRONG with both addresses', bool(w) and '0x4aedb4' in w[0] and '0x530f68' in w[0], w[0][-100:] if w else 'no WRONG row')
# (b2) the name defined by two swapped files
sw = SC + '/swaps_dup.txt'; L = open('tools/swaps.txt').read().rstrip('\n') + '\nrecon/program/code/fearPlugin_p1.cpp 4cedb4 6c9a74\n'; open(sw, 'w').write(L)
o = run('--file', s, '--swaps', sw); w = [l for l in o.splitlines() if l.startswith('WRONG ')]
check('b2 name defined by two swapped files -> WRONG', bool(w) and 'defined by two swapped files' in w[0] and '0x4cedb4' in w[0], w[0][-120:] if w else 'no WRONG row')
# (c) displacement
ok_ = seed('seed_disp_ok', 'vehicle_m3d.cpp', lambda t: t + '\n')
bad = seed('seed_disp_bad', 'vehicle_m3d.cpp', lambda t: t.replace('!gSaveGame.flag16f0)\n   {', '!((bool *)&gSaveGame)[0x16f1])\n   {', 1))
o = run('--file', ok_); check('c  displaced target (gSaveGame+0x16f0) right -> no WRONG', re.search(r'WRONG\s+0 functions', o) is not None and 'ok 50' in o, re.search(r'fixups.*?unknown', o).group(0) if 'fixups' in o else o[-100:])
o = run('--file', bad); w = [l for l in o.splitlines() if l.startswith('WRONG ')]
check('c  displaced target index changed -> WRONG', bool(w) and '0x74c16c' in w[0] and '0x74c16b' in w[0], w[0][-90:] if w else 'no WRONG row')
check('e  --file runs print the leave-out line', left_line(o))
# (f) data names: recon/program/code/PlayerManager.cpp reaches 0x74c2cc as _squadDefs and 0x74c2dc as _squadVehicles (our records: gSquadSlots, gSelectVehicleA)
o = run('--file', 'PlayerManager')
check('f  _squadDefs 0x74c2cc and _squadVehicles 0x74c2dc printed INCONSISTENT with our other names', all(re.search(r'^INCONSISTENT address %s .*%s.*also named there.*%s' % (a, n, w), o, re.M) for a, n, w in (('0x74c2cc', '_squadDefs', 'gSquadSlots'), ('0x74c2dc', '_squadVehicles', 'gSelectVehicleA'))), 'unknown data fixups: ' + (re.search(r'UNKNOWN data (\d+)', o).group(1) if 'UNKNOWN data' in o else '?'))
print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % fails)
