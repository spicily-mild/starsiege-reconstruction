#!/usr/bin/env python3
"""Gate of the 2026-12-06 finish of scripts/second_tier.py (--all file list, --out) and scripts/record_run.py (bare `runs` count).
usage (repo root): SS_WORK=work/t192/second_tier .venv/bin/python -I scripts/probes/second_tier_fin_gate.py [--rerun]
OLD/NEW below name the copies compared (the lead points them at the adopted tool later). The new table is made by NEW second_tier with --out
into the scratch folder (--rerun: again, about 10 minutes of compiles; without it the file of the last run is read). The old table is
tables/second_tier.csv as committed. Writes nothing outside SCRATCH. Checks, one line each:
  a  sendConnectInfo 0x45cecc is in the new table; every old row is in the new one or explained (a row lost is printed; allowed only
     when its address is now in a swapped range, i.e. a relink line was added since the old table)
  b  every ADDED recon row is exact by try_func strict (SAME-SHAPE); added twin rows are listed, not compiled (no recon file)
  c  record_run: the class_run with `runs: 1` of wg_orbit (same file simCameraOrbit as wf_orbit's row) is taken (no contradiction, one new
     row); the same record with another cell of the same report still contradicts; the three tests of scripts/probes/record_run_gate.py
     (fixture skipped 6, one cell changed = 5 contradictions + 1 skipped, keys changed = 6 new) still hold
Last line: GATE PASSED or GATE FAILED (n), then what the gate leaves out (counts)."""
import copy, csv, glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
OLD_TIER, NEW_TIER = 'scripts/second_tier.py', 'scripts/second_tier_next.py'
OLD_REC, NEW_REC = 'record_run', 'record_run_next'            # module names in scripts/
OLD_TABLE = 'tables/second_tier.csv'
SCRATCH = os.environ.get('SS_WORK', 'work/t192/second_tier').rstrip('/'); NEW_TABLE = SCRATCH + '/new.csv'
fails = 0; dropped = {'twin rows not compiled': 0, 'old rows lost, explained': 0}
def say(tag, ok, msg):
    global fails; fails += not ok; print('%s %s: %s' % (tag, 'ok' if ok else 'FAIL', msg))
if '--rerun' in sys.argv or not os.path.exists(NEW_TABLE):
    r = subprocess.run([ROOT + '/.venv/bin/python', '-I', NEW_TIER, '--out', NEW_TABLE], capture_output=True, text=True, env=dict(os.environ, SS_WORK=SCRATCH))
    print(r.stdout.strip()[:300])
rd = lambda p: {int(r['addr'], 16): r for r in csv.DictReader(open(p))}
old, new = rd(OLD_TABLE), rd(NEW_TABLE)
sw = [(int(r['text_start'], 16), int(r['text_end'], 16)) for r in csv.DictReader(open('tables/split_verified.csv'))]
lost = [a for a in old if a not in new]
bad_lost = [a for a in lost if not any(lo <= a < hi for lo, hi in sw)]
dropped['old rows lost, explained'] = len(lost) - len(bad_lost)
say('a', 0x45cecc in new and not bad_lost, 'sendConnectInfo in new table: %s; old rows %d, new rows %d, lost %d (unexplained %s)'
    % (0x45cecc in new, len(old), len(new), len(lost), [hex(a) for a in bad_lost]))
added = sorted(a for a in new if a not in old)
rec = [a for a in added if new[a]['source'] == 'recon']; tw = [a for a in added if new[a]['source'] != 'recon']; dropped['twin rows not compiled'] = len(tw)
nobad = []
for a in rec:
    r = new[a]; src = glob.glob('recon/*/code/%s.cpp' % r['file'])
    v = subprocess.run([ROOT + '/.venv/bin/python', '-I', 'scripts/try_func.py', src[0], r['symbol'], hex(a)], capture_output=True, text=True,
                       env=dict(os.environ, SS_WORK=SCRATCH)).stdout.splitlines()[:1] if src else ['NO-SOURCE']
    print('   %s %5s %-24s %s -> %s' % (hex(a), r['size'], r['file'], r['symbol'][:40], v[0] if v else '?'))
    if not v or not v[0].startswith('SAME-SHAPE'): nobad.append(hex(a))
say('b', not nobad, '%d added recon rows (%d B), try_func strict not SAME-SHAPE: %s; added twin rows (listed only): %d' % (len(rec), sum(int(new[a]['size']) for a in rec), nobad, len(tw)))
# c
def load(mod):
    m = __import__(mod); m.token_suffix = lambda name: ''; return m
def tally(m, recs, name='x'):
    n, q, l, bad, skip = m.build(recs, name); return sum(len(v) for v in n.values()) + bool(q) + bool(l), len(skip), bad
res = {}
for tag, mod in (('old', OLD_REC), ('new', NEW_REC)):
    m = load(mod)
    orb = m.parse('recon/notes/reports/wg_orbit_2026-12-03.md'); cr = [x for x in orb if x[0] == 'class_run']
    n, s, bad = tally(m, cr, 'wg_orbit')
    ch = copy.deepcopy(cr); ch[0][1]['left'] += ' (changed)'; n2, s2, bad2 = tally(m, ch, 'wg_orbit')
    # same report as an existing bare-count row: the wf_orbit record changed in one cell must contradict (its own row is in the table)
    wf = [x for x in m.parse('recon/notes/reports/wf_orbit_2026-12-03.md') if x[0] == 'class_run']; wf = copy.deepcopy(wf); wf[0][1]['left'] += ' (changed)'
    n3, s3, bad3 = tally(m, wf, 'wf_orbit')
    fx = m.parse('scripts/probes/record_run_fixture_shields.md'); t1 = tally(m, fx, 'shields')
    cc = copy.deepcopy(fx); C = {'start': 'evidence', 'blocker': 'what_differs', 'class_run': 'left', 'workaround': 'evidence', 'quirk': 'files', 'log': 'text'}
    for k, d, _ in cc: d[C[k]] += ' (changed by the gate)'
    t2 = tally(m, cc, 'shields')
    res[tag] = ((n, s, len(bad)), (n3, s3, len(bad3)), (t1[0], t1[1], len(t1[2])), (t2[0], t2[1], len(t2[2])))
o, nw = res['old'], res['new']
say('c', o[0] == (0, 0, 1) and nw[0] == (1, 0, 0) and nw[1][2] == 1 and nw[2] == (0, 6, 0) and nw[3] == (0, 1, 5) and nw[2:] == o[2:],
    '"runs: 1" (new, skipped, contradictions) old %s -> new %s (want (0,0,1) -> (1,0,0)); same-report changed cell new %s (want 1 contradiction); '
    'shields fixture new %s (want (0,6,0)), one cell changed new %s (want (0,1,5)), both equal to old: %s' % (o[0], nw[0], nw[1], nw[2], nw[3], nw[2:] == o[2:]))
print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % fails)
print('left out: %d twin rows added not compiled (no recon file), %d old rows lost but explained by a swapped range' % (dropped['twin rows not compiled'], dropped['old rows lost, explained']))
