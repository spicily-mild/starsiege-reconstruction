#!/usr/bin/env python3
"""Probe (52nd session, 2026-11-25): for every swapped twin file (recon/twins/ in tools/swaps.txt), the split-map unit it lies in and
the units of its callers (scripts/xref.py ADDR), beside the class the twin file guessed (its 'Code from ... (twin X: CLASS::f' line).

Why: ArrayCtrlC_g::onKeyRepeat (twin, guess 0.3) was SimGui::ScrollCtrl::onKeyRepeat, and two 'EditControl' twins are Vehicle/Turret
members (W-018). A twin whose callers all sit in one other class's unit is a candidate for that class (a hint: callers may be friends,
and a small helper is called from many classes).
usage (repo root): .venv/bin/python -I scripts/probes/twin_callers.py   -> table, and tables/twin_units.csv
First run (52nd): 56 twin swaps; the stand-in class differs from the unit's class for about 15 (e.g. PaletteCtrl_4dbf80 in GuiYNButton,
SelectionSet_43760c in Flyer): fold each into the class file of its unit when that class is run (W-018). No score: a hint."""
import os, re, subprocess, collections, csv
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SM = [(int(r['start'], 16), int(r['end'], 16), r['tu']) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text']
def unit(a): return next((t for s, e, t in SM if s <= a < e), '-')
rows = []
for l in open(ROOT + '/tools/swaps.txt'):
    f = l.split()
    if l.startswith('#') or len(f) < 2 or '/twins/' not in f[0]: continue
    src = open(ROOT + '/' + f[0]).read()
    m = re.search(r'twin [^:]*?:\s*([\w:~]+)', src); guess = m.group(1) if m else '?'
    x = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/xref.py', '0x' + f[1]], capture_output=True, text=True).stdout
    units = collections.Counter(); fns = set()
    for h in x.splitlines():
        hm = re.match(r'([0-9a-f]+) c\s', h)
        if hm:
            parts = re.split(r'\s{2,}', h.strip()); units[parts[-1]] += 1
    rows.append(['0x' + f[1], f[0], guess, unit(int(f[1], 16)), '; '.join('%s:%d' % kv for kv in units.most_common(3))])
    print('%-8s %-30s %-34s in %-40s callers %s' % (f[1], os.path.basename(f[0])[:30], guess[:34], unit(int(f[1], 16))[:40],
          ', '.join('%s:%d' % kv for kv in units.most_common(3)) or 'no callers (vtable or data ref?)'))
w = csv.writer(open(ROOT + '/tables/twin_units.csv', 'w', newline=''), lineterminator='\n')
w.writerow(['addr', 'file', 'twin_source_name', 'split_unit', 'callers_units']); w.writerows(rows)
