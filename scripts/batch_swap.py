"""Bring a batch of new swaps.txt lines to a passing integration relink, parking the files that break it (one round = one
tools/check_state --m4, about 70-100 s). Candidates are the active lines of tools/swaps.txt that are not in the last commit
(`git show HEAD:tools/swaps.txt`); committed lines are never parked. Each round:
  placement check fails (delink_retail --prep-only)  -> park every candidate it names (a communal conflict: the one that keeps it)
  ILINK32 DROPPED gNN (trap 17)                      -> park the candidate whose code borders that delinked block
  shift (VERDICT not ', 0 of them outside .reloc')   -> scripts/swap_shift.py: park the candidate just before the first moved
                                                        file if it is one, else the first moved file, else the nearest earlier one
Parked lines become '# parked (batch_swap: REASON): LINE'. Stops when the relink passes or after --rounds (default 20).
It does not run --full or commit: do that after it passes (and record the parked reasons in docs/PROGRESS_LOG.md).

usage: .venv/bin/python scripts/batch_swap.py [--rounds N] [--dry-run]     (from the project root; see docs/HANDOFF_MATCHING.md §8)"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
os.chdir(ROOT)
ROUNDS = 1 if '--dry-run' in sys.argv else int(sys.argv[sys.argv.index('--rounds') + 1]) if '--rounds' in sys.argv else 20
SW = 'tools/swaps.txt'
base = {l.split()[0] for l in subprocess.run(['git', 'show', 'HEAD:' + SW], capture_output=True, text=True).stdout.splitlines()
        if l.strip() and not l.startswith('#')}

def lines(): return open(SW).read().splitlines()
def cands():                                                             # name -> (src, text address) of the active candidate lines
    out = {}
    for l in lines():
        f = l.split()
        if l.startswith('#') or not f or f[0] in base: continue
        out[os.path.basename(f[0])[:-4].lower()] = (f[0], int(f[1], 16))
    return out
def park(name, reason):
    src = cands()[name][0]; new = []
    for l in lines():
        new.append('# parked (batch_swap: %s): %s' % (reason, l) if l.split()[:1] == [src] else l)
    if '--dry-run' not in sys.argv: open(SW, 'w').write('\n'.join(new) + '\n')
    print('  parked %-22s %s' % (name, reason))
def objname(s): return os.path.basename(s).rsplit('.', 1)[0].lower()

for rnd in range(1, ROUNDS + 1):
    c = cands()
    print('round %d: %d candidates' % (rnd, len(c)), flush=True)
    r = subprocess.run(['tools/check_state', '--m4'], capture_output=True, text=True).stdout
    prep = open(M4R + '/prep.log', errors='replace').read() if os.path.exists(M4R + '/prep.log') else ''
    if re.search(r'^PREP: [1-9]', prep, re.M):
        parked = set()
        for m in re.finditer(r'^SWAP FAILED (\S+?):? (.*)$', prep, re.M):
            n, why = objname(m.group(1)), m.group(2)
            if n not in c:                                               # a committed file is named: park the candidate in the pair
                o = re.search(r'(\S+)\.obj \(', why) or re.search(r'but (\S+)\.obj', why)
                n = objname(o.group(1)) if o and objname(o.group(1)) in c else None
            if n and n in c and n not in parked: park(n, why[:110]); parked.add(n)
        if not parked: print('placement check fails only for committed files; stopping'); print(prep[-800:]); break
        continue
    log = open(M4R + '/all.log', errors='replace').read()
    v = re.search(r'^VERDICT.*$', log, re.M)
    if v and ', 0 of them outside .reloc' in v.group(0):
        print('PASS: %s' % v.group(0)[:150]); print('next: tools/check_state --full, swap_coverage.py, PROGRESS_LOG, commit'); break
    if v and 'DROPPED' in v.group(0):
        done = False
        for g in re.findall(r'(g\d+)\.obj', v.group(0)):
            m = re.search(r'^%s\.obj: text (0x[0-9a-f]+)-(0x[0-9a-f]+)' % g, log, re.M)
            if not m: continue
            lo, hi = int(m.group(1), 16), int(m.group(2), 16)
            near = sorted(c, key=lambda n: min(abs(c[n][1] - lo), abs(c[n][1] - hi)))
            if near: park(near[0], 'delinked block %s (%#x-%#x) next to it is dropped by ILINK32, trap 17' % (g, lo, hi)); done = True; break
        if done: continue
    sh = subprocess.run(['python3', '-I', 'scripts/swap_shift.py'], capture_output=True, text=True).stdout
    last = re.search(r'last swap at its retail address: (\S+)', sh); first = re.search(r'^(\S+)\s+retail (0x[0-9a-f]+) linked \S+ \(([+-]\d+)\)', sh, re.M)
    if not first: print('cannot find the culprit:\n' + sh + (v.group(0) if v else log[-600:])); break
    fn, fa, d = objname(first.group(1)), int(first.group(2), 16), first.group(3)
    ln = objname(last.group(1)) if last else None
    if last and ln not in c:                                             # a committed file grew (it now lays out a communal a
        print('STOP: %s B shift right after %s, a committed file: it grew, probably by a communal it now lays out because a candidate '
              'defines it too (trap 18). Find the communal in the map (symbols in its linked range that are not its own) and park '
              'the candidate that defines it; parking later files would only park innocent ones.' % (d, last.group(1))); break
    if ln in c: park(ln, 'last file at its retail address before a %s B shift (%s moved)' % (d, fn))
    elif fn in c: park(fn, 'first file moved by %s B' % d)
    else:
        before = [n for n in c if c[n][1] < fa]
        if not before: print('shift not caused by a candidate:\n' + sh); break
        n = max(before, key=lambda n: c[n][1]); park(n, 'nearest candidate before a %s B shift at %s' % (d, fn))
else:
    print('stopped after %d rounds' % ROUNDS)
