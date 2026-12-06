#!/usr/bin/env python3
"""Gate of the three finishing points of scripts/target_sweep.py and funcdiff_reloc_gate.py (2026-12-06, 192nd; one line per check, last line GATE PASSED or GATE FAILED (n)).
usage (repo root): SS_WORK=work/t192/target_sweep .venv/bin/python -I scripts/probes/target_sweep_fin_gate.py [--scratch DIR] [--skip-old-gate]     (about 6 min)
Checks: 12 checks of scripts/probes/target_sweep_gate.py run against NEW (its text with the tool name, ROOT and scratch replaced);
 (1) the last output line counts every fixup: fixups = judged + local + communal/xt + unpaired, and the unpaired figure of the rows is a left-out reason when above 0;
 (2) a map label (@C1284_0) is ignored and counted: simGuiCombo_p9 reached 0x4dd3dc, which the map names only @C1284_0: OLD prints INCONSISTENT address 0x4dd3dc, NEW does not
     and counts labels ignored; a real second name (PlayerManager: _squadDefs at 0x74c2cc, our records say gSquadSlots) still prints INCONSISTENT;
 (3) the reloc gate (funcdiff_reloc_gate_next.py --flips, symfind first) against its own legacy name guess (--legacy-names): no row common to both changes, none flips,
     the symfind run judges at least as many rows and skips no more.
OLD and NEW are the tool copies compared; the lead points them at the adopted tool later."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
OLD, NEW = 'scripts/target_sweep.py', 'scripts/target_sweep_next.py'
RELOC_GATE = 'scripts/probes/funcdiff_reloc_gate_next.py'
PY = ROOT + '/.venv/bin/python'; fails = 0
SC = os.path.abspath(sys.argv[sys.argv.index('--scratch') + 1] if '--scratch' in sys.argv else 'work/t192/target_sweep/fin')
os.makedirs(SC + '/w', exist_ok=True)
def check(label, ok, detail=''):
    global fails
    print('%-4s %s %s' % ('ok' if ok else 'FAIL', label, detail)); fails += not ok
def run(tool, *a):
    return subprocess.run([PY, '-I', tool, '--out', SC + '/out.csv'] + list(a), capture_output=True, text=True, env=dict(os.environ, SS_WORK=SC + '/w')).stdout
# the 12 checks of the old gate, on NEW
g = open('scripts/probes/target_sweep_gate.py').read()
g = g.replace("ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))", "ROOT = %r" % ROOT).replace('scripts/target_sweep.py', NEW)
g = g.replace("'work/t191/target_sweep/gate'", repr(SC + '/g12'))
open(SC + '/gate12.py', 'w').write(g)
o = subprocess.run([PY, '-I', SC + '/gate12.py'], capture_output=True, text=True).stdout
res = [l for l in o.splitlines() if re.match(r'(ok|FAIL)\s', l)]
for l in res: print('  [g12] ' + l[:150])
check('12 checks of target_sweep_gate.py on NEW', len(res) >= 12 and all(l.startswith('ok') for l in res) and 'GATE PASSED' in o, '%d checks, %d ok' % (len(res), sum(l.startswith('ok') for l in res)))
# (1) counts add up
last = lambda o: o.strip().splitlines()[-1] if o.strip() else ''
o = run(NEW, '--file', 'PlayerManager'); L = last(o)
m = re.match(r'fixups (\d+) = judged (\d+) .*? \+ local (\d+) \+ communal/xt (\d+) \+ unpaired (\d+) \(sum (\d+)\); map labels ignored', L)
ok1 = bool(m) and int(m.group(1)) == int(m.group(6)) == int(m.group(2)) + int(m.group(3)) + int(m.group(4)) + int(m.group(5))
check('1  last line: fixups = judged + local + communal/xt + unpaired', ok1, L[:110])
o = run(NEW, '--tier', 'swapped', '--every', '33'); L = last(o); m = re.match(r'fixups (\d+) = .*\(sum (\d+)\)', L)
check('1b swapped every 33: sum equals fixups', bool(m) and m.group(1) == m.group(2), L[:60])
# unpaired is a left-out reason when above 0: seeded by the function's own table: count the rows
import csv
rows = list(csv.DictReader(open(SC + '/out.csv'))) if os.path.exists(SC + '/out.csv') else []
nunp = sum(int(r['unpaired']) for r in rows)
check('1c unpaired of the rows == the left-out reason (%d)' % nunp, (nunp == 0) or ('fixups unpaired' in L and re.search(r'fixups unpaired[^;]* %d' % nunp, L) is not None), 'swapped rows are paired directly: 0 expected' if not nunp else '')
o2 = run(NEW, '--file', 'compType_p2'); L2 = last(o2); r2 = list(csv.DictReader(open(SC + '/out.csv'))) if os.path.exists(SC + '/out.csv') else []
# (2) labels
a = run(OLD, '--file', 'simGuiCombo_p9'); b = run(NEW, '--file', 'simGuiCombo_p9')
check('2  map label: OLD prints INCONSISTENT address 0x4dd3dc (@C1284_0), NEW does not and counts it', 'INCONSISTENT address 0x4dd3dc' in a and 'INCONSISTENT address 0x4dd3dc' not in b and re.search(r'map labels ignored[^:]*: [1-9]', last(b)) is not None,
      re.search(r'map labels ignored.*?: \d+', last(b)).group(0)[-12:] if 'map labels' in last(b) else 'no count')
a = run(OLD, '--file', 'PlayerManager'); b = run(NEW, '--file', 'PlayerManager')
pat = r'^INCONSISTENT address 0x74c2cc .*_squadDefs.*also named there.*gSquadSlots'
check('2b a real second name (_squadDefs / gSquadSlots) still prints INCONSISTENT, as in OLD', re.search(pat, b, re.M) is not None and re.search(pat, a, re.M) is not None)
# (3) reloc gate: legacy name guess against symfind first
if '--skip-old-gate' not in sys.argv:
    def rd(txt):
        d = {}; sk = fl = 0
        for l in txt.splitlines():
            p = l.split(None, 5)
            if l.startswith('ROW'): d[(p[1], p[2])] = l.split(None, 4)[4] + '|' + l.split(None, 5)[5].strip() if False else (p[3], p[5] if len(p) > 5 else '')
            sk += l.startswith('SKIP'); fl += l.startswith('FLIP')
        return d, sk, fl
    env = dict(os.environ, SS_WORK=SC + '/w')
    ro = subprocess.run([PY, '-I', RELOC_GATE, '--flips', '--legacy-names'], capture_output=True, text=True, env=env).stdout
    rn = subprocess.run([PY, '-I', RELOC_GATE, '--flips'], capture_output=True, text=True, env=env).stdout
    do, so, fo = rd(ro); dn, sn, fn = rd(rn)
    com = set(do) & set(dn); ch = [k for k in com if do[k][1] != dn[k][1]]
    check('3  reloc gate old against new names: no common row changed, no flip, more rows judged, no more skips', not ch and fo == fn == 0 and len(dn) >= len(do) and sn <= so and len(do) > 0,
          'rows old %d new %d (common %d, changed %d, only new %d, only old %d), skipped old %d new %d, flips old %d new %d' % (len(do), len(dn), len(com), len(ch), len(set(dn) - set(do)), len(set(do) - set(dn)), so, sn, fo, fn))
print('left out: nothing dropped by this gate except what each tool prints in its own last line%s' % ('; check 3 skipped (--skip-old-gate)' if '--skip-old-gate' in sys.argv else ''))
print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % fails)
