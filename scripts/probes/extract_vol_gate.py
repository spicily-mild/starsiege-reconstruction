#!/usr/bin/env python3
"""Gate for scripts/extract_vol.py: run an older copy and the current one on every loose *.vol under the given roots and
compare. Prints one table: volumes, same output, differing (with the reason), errors of each.

usage: python3 -I scripts/probes/extract_vol_gate.py OLD_EXTRACT_VOL.py ROOT [ROOT ...]
Same output = the same _index.csv rows in the first four columns and the same bytes for every file both wrote.
Expected differences: members that shared a base name (the old copy overwrote one with the other), and the error text.
Result 2026-11-28 (old = the version of c1b464e): see the docstring of scripts/extract_vol.py.
"""
import sys, os, subprocess, tempfile, csv, hashlib, collections

old, roots = sys.argv[1], sys.argv[2:]
new = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'extract_vol.py')


def run(tool, vol, out):
    r = subprocess.run([sys.executable, '-I', tool, vol, out], capture_output=True, text=True, timeout=300)
    idx = os.path.join(out, '_index.csv')
    rows = []
    if os.path.exists(idx):
        rows = [tuple(x[:4]) for x in list(csv.reader(open(idx, encoding='latin-1')))[1:]]
    files = {f: hashlib.sha256(open(os.path.join(out, f), 'rb').read()).hexdigest()
             for f in os.listdir(out) if f != '_index.csv'} if os.path.isdir(out) else {}
    err = (r.stderr.strip().splitlines() or [''])[-1][:110] if r.returncode else ''
    return r.returncode, rows, files, err


vols, seen = [], set()
for root in roots:
    for dp, dn, fn in os.walk(root):
        for f in fn:
            if f.lower().endswith('.vol'):
                p = os.path.join(dp, f)
                try:
                    h = hashlib.sha256(open(p, 'rb').read()).hexdigest()
                except OSError:
                    continue
                if h not in seen:
                    seen.add(h); vols.append(p)
tally = collections.Counter()
notes = []
for v in vols:
    with tempfile.TemporaryDirectory() as t:
        a = run(old, v, os.path.join(t, 'a')); b = run(new, v, os.path.join(t, 'b'))
    if a[0] == 0 and b[0] == 0:
        common = set(a[2]) & set(b[2])
        same = a[1] == b[1] and all(a[2][f] == b[2][f] for f in common)
        dup = len({os.path.basename(r[0].replace('\\', '/')).lower() for r in a[1]}) < len(a[1])
        if same and set(a[2]) == set(b[2]):
            tally['same'] += 1
        elif same and dup:
            tally['same, plus files the old copy overwrote (shared base name)'] += 1
            notes.append(('dup', v, len(b[2]) - len(a[2])))
        else:
            tally['DIFFERENT'] += 1; notes.append(('DIFF', v, ''))
    elif a[0] and b[0]:
        tally['both refuse'] += 1; notes.append(('refuse', v, b[3]))
    else:
        tally['ONE REFUSES'] += 1; notes.append(('ONE', v, f'old {a[3]!r} new {b[3]!r}'))
print('distinct volumes', len(vols))
for k, n in tally.most_common():
    print(f'  {n:5d}  {k}')
kinds = collections.Counter(n[2].split(':')[0] + ':' + n[2].split(':')[1][:30] if n[0] == 'refuse' and ':' in n[2] else n[0]
                            for n in notes)
for k, n in kinds.most_common():
    print(f'  refusals/notes: {n:4d}  {k}')
for n in notes:
    if n[0] in ('DIFF', 'ONE', 'dup') or n[2].startswith('truncated'):
        print(' ', n[0], n[1][-90:], n[2])
