"""Classify the twin runs (scripts/twin_runs.py) for integration as partial files: what each run's retail code references.

usage: .venv/bin/python -I scripts/twin_classify.py [--all] [--csv OUT]
Per run: lit = string literals it references (bytes at the address are a printable NUL-terminated string after a NUL: owned by
the file, so the run needs a _DATA address and its pool must start dword-aligned); vpt = vptr stores (`mov [reg], imm` / `mov
[reg+off], imm` with imm in data: ctor/dtor, needs the vtable as an external); glob = other data references (externals: fine);
sw = calls into code of swapped files (callee needs its real mangled name: work/retail_relink/x.map); dl = calls into delinked code.
Class: A = no lit, no vpt (cheapest), B = vpt only, C = literals. Made 2026-11-20 (PROGRESS_LOG seventeenth (3)).
"""
import csv, sys, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
exe = c.load_exe()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
DATA_LO, DATA_HI = 0x6b4000, 0x800000
last = {}
for r in csv.DictReader(open('work/twins/results.csv')):
    last[int(r['addr'], 16)] = r
same = {a for a, r in last.items() if r['verdict'] == 'SAME-SHAPE'}
import glob
realsize = {}   # the twin jobs give each target's real size; the status table merges an unstarted function with what follows it
for f in glob.glob('work/twins/jobs/*.md'):
    for m in re.finditer(r'(?m)^## target (0x[0-9a-fA-F]+) \((\d+) B\)', open(f).read()):
        realsize[int(m.group(1), 16)] = int(m.group(2))
rows = sorted(csv.DictReader(open('tables/match_status.csv')), key=lambda r: int(r['addr'], 16))
swaps = []   # text ranges of swapped files from the last passing relink
for r in csv.DictReader(open('tables/split_verified.csv')):
    try: swaps.append((int(r['text_start'], 16), int(r['text_end'], 16)))
    except (KeyError, ValueError): pass
def in_swapped(a): return any(s <= a < e for s, e in swaps)
def is_lit(a):
    b = c.retail_bytes(exe, a - 1, 64)
    if b[0] != 0: return False
    s = b[1:].split(b'\0')[0]
    return len(s) >= 1 and all(32 <= x < 127 or x in (9, 10, 13) for x in s)
runs, i = [], 0
while i < len(rows):
    if int(rows[i]['addr'], 16) in same:
        j = i
        while j + 1 < len(rows) and int(rows[j + 1]['addr'], 16) in same: j += 1
        if not in_swapped(int(rows[i]['addr'], 16)): runs.append(rows[i:j + 1])   # skip runs already integrated
        i = j + 1
    else: i += 1
out = []
for run in runs:
    a0 = int(run[0]['addr'], 16); n = sum(int(r['size']) for r in run)
    real = sum(realsize.get(int(r['addr'], 16), int(r['size'])) for r in run)
    lit, vpt, glob, sw, dl = set(), set(), set(), set(), set()
    for ins in (i for r in run for i in md.disasm(c.retail_bytes(exe, int(r['addr'], 16), realsize.get(int(r['addr'], 16), int(r['size']))), int(r['addr'], 16))):
        if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            if a0 <= t < a0 + n: continue
            (sw if in_swapped(t) else dl).add(t); continue
        for h in re.findall(r'0x[0-9a-f]+', ins.op_str):
            v = int(h, 16)
            if not DATA_LO <= v < DATA_HI: continue
            if ins.mnemonic == 'mov' and ins.op_str.startswith('dword ptr [') and ins.op_str.endswith(h) and '[0x' not in ins.op_str:
                vpt.add(v)
            elif '[' not in ins.op_str.split(',')[-1] and is_lit(v):
                lit.add(v)
            else:
                glob.add(v)
    cl = 'C' if lit else ('B' if vpt else 'A')
    out.append(dict(cls=cl, addr=hex(a0), n=len(run), bytes=real, extent=n, lit=len(lit), vpt=len(vpt), glob=len(glob), sw=len(sw), dl=len(dl),
                    lit_first=hex(min(lit)) if lit else '', name=last[a0]['guessed_name'], tu=run[0]['tu']))
out.sort(key=lambda d: (d['cls'], -d['bytes']))
from collections import defaultdict
tot = defaultdict(lambda: [0, 0])
for d in out: tot[d['cls']][0] += 1; tot[d['cls']][1] += d['bytes']
# bytes = real code of the run's functions (job sizes); extent = status-table span (disassembled for references: may include unmatched code)
print('  '.join(f"{k}: {v[0]} runs {v[1]} B" for k, v in sorted(tot.items())), f'| swapped ranges known: {len(swaps)}')
if '--csv' in sys.argv:
    w = csv.DictWriter(open(sys.argv[sys.argv.index('--csv') + 1], 'w', newline=''), fieldnames=list(out[0])); w.writeheader(); w.writerows(out)
print(f"{'c':1} {'addr':>9} {'n':>2} {'bytes':>5} lit vpt glb sw dl name")
for d in (out if '--all' in sys.argv else [d for d in out if d['cls'] == 'A'][:30]):
    print(f"{d['cls']} {d['addr']:>9} {d['n']:2} {d['bytes']:5} {d['lit']:3} {d['vpt']:3} {d['glob']:3} {d['sw']:2} {d['dl']:2} {d['name'][:40]}")
