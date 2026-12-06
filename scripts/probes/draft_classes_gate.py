"""Gate for scripts/draft_classes.py (2026-12-06, the 191st builder): one line per check, last line GATE PASSED or GATE FAILED (n).
usage: python3 -I scripts/probes/draft_classes_gate.py [--no-full]      (SS_WORK defaults to work/t191/draft_classes; a cold cache takes about 20 minutes)
  (a) the first build's gate: tables/functional.csv rows whose reason names register/slot/frame/-S/-s: 0 "tool wrong" (class not exact/slot/register/order
      and not explained); tables/blockers.csv 12 rows: at least 10 agree (class from the full run, (f))
  (b) --functional --check on a scratch copy of functional.csv with 3 seeds (a file that holds another function, a missing file, one statement removed):
      all 3 fail, 0 real rows fail unexplained (the explained ones are listed in EXPLAINED with the cause)
  (c) const seeds: member offset, allocation size, numeric constant changed in scratch copies of exact sendConnectInfo 0x45cecc: all class const
  (d) 0x4f0a20 reads register / operand-order
  (e) hand rows: register rows decided by hand from funcdiff -s rows: the sub must match
  (f) full run to $SS_WORK/draft_classes.csv, compared with tables/draft_classes.csv: every row whose class or sub changed, with the cause
      (--no-full skips (f) and the blockers half of (a): it reads an existing $SS_WORK/draft_classes.csv)"""
import csv, os, re, subprocess, sys, shutil
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.environ.setdefault('SS_WORK', 'work/t191/draft_classes')
W = os.path.join(ROOT, os.environ['SS_WORK'])
DC = ROOT + '/scripts/draft_classes.py'
fails = []
def run(args, timeout=3000):
    p = subprocess.run(['python3', '-I', DC] + args, capture_output=True, text=True, cwd=ROOT, timeout=timeout); return p.returncode, p.stdout
def one(src, sym, addr):
    rc, out = run(['--one', src, sym, addr]); return {l.split(None, 1)[0]: (l.split(None, 1) + [''])[1].strip() for l in out.splitlines() if l and not l.startswith('left out')}
def line(ok, text):
    print('%s %s' % ('ok  ' if ok else 'FAIL', text)); ok or fails.append(text)

# ---- scratch sources: a copy of recon/program/code as symlinks, esCSDelegate.cpp a real copy with one edit
ES = ROOT + '/recon/program/code/esCSDelegate.cpp'
SEEDS = {   # name -> (old text, new text)
    'c1': ('char pad08[0x17c - 0x8];', 'char pad08[0x17d - 0x8];'),                    # member offset (+0x17c -> +0x17d)
    'c2': ('Vector<SortPair> pairs(5);', 'Vector<SortPair> pairs(7);'),                # allocation size (5 -> 7 entries)
    'c3': ('vc->getDataBuffer(), 200)', 'vc->getDataBuffer(), 100)'),                 # numeric constant (200 -> 100)
    's3': ('   bs.write(dropInProgress);\n', ''),                                        # one statement removed
}
def seed(name):
    d = '%s/seeds/%s/program/code' % (W, name); os.makedirs(d, exist_ok=True)
    for f in os.listdir(ROOT + '/recon/program/code'):
        if f != 'esCSDelegate.cpp' and not os.path.lexists(d + '/' + f): os.symlink(ROOT + '/recon/program/code/' + f, d + '/' + f)
    t = open(ES).read(); a, b = SEEDS[name]; assert t.count(a) >= 1, name
    open(d + '/esCSDelegate.cpp', 'w').write(t.replace(a, b, 1)); return d + '/esCSDelegate.cpp'

# ---- (a) functional rows: the real check, rows to $SS_WORK/functional_check_rows.csv
real = list(csv.DictReader(open(ROOT + '/tables/functional.csv')))
rc, out = run(['--functional', '--check', '--out', W + '/functional_check_rows.csv'])
frow = {r['addr']: r for r in csv.DictReader(open(W + '/functional_check_rows.csv'))}
EXPLAINED = {'0x4214d8': 'function kept under #if 0 in PlayerManager_p3.cpp (no symbol of its size)',
             '0x421608': 'function kept under #if 0 in PlayerManager_p3.cpp',
             '0x419354': 'compiled symbol carries 29 B of two stub functions after its ret (compiled 121 B against retail 92)'}
