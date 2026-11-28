"""Precision/recall of blockmap's `MORE STARTS?` heuristic (ret + nop padding + dword boundary + no jump across) against the ground
truth of scripts/missing_starts.py (--csv file). Variants: dword-aligned only (blockmap), and any alignment after ret/padding.
usage: .venv/bin/python -I scripts/probes/starts_heuristic_eval.py work/probe/missing_starts.csv"""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
truth = {int(r['addr']) for r in csv.DictReader(open(sys.argv[1]))}
rowsin = {int(r['addr'], 16): int(r['size']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')) if r['status'] == 'matching' and r['model'] == 'integration-relink'}   # every row inside swapped code
exe = c.load_exe(); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def cands(a, n, align):
    code = c.retail_bytes(exe, a, n); ins = list(md.disasm(code, a)); jumps = []; out = []
    for i in ins:
        if i.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', i.op_str): jumps.append((i.address, int(i.op_str, 16)))
    for i in ins:
        if i.mnemonic != 'ret': continue
        k = i.address + i.size
        while k < a + n and code[k - a] in (0x90, 0xcc): k += 1
        if a < k < a + n and (not align or k % 4 == 0) and not any((f < k) != (t < k) for f, t in jumps): out.append(k)
    return out
for align in (True, False):
    got = set()
    for a, n in rowsin.items(): got.update(cands(a, n, align))
    tp = len(got & truth); print('dword-aligned only' if align else 'any alignment      ', 'candidates', len(got), 'true', tp, 'precision %.0f%%' % (100 * tp / max(1, len(got))), 'recall %.0f%% of %d' % (100 * tp / len(truth), len(truth)))

# ---- second signal: call targets and data pointers that land INSIDE a table row (not on a row start)
allrows = sorted((int(r['addr'], 16), int(r['size'])) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
import bisect
starts = [a for a, n in allrows]
def inside(v):
    i = bisect.bisect_right(starts, v) - 1
    return i >= 0 and starts[i] != v and v < allrows[i][0] + allrows[i][1]
calls = set()
for a, n in allrows:
    for i in md.disasm(c.retail_bytes(exe, a, n), a):
        if i.mnemonic in ('call', 'jmp') and re.fullmatch(r'0x[0-9a-f]+', i.op_str):
            v = int(i.op_str, 16)
            if i.mnemonic == 'call' and inside(v): calls.add(v)
dsec = next(x for x in exe.secs if x[0] == '.data') if hasattr(exe, 'secs') else None
ptrs = set()
import struct
try:
    raw = c.retail_bytes(exe, 0x6b4000, 0x760000 - 0x6b4000)
    for k in range(0, len(raw) - 3, 4):
        v = struct.unpack_from('<I', raw, k)[0]
        if 0x401000 <= v < 0x6b4000 and inside(v): ptrs.add(v)
except Exception as e: print('data scan failed', e)
sw = sorted(rowsin.items())
def inswapped(v):
    i = bisect.bisect_right([a for a, n in sw], v) - 1
    return i >= 0 and v < sw[i][0] + sw[i][1]
calls = {v for v in calls if inswapped(v)}; ptrs = {v for v in ptrs if inswapped(v)}
aligned = set(); [aligned.update(cands(a, n, True)) for a, n in rowsin.items()]
anyal = set(); [anyal.update(cands(a, n, False)) for a, n in rowsin.items()]
for nm, got in (('call targets', calls), ('calls & ret-pad4', calls & aligned), ('ptrs & ret-pad4', ptrs & aligned), ('ret-pad4 only', aligned),
                ('calls | (ptrs & ret-pad4)', calls | (ptrs & aligned)), ('calls | ptrs&anyalign', calls | (ptrs & anyal)), ('calls | ret-pad4', calls | aligned)):
    tp = len(got & truth); print('%-26s' % nm, 'candidates', len(got), 'true', tp, 'precision %.0f%%' % (100 * tp / max(1, len(got))), 'recall %.0f%% of %d' % (100 * tp / len(truth), len(truth)))
