#!/usr/bin/env python3
"""Probe (2026-11-23): which Tribes source files that are NOT in the relink have relatives in retail 1.000 code that is still unstarted?
The other direction of scripts/tribes_relatives.py (that one starts from a class run). Why: the compile sweep (compile_coverage_all.csv)
covered the engine libraries and ONE of the 205 files of tribes/program/code; SimGui::SmackerCtrl (= Tribes FearGui::SmackerCtrl,
program/code/fearGuiSmacker.cpp) was therefore queued as Starsiege-only. A renamed class has no name to find; its strings stay.
Method: every retail function's string references (all of them, full text) against every Tribes .cpp's string literals; only rare
literals count (in at most DF Tribes files and at most RF retail functions); a file is a candidate with >= MIN distinct rare literals in
unstarted retail functions. Control: the same count for Tribes-named files that ARE swapped (true pairs), on their matching functions.
usage (repo root): .venv/bin/python -I scripts/probes/tribes_sibling_sweep.py [--min 3] [--top 60] > LOG
A candidate is a lead to read (asserts are compiled out of retail, tag names and pref names are shared): not a file match.
Result 2026-11-23: see docs/PROGRESS_LOG.md thirty-fourth session and recon/notes/tribes_sibling_sweep_2026-11-23.log."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
def arg(k, d):
    return int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
MIN, TOP, DF, RF = arg('--min', 3), arg('--top', 60), 3, 3
exe = c.load_exe(); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
ms = list(csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
def cstr(a):
    try: b = c.retail_bytes(exe, a, 160)
    except Exception: return None
    s = b.split(b'\0')[0]
    return s.decode('latin1') if 5 <= len(s) < 160 and all(32 <= x < 127 or x in (9, 10) for x in s) else None
pat = re.compile(r'0x[0-9a-f]{6}')
fstr = {}; rf = collections.Counter()
for r in ms:
    a, n = int(r['addr'], 16), int(r['size'])
    if r['status'] == 'lib' or n < 8: continue
    try: code = c.retail_bytes(exe, a, n)
    except Exception: continue
    S = set()
    for i in md.disasm(code, a):
        if i.mnemonic == 'call': continue
        for m in pat.findall(i.op_str):
            v = int(m, 16)
            if 0x6b4000 <= v < 0x760000:
                s = cstr(v)
                if s: S.add(s)
    if S:
        fstr[a] = S
        for s in S: rf[s] += 1
info = {int(r['addr'], 16): r for r in ms}
lit = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
def unesc(s):
    return s.replace('\\n', '\n').replace('\\t', '\t').replace('\\"', '"').replace('\\\\', '\\')
SKIP = ('/Tools/', '/3DMax/', '/obs/', '/Unused/', '/obsolete/')
files = {}; df = collections.Counter()
for d, _, fs in os.walk('tribes'):
    dd = d.replace('\\', '/') + '/'
    if any(k in dd for k in SKIP): continue
    for f in fs:
        if not f.lower().endswith('.cpp'): continue
        p = os.path.join(d, f); L = set()
        for line in open(p, encoding='latin1', errors='replace'):
            if line.lstrip().startswith('#include'): continue
            for m in lit.findall(line):
                s = unesc(m)
                if len(s) >= 5: L.add(s)
        files[p] = L
        for s in L: df[s] += 1
swl = [l.split()[0] for l in open('tools/swaps.txt') if l.strip() and not l.startswith('#')]
sw = {os.path.basename(x).lower() for x in swl}
byS = collections.defaultdict(list)
for a, S in fstr.items():
    for s in S: byS[s].append(a)
def score(p, want):          # distinct rare literals of file p found in retail functions of status `want`
    hit = {}; fn = set()
    for s in files[p]:
        if df[s] > DF or not (0 < rf[s] <= RF): continue
        aa = [a for a in byS[s] if info[a]['status'] == want]
        if aa: hit[s] = aa; fn.update(aa)
    return hit, fn
ctl = []                      # control: swapped Tribes-named files, literals found in MATCHING functions
for p in files:
    if os.path.basename(p).lower() in sw:
        rare = [s for s in files[p] if df[s] <= DF]
        hit, _ = score(p, 'matching'); ctl.append((len(hit), len(rare)))
have = [x for x in ctl if x[1] >= 3]
print('control (swapped Tribes files with >= 3 rare literals in the source): %d files; with >= %d found in retail: %d (%.0f%%); with 0 found: %d; '
      'median share of rare literals found %.0f%%' % (len(have), MIN, sum(1 for h, r in have if h >= MIN), 100.0 * sum(1 for h, r in have if h >= MIN) / max(len(have), 1),
      sum(1 for h, r in have if h == 0), 100 * sorted(h / r for h, r in have)[len(have) // 2] if have else 0))
print('control, swapped Tribes files with fewer than 3 rare literals (the sweep cannot see such a file): %d of %d' % (len(ctl) - len(have), len(ctl)))
lab_bytes = collections.Counter()
for r in ms:
    if r['status'] == 'unstarted': lab_bytes[r['tu']] += int(r['size'])
rows = []; seen_fn = set(); seen_lab = set()
for p in files:
    if os.path.basename(p).lower() in sw: continue
    hit, fn = score(p, 'unstarted')
    if len(hit) < MIN: continue
    labs = collections.Counter(info[a]['tu'] for a in fn)
    rows.append((len(hit), p.replace('tribes/', ''), len(fn), sum(int(info[a]['size']) for a in fn), labs, sorted(hit, key=len, reverse=True)[:3], min(fn), max(fn), fn))
rows.sort(key=lambda r: (-r[0], r[1]))
for r in rows: seen_fn |= r[8]; seen_lab |= set(r[4])
print('Tribes files not in the relink: %d; candidates (>= %d rare literals in unstarted retail functions): %d' % (sum(1 for p in files if os.path.basename(p).lower() not in sw), MIN, len(rows)))
print('  unstarted functions hit: %d, %d B (lower bound); unstarted bytes of all labels hit: %d B (upper bound; a label can be scattered)' % (
      len(seen_fn), sum(int(info[a]['size']) for a in seen_fn), sum(lab_bytes[l] for l in seen_lab)))
print('  of the labels hit: class runs %d (%d B), Tribes-named %d (%d B)' % (
      sum(1 for l in seen_lab if l.startswith('class:')), sum(lab_bytes[l] for l in seen_lab if l.startswith('class:')),
      sum(1 for l in seen_lab if not l.startswith('class:') and not l.startswith('?')), sum(lab_bytes[l] for l in seen_lab if not l.startswith('class:') and not l.startswith('?'))))
print('lits  Tribes file                                   fns  bytes  retail span          labels hit (unstarted B of label) | examples')
for r in rows[:TOP]:
    print('%4d  %-44s %4d %6d  %#x-%#x  %s | %s' % (r[0], r[1][-44:], r[2], r[3], r[6], r[7],
          '; '.join('%s (%d)' % (l.replace('class:', 'c:')[:34], lab_bytes[l]) for l, _ in r[4].most_common(3)), ' ; '.join(repr(s)[1:-1][:30] for s in r[5])))
