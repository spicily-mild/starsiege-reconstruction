#!/usr/bin/env python3
r"""Probe: could any file of the relink have been compiled by the other compiler? (owner's question, 2026-11-22)

usage (repo root): .venv/bin/python -I scripts/probes/compiler_census.py [-j N] [--reuse] [--out tables/compiler_census.csv]
  --reuse  take the 5.3 objects already in work/census/CB3 (no compile; for a changed analysis)
For every active .cpp of tools/swaps.txt: the 5.2 object is the one the relink just verified (work/m4/<name>.obj, read only); the
same source is compiled with bcc32 5.3 (C:\CB3, same flags, objects in work/census/CB3). For each of the file's own functions whose
5.2 bytes stand in retail at the file's place, the two compilers' outputs are compared (scripts/vseg_funcs.py: fixups and calls out
of the function are wildcards):
  alike     both compilers give the same bytes: the function says nothing about the compiler, and is right under either
  differ    5.3 gives other bytes and that form is NOT in retail at the file's place: retail holds the 5.2 form
  both      5.3 gives other bytes but the search finds both forms (they differ only under wildcards): undecided
A file with at least one `differ` function was compiled with 5.2 in retail, unless its true source differed from ours in exactly
the way that makes 5.3 produce 5.2's bytes for our source, in every such function.
Writes one row per file and prints the totals. Run tools/check_state --full first: work/m4 must hold the verified objects.
GATE (2026-11-22): blkstrm.cpp, filrstrm.cpp and volstrm.cpp must show the differing functions compiler_compare.py --detail found
(getPosition; close, getPosition; compareItemIDs, findMatches, findMatch, openFile).
"""
import concurrent.futures, csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, tool_compare as tc
from vseg_funcs import funcs, same, found
a = sys.argv[1:]
def opt(k, d):
    if k in a:
        i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
    return d
reuse = '--reuse' in a
a = [x for x in a if x != '--reuse']
jobs = int(opt('-j', '6')); out_csv = opt('--out', ROOT + '/tables/compiler_census.csv')
OUT = ROOT + '/work/census/CB3'; os.makedirs(OUT, exist_ok=True)
swaps = []
for l in open(ROOT + '/tools/swaps.txt'):
    l = l.split('#')[0].split()
    if len(l) >= 2 and l[0].endswith('.cpp'): swaps.append((l[0], int(l[1], 16)))
inc_cache = {}
def compile53(src):
    src = ROOT + '/' + src
    stem = os.path.basename(src).rsplit('.', 1)[0]; obj = '%s/%s.obj' % (OUT, stem)
    if reuse: return obj if os.path.exists(obj) else None
    if os.path.exists(obj): os.remove(obj)
    cwd = os.path.dirname(os.path.dirname(src)); sub = os.path.basename(os.path.dirname(src))
    arg = ('code' if sub.lower() == 'code' else sub) + '\\' + os.path.basename(src)
    inc = inc_cache.setdefault(cwd, ';'.join(os.path.relpath(p, cwd) for p in c.glob_inc()))
    cmd = [c.BCC] + c.BASE.split() + ['-I' + inc, '-c', '-n' + os.path.relpath(OUT, cwd).replace('/', '\\'), arg]
    try:
        p = subprocess.run(cmd, cwd=cwd, env=dict(os.environ, BC5_DIR='C:\\CB3'), capture_output=True, text=True, timeout=900)
        open(obj[:-4] + '.log', 'w').write((p.stdout + p.stderr).replace('\r', ''))
    except subprocess.TimeoutExpired:
        pass
    return obj if os.path.exists(obj) else None
with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
    objs53 = list(ex.map(compile53, [s for s, _ in swaps]))
blob, va = tc.first_section(ROOT + '/data/builds/Starsiege_1000_retail.exe')
rows = []; tot = dict(files=0, no52=0, no53=0, fn=0, alike=0, differ=0, both=0, absent=0, b_differ_files=0, b_neutral_files=0, b_untested=0)
names_differ = []
for (src, t), o53 in zip(swaps, objs53):
    stem = os.path.basename(src).rsplit('.', 1)[0]; o52 = '%s/work/m4/%s.obj' % (ROOT, stem)
    tot['files'] += 1
    if not os.path.exists(o52):
        tot['no52'] += 1; rows.append([src, '', '', '', '', '', '', 'no 5.2 object in work/m4']); continue
    pubs, segs, fix, names = c.parse_omf(o52)
    ti = next((i for i, n in names.items() if n == '_TEXT'), None); tlen = len(segs.get(ti, b''))
    win = blob[t - va:t - va + tlen + 64]
    f2 = funcs(o52); own = [n for n, b, m in tc.functions(o52)]
    E = [n for n in own if len(f2[n][0]) - len(f2[n][1]) >= 16 and found(f2[n], win)]
    if not o53:
        tot['no53'] += 1; tot['b_untested'] += tlen
        rows.append([src, tlen, len(E), '', '', '', '', '5.3 does not compile it']); continue
    f3 = funcs(o53)
    def eq(x, y):
        """same bytes, or one is the other plus alignment padding (a virtual segment of 5.3 can carry its padding)"""
        if same(x, y): return True
        k = min(len(x[0]), len(y[0])); longer = x if len(x[0]) > k else y
        return abs(len(x[0]) - len(y[0])) <= 3 and all(b in (0x00, 0x90) for b in longer[0][k:]) and \
            same((x[0][:k], x[1]), (y[0][:k], y[1]))
    alike = [n for n in E if n in f3 and eq(f2[n], f3[n])]
    absent = [n for n in E if n not in f3]
    d = [n for n in E if n in f3 and not eq(f2[n], f3[n])]
    both = [n for n in d if found(f3[n], win)]
    differ = [n for n in d if n not in both]
    tot['fn'] += len(E); tot['alike'] += len(alike); tot['differ'] += len(differ); tot['both'] += len(both); tot['absent'] += len(absent)
    tot['b_differ_files' if differ else 'b_neutral_files'] += tlen
    names_differ += [(stem, n) for n in differ]
    rows.append([src, tlen, len(E), len(alike), len(differ), len(both), len(absent), '5.2 form in retail' if differ else 'no function tells the compilers apart'])
with open(out_csv, 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n')
    w.writerow(['file', 'text_bytes', 'functions_exact_in_retail', 'alike', 'differ_only_52_form_in_retail', 'differ_both_forms_match', 'not_in_53_object', 'verdict'])
    w.writerows(rows)
tested = tot['files'] - tot['no52'] - tot['no53']
print('%d swapped .cpp files; 5.3 compiled %d of them (%d it rejects, %d without a 5.2 object)' % (tot['files'], tested, tot['no53'], tot['no52']))
print('functions exact in retail in the tested files: %d; alike under both compilers %d; differ and only the 5.2 form is in retail %d; '
      'differ but both forms match %d; not in the 5.3 object %d' % (tot['fn'], tot['alike'], tot['differ'], tot['both'], tot['absent']))
nd = sum(1 for r in rows if r[7] == '5.2 form in retail'); nn = sum(1 for r in rows if r[7].startswith('no function'))
print('files with at least one function that only matches as 5.2 output: %d (%d B of code); files where no function tells the compilers apart: %d (%d B); '
      'files 5.3 rejects: %d (%d B)' % (nd, tot['b_differ_files'], nn, tot['b_neutral_files'], tot['no53'], tot['b_untested']))
print('functions whose 5.3 form IS in retail while the 5.2 form is not: 0 by construction (every tested function is exact as 5.2 output)')
print('table: %s' % os.path.relpath(out_csv, ROOT))