named = [r for r in real if re.search(r'regist|slot|frame|-S|-s\b', r['reason'])]
wrong = [r['addr'] for r in named if r['addr'] in frow and frow[r['addr']]['class'] not in ('exact', 'slot', 'register', 'order') and r['addr'] not in EXPLAINED]
missing = [r['addr'] for r in named if r['addr'] not in frow and r['addr'] not in EXPLAINED]
line(not wrong and not missing, '(a1) functional.csv rows naming register/slot/frame/-S: %d, tool wrong %d (%s), no row %d (%s)' % (
    len(named), len(wrong), ' '.join(wrong), len(missing), ' '.join(missing)))
fl = [l for l in out.splitlines() if l.startswith('FAIL')]
unexpl = [l for l in fl if l.split()[1] not in EXPLAINED]
# 2026-12-06 (lead, after the verifier): the check accepts a row whose own reason explains it (`#if 0`, `check-accepted:`), so the real table
# passes (rc 0, no FAIL line) and the three explained rows are printed ACCEPTED; before, the check failed on the real table for ever.
acc = [l.split()[6] for l in out.splitlines() if l.startswith('ACCEPTED by')]
line(rc == 0 and not fl and sorted(acc) == sorted(EXPLAINED), '(b0) --functional --check on the real 93 rows: %s; failing %d, accepted by their own text %d (the explained ones: %s)' % (
    [l for l in out.splitlines() if l.startswith('functional check')][0], len(fl), len(acc), sorted(acc) == sorted(EXPLAINED)))

# ---- (b) the three seeds
SEEDROWS = [('0x5319b0', 'recon/program/code/hudMtrCtrl_p1.cpp', 'seed: file holds another function (456 B onAdd, HostDelegate::buildVehicleButtons 564 B was here)'),
            ('0x44bc58', 'recon/program/code/no_such_file_z9.cpp', 'seed: missing file'),
            ('0x45cecc', os.path.relpath(seed('s3'), ROOT), 'seed: one statement removed from sendConnectInfo')]
assert not any(r['addr'] in {x[0] for x in SEEDROWS} for r in real), 'seed addresses must not be functional.csv rows'
os.makedirs(W + '/seeds', exist_ok=True)
with open(W + '/seeds/functional_seed.csv', 'w', newline='') as fh:
    w = csv.DictWriter(fh, ['addr', 'file', 'reason', 'checked']); w.writeheader(); w.writerows(real)
    for a, f, why in SEEDROWS: w.writerow(dict(addr=a, file=f, reason=why, checked='2026-12-06 gate'))
rc, out = run(['--functional', '--check', '--list', W + '/seeds/functional_seed.csv'])
fl = {l.split()[1] for l in out.splitlines() if l.startswith('FAIL')}
sd = {x[0] for x in SEEDROWS}
line(sd <= fl and not (fl - sd - set(EXPLAINED)) and rc == 1, '(b) seeded copy: seeds failing %d of 3 (%s), real rows failing unexplained %d; %s' % (
    len(sd & fl), ' '.join(sorted(sd & fl)), len(fl - sd - set(EXPLAINED)), [l for l in out.splitlines() if l.startswith('functional check')][0]))
for l in out.splitlines():
    if l.startswith('FAIL') and l.split()[1] in sd: print('     ' + l[:200])

# ---- (c) const seeds, and the unmodified function as control
r0 = one(ES, '@ESCSDelegate@sendConnectInfo', '0x45cecc')
line(r0.get('class') == 'exact', '(c0) control sendConnectInfo unmodified: class %s' % r0.get('class'))
for n, what in (('c1', 'member offset'), ('c2', 'allocation size'), ('c3', 'numeric constant')):
    r = one(seed(n), '@ESCSDelegate@sendConnectInfo', '0x45cecc')
    line(r.get('class') == 'const', '(c) seed %s: class %s detail %s' % (what, r.get('class'), r.get('detail')))

# ---- (d) operand order
r = frow.get('0x4f0a20') or {}
line(r.get('class') == 'register' and r.get('sub') == 'operand-order', '(d) 0x4f0a20 class %s sub %s detail %s' % (r.get('class'), r.get('sub'), r.get('detail')))

