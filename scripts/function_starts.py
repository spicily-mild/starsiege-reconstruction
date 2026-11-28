"""Write tables/function_starts_extra.csv: function starts the table tables/match_status.csv lacks (WORK_PACKAGES §4a blocker), read by
scripts/ssdiff.py sync_relink, which splits the row at each of them (the byte total does not change, only the function count and sizes).
  confirmed : a swapped object's own public function starts strictly inside a row (scripts/missing_starts.py; 623 on 2026-11-19)
  recon_exact (0.95, since 2026-11-20): a function-exact function of an unswapped recon file (tables/second_tier.csv) inside a row
  recon_reported (0.8): added by hand from an agent's report (a start no exact function proves yet); kept by the merge
  The table is merged, not rewritten (2026-11-20): rows whose split is already in match_status stay as the record of why.
  call_target (confidence 0.9): a `call` target that lies inside a row, measured 96% precise inside swapped code
    (scripts/probes/starts_heuristic_eval.py: 150 of 157), so used outside swapped code too
  data_ref (0.9, since 2026-11-20): a code address referenced from a data section (--dataref CSV from
    scripts/probes/dataref_starts_eval.py --csv): 94.7% inside swapped code (2,788 of 2,945; 152 of the 157 misses begin with a
    prologue byte, statics the truth table merges), so a lower bound
usage: .venv/bin/python -I scripts/function_starts.py MISSING_STARTS_CSV [--dataref CSV | --no-dataref]   (the --csv output of missing_starts.py; run after check_state --full)"""
import csv, os, re, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
out = {}
if os.path.exists('tables/function_starts_extra.csv'):                    # merge (2026-11-20): rows already split in match_status stay as the record
    for r in csv.DictReader(open('tables/function_starts_extra.csv')): out[int(r['addr'], 16)] = (r['kind'], r['confidence'], r['evidence'])
for r in csv.DictReader(open(sys.argv[1])): out[int(r['addr'])] = ('confirmed', 1.0, r['obj_symbol'])
rows = sorted((int(r['addr'], 16), int(r['size']), r['status']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
starts = [r[0] for r in rows]
def inside(v):
    i = bisect.bisect_right(starts, v) - 1
    return i >= 0 and starts[i] != v and v < rows[i][0] + rows[i][1] and rows[i][2] != 'lib'
if os.path.exists('tables/second_tier.csv'):                               # recon_exact (2026-11-20): a function-exact function of an unswapped recon file
    for r in csv.DictReader(open('tables/second_tier.csv')):               # (scripts/second_tier.py) whose retail address lies inside a row
        v = int(r['addr'], 16)
        if inside(v) and out.get(v, ('',))[0] != 'confirmed': out[v] = ('recon_exact', 0.95, '%s %s' % (r['file'], r['symbol']))
exe = c.load_exe(); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for a, n, st in rows:
    if st == 'lib': continue
    for i in md.disasm(c.retail_bytes(exe, a, n), a):
        if i.mnemonic == 'call' and re.fullmatch(r'0x[0-9a-f]+', i.op_str):
            v = int(i.op_str, 16)
            if inside(v) and v not in out: out[v] = ('call_target', 0.9, 'call at %#x' % i.address)
if '--dataref' not in sys.argv and '--no-dataref' not in sys.argv:   # default since 2026-11-21: make the data_ref candidates here (one command)
    import subprocess
    subprocess.run([sys.executable, '-I', 'scripts/probes/dataref_starts_eval.py', '--csv', 'work/dataref_starts.csv'], stdout=subprocess.DEVNULL, check=True)
    sys.argv += ['--dataref', 'work/dataref_starts.csv']
if '--dataref' in sys.argv:                                               # data_ref (2026-11-20): a code address a DATA section references
    for r in csv.DictReader(open(sys.argv[sys.argv.index('--dataref') + 1])):  # (vtable slot, function table; not into a type descriptor)
        v = int(r['addr'], 16)
        if inside(v) and v not in out: out[v] = ('data_ref', 0.9, r['evidence'])
with open('tables/function_starts_extra.csv', 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['addr', 'kind', 'confidence', 'evidence'])
    for a in sorted(out): w.writerow(['%#x' % a, *out[a]])
k = [v[0] for v in out.values()]; print('%d starts: %s' % (len(out), ', '.join('%d %s' % (k.count(x), x) for x in sorted(set(k)))))
