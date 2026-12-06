#!/usr/bin/env python3
"""Job file for a cheap agent (small-function line, pilot 2026-11-21): the unstarted functions of one retail range that have NO
matched twin, each with its Ghidra decompilation, its strings and callees (blockmap.py), and the one command that tests it
(scripts/try_func.py). The counterpart of scripts/twin_jobs.py (which needs a twin); the same agent (`twin-matcher`) and checker
(`scripts/twin_verify.py JOB`) work it, so results land in work/twins/results.csv and the sources in recon/twins/.

usage (repo root): .venv/bin/python -I scripts/small_jobs.py JOB START END [--max-size N] [--class NAME]
  JOB     job name, e.g. small01 (writes work/twins/jobs/JOB.md and a copy in recon/twins/jobs/JOB.md)
  START END  retail range; functions in it with status `unstarted`, at most N bytes (default 800), template instances
          (Vector<T> 48/28/152-B triples) and 8-B thunks skipped: they come with their file
  --class NAME  the class the range belongs to (RTTI size, bases, vtable and the Tribes header of the base go into the job)
Why a separate line: class runs write whole files (most yield); this line asks whether a cheap model gets small functions exact
from the decompilation alone. Its results count in the second tier until a class run or an integration pass puts them in a part.
"""
import csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
PY = ROOT + '/.venv/bin/python'
a = [x for x in sys.argv[1:]]
opt = lambda k, d: (a.pop(a.index(k) + 1), a.remove(k))[0] if k in a else d
MAXS = int(opt('--max-size', 800)); CLS = opt('--class', '')
if len(a) != 3: sys.exit(__doc__)
job, lo, hi = a[0], int(a[1], 16), int(a[2], 16)
run = lambda *c: subprocess.run(list(c), capture_output=True, text=True, errors='replace').stdout.strip()
ms = sorted((int(r['addr'], 16), int(r['size']), r['status'], r['name']) for r in csv.DictReader(open('tables/match_status.csv', errors='replace')))
tw = {r['addr']: r for r in csv.DictReader(open('recon/twins/results.csv'))} if os.path.exists('recon/twins/results.csv') else {}
funcs = [(ad, sz, nm) for ad, sz, st, nm in ms if lo <= ad < hi and st == 'unstarted' and sz <= MAXS and sz > 8
         and not (tw.get('%#x' % ad, {}).get('verdict') == 'SAME-SHAPE')]
# drop a trailing Vector<T> triple (48, 28, 152 B in a row): template instances come with their file
sizes = [f[1] for f in funcs]
for k in range(len(funcs) - 2):
    if sizes[k:k + 3] == [48, 28, 152]: funcs = funcs[:k] + funcs[k + 3:]; break
bm = {l.split()[0]: l for l in run(PY, '-I', 'scripts/blockmap.py', hex(lo), hex(hi)).splitlines() if l.strip()}
o = ['# Small-function job %s: retail %#x-%#x, %d functions, %d B (no twin: work from the decompilation)' % (job, lo, hi, len(funcs), sum(f[1] for f in funcs)), '',
     'Goal: for each target below, write C++ in `work/twins/%s/code/%s.cpp` that compiles to the same code as retail 1.000.' % (job, job),
     'Start from the Ghidra decompilation; declare a minimal class (members at the offsets the code reads, padding as `char _pad[N];`).',
     'Functions of one class are methods of that class (Borland `__fastcall`: this in eax). Strings the code prints are given below.',
     'Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/%s/code/%s.cpp SYMBOL-SUBSTRING 0xADDR SIZE`' % (job, job),
     '(SAME-SHAPE = done; DIFF or SAME-INSTRUCTIONS = not done: read the first hunk, or the line that names the differing jumps, and fix; at most 4 tries per function, then move on).',
     'Known compiler forms (docs/BORLAND_QUIRKS.md): operand order of a compare is kept; nested `if` and `&&` differ; a named copy differs',
     'from a temporary; `bool r = f();` differs from `bool r = true; if (!f()) r = false;`.',
     'Rules: never edit recon/, tools/, tables/ or docs/; no inline asm or __emit__; names you invent are guesses.',
     'When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`', '']
if CLS:
    for r in csv.DictReader(open('tables/rtti_classes_retail.csv')):
        if r['name'] == CLS:
            o += ['Class %s: %s B, bases %s, vtables %s.' % (CLS, r['size'], r['bases'], r['vtables'])]
            for b in [x.split('@')[0].split('::')[-1] for x in r['bases'].split(';') if x]:
                h = run('grep', '-rlE', r'(class|struct)\s+(DLLAPI\s+)?%s\b[^;]*$' % re.escape(b), 'tribes/darkstar', '--include=*.h').split()
                o += ['Base %s: Tribes header %s (read it for the base members and virtuals).' % (b, ', '.join(h[:2]) or 'none')]
            o += ['']
for ad, sz, nm in funcs:
    gd = run(PY, '-I', 'scripts/gfn.py', 'data/ghidra_export_retail', '%#x' % ad)
    line = bm.get('%x' % ad, '')
    o += ['## target %#x (%d B) %s' % (ad, sz, nm or ''), 'Strings and callees: `%s`' % (line.split('|', 1)[1].strip() if '|' in line else '-'),
          '```c', gd[:2500], '```', '']
os.makedirs('work/twins/jobs', exist_ok=True); os.makedirs('recon/twins/jobs', exist_ok=True)
for p in ('work/twins/jobs/%s.md' % job, 'recon/twins/jobs/%s.md' % job): open(p, 'w').write('\n'.join(o) + '\n')
print('%s: %d functions, %d B -> work/twins/jobs/%s.md (copy in recon/twins/jobs/)' % (job, len(funcs), sum(f[1] for f in funcs), job))
