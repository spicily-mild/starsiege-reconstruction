"""Startup-table anchors. Run (repo root): .venv/bin/python scripts/startup_anchors.py
The 159 game INIT and 130 game EXIT records are in link order (checked: both address-increasing). Each record's function is a file's static
initializer / destructor stub; the data it touches (static objects) lies in that same file's _DATA/_BSS. Writes tables/startup_anchors.csv:
kind, idx, func, split-map unit, size, first data refs (>=0x6b4768), BSS/data classification."""
import sys, csv, bisect
sys.path.insert(0, 'scripts'); import delink
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
pe = delink.PE('data/builds/Starsiege_1000_retail.exe'); md = Cs(CS_ARCH_X86, CS_MODE_32)
recs = []; a = 0x6b4000
while True:
    t, p = pe.read(a, 2); f = pe.u32(a + 2)
    if t not in (0, 1) or not 0x401000 <= f < 0x6b4000: break
    recs.append((p, f)); a += 6
rows = [r for r in csv.DictReader(open('tables/split_map.csv')) if r['section'] == '.text']; st = [int(r['start'], 16) for r in rows]
fn = sorted((int(r['addr'], 16), int(r['size'])) for r in csv.DictReader(open('tables/function_names_retail.csv')))
fa = [x[0] for x in fn]
names = {int(r['addr'], 16): r['best_name'] for r in csv.DictReader(open('tables/function_names_retail.csv'))}
out = []
for kind, sl in (('INIT', recs[:159]), ('EXIT', recs[178:308])):
    for i, (p, f) in enumerate(sl):
        k = bisect.bisect_right(fa, f) - 1; size = fn[k][1] if fn[k][0] == f else 0
        code = pe.read(f, max(size, 64)); refs = []; calls = []
        for ins in md.disasm(code, f):
            for tok in ins.op_str.replace('[', ' ').replace(']', ' ').replace(',', ' ').split():
                if tok.startswith('0x'):
                    v = int(tok, 16)
                    if 0x6b4768 <= v < 0x846000 and v not in refs: refs.append(v)
            if ins.mnemonic == 'call' and ins.op_str.startswith('0x'): calls.append(int(ins.op_str, 16))
            if ins.mnemonic == 'ret': break
        u = rows[bisect.bisect_right(st, f) - 1]
        out.append([kind, i, hex(f), u['tu'], u['confidence'], size, names.get(f, ''), ' '.join(hex(r) for r in refs[:4]), ' '.join(hex(c) for c in calls[:3])])
with open('tables/startup_anchors.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['kind', 'idx', 'func', 'unit', 'unit_conf', 'size', 'name', 'data_refs', 'calls']); w.writerows(out)
print(len(out), 'anchors;', 'with data ref:', sum(1 for o in out if o[7]), 'named:', sum(1 for o in out if o[6]))
