"""Which new swap breaks the relink? Relinks the COMMITTED swap list plus chosen new files, about about 15 s per try (no compile, no stage 1-3).

New files (candidates) are the active lines of tools/swaps.txt that are not active in the last commit (`git show HEAD:tools/swaps.txt`).
Their objects must exist already (work/m4/NAME.obj: `scripts/port_file.py NAME` or a `tools/check_state --m4` run builds them).

usage (repo root): .venv/bin/python -I scripts/swap_bisect.py NAME...     relink committed + these candidates, print the result
                   .venv/bin/python -I scripts/swap_bisect.py --none      the committed list alone (is the base still passing?)
                   .venv/bin/python -I scripts/swap_bisect.py --auto      halve the candidates until one failing file (or a set that
                                                                          fails only together) is left; one line per try
Result per try: PASS (identical outside .reloc), or the VERDICT / ILINK32 error line. Logs: work/m4/bisect_<n>.log.
Then: `python3 -I scripts/relink_triage.py --dir work/m4/bisect` reads the last try (all.log is a copy of it).
Not while tools/check_state runs (both use work/retail_relink). Written in the eighth session (2026-11-18) after bisecting by hand."""
import os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
os.chdir(ROOT)

def active(text):
    out = []
    for l in text.splitlines():
        f = l.split('#')[0].split()
        if f and not l.startswith('#'): out.append(f)
    return out

def main(argv):
    if not argv: print(__doc__); return 2
    if os.path.exists('work/.check_state.lock'): print('tools/check_state is running (work/.check_state.lock): wait for it'); return 1
    cur = active(open('tools/swaps.txt').read())
    old = {tuple(f) for f in active(subprocess.run(['git', 'show', 'HEAD:tools/swaps.txt'], capture_output=True, text=True).stdout)}
    cand = [os.path.basename(f[0])[:-4] for f in cur if tuple(f) not in old and os.path.isfile(f[0])]
    print('%d candidate(s): %s' % (len(cand), ' '.join(cand) or '-'))
    os.makedirs(M4R + '/bisect', exist_ok=True)
    tries = [0]
    def run(names):
        tries[0] += 1; sw = M4R + '/bisect_%d.swaps' % tries[0]; log = M4R + '/bisect_%d.log' % tries[0]
        lines = [M4R + '/m_matf.obj _TEXT=64d6b0 _DATA=0'] if os.path.exists(M4R + '/m_matf.obj') else []
        for f in cur:
            n = os.path.basename(f[0])[:-4]
            if not os.path.isfile(f[0]) or (n in cand and n not in names): continue
            if not os.path.exists(M4R + '/%s.obj' % n): print('  no work/m4/%s.obj: run scripts/port_file.py %s first' % (n, n)); return None
            lines.append(M4R + '/%s.obj _TEXT=%s%s' % (n, f[1], ''.join(' ' + x if '=' in x else ' _DATA=' + x for x in f[2:])))   # [_DATA] [KEY=HEX ...]
        open(sw, 'w').write('\n'.join(lines) + '\n'); t = time.time()
        out = subprocess.run([sys.executable, '-I', 'scripts/delink_retail.py', '--swaps', sw], capture_output=True, text=True)
        txt = out.stdout + out.stderr; open(log, 'w').write(txt); open(M4R + '/bisect/all.log', 'w').write(txt)
        ok = bool(re.search(r'^VERDICT: .*, 0 of them outside \.reloc', txt, re.M))
        why = 'PASS' if ok else ' | '.join(l.strip()[:150] for l in re.findall(r'^(?:VERDICT: .*|SWAP FAILED .*| +Error: .*)$', txt, re.M)[:2]) or 'no verdict (see the log)'
        print('  try %d (%d swaps, %d s) [%s]: %s' % (tries[0], len(lines), time.time() - t, ' '.join(names) or 'committed only', why))
        return ok
    if '--none' in argv: return 0 if run([]) else 1
    if '--auto' not in argv:
        names = [a for a in argv if not a.startswith('--')]
        bad = [n for n in names if n not in cand]
        if bad: print('not a candidate (already committed, or not in tools/swaps.txt): %s' % ' '.join(bad)); return 2
        return 0 if run(names) else 1
    if not cand: print('nothing to bisect'); return 0
    if run([]) is not True: print('the committed list itself does not pass: fix that first (tools/check_state --full)'); return 1
    if run(cand): print('all candidates pass together: nothing to bisect'); return 0
    cs = list(cand)
    while len(cs) > 1:
        a, b = cs[:len(cs) // 2], cs[len(cs) // 2:]
        if run(a) is False: cs = a
        elif run(b) is False: cs = b
        else: print('fails only together: %s (each half passes)' % ' '.join(cs)); break
    else: print('breaks the relink alone: %s' % cs[0])
    print('next: python3 -I scripts/relink_triage.py --dir work/m4/bisect')
    return 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