# ---- (e) hand rows (funcdiff -s rows read by hand; the unchanged rows holding the registers checked too)
HAND = [('0x4c4fe0', 'swap', 'ebp<>edi in every differing row; the unchanged rows holding them are the saved-register pushes/pops only'),
        ('0x513e70', 'swap', 'edi<>esi in every differing row; unchanged rows holding them: pushes/pops only'),
        ('0x4f0df8', 'swap', 'edi<>esi in every differing row; unchanged rows holding them: pushes/pops only'),
        ('0x4ef76c', 'swap', 'edi<>esi throughout; the function ends in `ret 4` that funcdiff breaks into (bad) rows (the tool had to know that)'),
        ('0x4192dc', 'local', 'ebx<>ecx in the loop, but ecx stays ecx in the prologue (mov [esp],ecx) and in the tail (mov ecx,[0])'),
        ('0x4692b0', 'local', 'ecx>edx in two rows while edx stays edx: retail reuses edx, two registers merge'),
        ('0x4bd928', 'local', 'only `setb al / and eax,1 / test al,al` use dl/edx in retail; eax stays eax elsewhere')]
for a, sub, why in HAND:
    r = frow.get(a) or {}
    line(r.get('class') == 'register' and r.get('sub') == sub, '(e) hand %s %s -> tool %s/%s (%s)' % (a, sub, r.get('class'), r.get('sub'), why))

# ---- (f) the full run
if '--no-full' not in sys.argv:
    rc, out = run(['--out', W + '/draft_classes.csv'], timeout=6000)
    print('     ' + out.strip().splitlines()[-1][:300])
new = {(r['addr'], r['file']): r for r in csv.DictReader(open(W + '/draft_classes.csv'))}
old = {(r['addr'], r['file']): r for r in csv.DictReader(open(ROOT + '/tables/draft_classes.csv'))}
SRC_CHANGED = {   # the table was made from an object compiled before the 190th handoff commit 9398948 edited the source (git -C recon diff 8dbebbd 9398948 -- FILE)
    '0x40682c': 'source changed: 190th wrote (float)(M_PI / 36.0) for 0.0872665f in simCameraOrbit_q3.cpp, table row was const 0x3db2b8c7|0x3db2b8c2',
    '0x519350': 'source changed: simGuiHudShields.cpp lost 61 lines in 9398948 (the ctor moved out)'}
t_old = os.path.getmtime(ROOT + '/tables/draft_classes.csv')
changed = unexpl = 0
for k in sorted(set(new) | set(old)):
    n, o = new.get(k), old.get(k)
    if n and o and (n['class'], n['sub']) == (o['class'], o['sub']): continue
    changed += 1
    f = os.path.join(ROOT, k[1])
    if not n: cause = 'row no longer produced (file or symbol)'
    elif not o: cause = 'new row (was left out before)'
    elif k[0] in SRC_CHANGED: cause = SRC_CHANGED[k[0]]
    elif os.path.exists(f) and os.path.getmtime(f) > t_old: cause = 'source changed since tables/draft_classes.csv'
    elif (o['class'], n['class']) == ('register', 'register'):
        cause = {'operand-order': 'defect 3 (operand-order)', 'swap': 'defect 6 finding: prologue/epilogue and ret N saved registers skipped whole', 'local': 'detail/test change'}.get(n['sub'], '?')
    else: cause = None
    if cause is None: unexpl += 1; cause = 'UNEXPLAINED'
    print('  %s %s: %s/%s -> %s/%s  [%s]' % (k[0], os.path.basename(k[1]), o and o['class'], o and o['sub'], n and n['class'], n and n['sub'], cause))
line(unexpl == 0, '(f) full run: %d rows (table had %d), %d changed class or sub, %d without a cause' % (len(new), len(old), changed, unexpl))

# ---- (a2) blockers rows: the expected class from the 190th's report, taken from the full run (functional rows when the draft table lacks them)
EXP = {'0x556b4c': 'register', '0x5a0f18': 'slot', '0x65e618': 'slot', '0x4f830c': 'register', '0x4a33c0': 'register', '0x47b56c': 'register',
       '0x46c7dc': 'order', '0x4192dc': 'register', '0x4bf000': 'copies', '0x429e54': 'register', '0x531650': 'register', '0x53bc08': 'copies'}
byaddr = {k[0]: r for k, r in new.items()}
for a, r in frow.items(): byaddr.setdefault(a, r)
agree = [a for a, e in EXP.items() if a in byaddr and byaddr[a]['class'] == e]
line(len(agree) >= 10, '(a2) blockers rows agreeing with the hand reading: %d of 12 (needed 10); disagree: %s' % (
    len(agree), ' '.join('%s=%s' % (a, byaddr[a]['class'] if a in byaddr else 'none') for a in EXP if a not in agree)))
print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % len(fails))
sys.exit(1 if fails else 0)
