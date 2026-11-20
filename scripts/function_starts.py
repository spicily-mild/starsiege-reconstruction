"""Write tables/function_starts_extra.csv: function starts the table tables/match_status.csv lacks (WORK_PACKAGES §4a blocker), read by
scripts/ssdiff.py sync_relink, which splits the row at each of them (the byte total does not change, only the function count and sizes).
  confirmed : a swapped object's own public function starts strictly inside a row (scripts/missing_starts.py; 623 on 2026-11-19)
  call_target (confidence 0.9): a `call` target that lies inside a row, measured 96% precise inside swapped code
    (scripts/probes/starts_heuristic_eval.py: 150 of 157), so used outside swapped code too
usage: .venv/bin/python -I scripts/function_starts.py MISSING_STARTS_CSV   (the --csv output of missing_starts.py; run after check_state --full)"""
import csv, os, re, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
out = {}
for r in csv.DictReader(open(sys.argv[1])): out[int(r['addr'])] = ('confirmed', 1.0, r['obj_symbol'])
rows = sorted((int(r['addr'], 16), int(r['size']), r['status']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
starts = [r[0] for r in rows]
def inside(v):
    i = bisect.bisect_right(starts, v) - 1
    return i >= 0 and starts[i] != v and v < rows[i][0] + rows[i][1] and rows[i][2] != 'lib'
exe = c.load_exe(); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for a, n, st in rows:
    if st == 'lib': continue
    for i in md.disasm(c.retail_bytes(exe, a, n), a):
        if i.mnemonic == 'call' and re.fullmatch(r'0x[0-9a-f]+', i.op_str):
            v = int(i.op_str, 16)
            if inside(v) and v not in out: out[v] = ('call_target', 0.9, 'call at %#x' % i.address)
with open('tables/function_starts_extra.csv', 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['addr', 'kind', 'confidence', 'evidence'])
    for a in sorted(out): w.writerow(['%#x' % a, *out[a]])
k = [v[0] for v in out.values()]; print('%d starts: %d confirmed, %d call_target' % (len(out), k.count('confirmed'), k.count('call_target')))
