#!/usr/bin/env python3
"""Gate for scripts/swap_preflight.py (2026-12-06, 191st): three failed lines of the 190th session and the no-false-alarm sweep.
[2026-12-06, after the tools were adopted: NEW is scripts/X.py, OLD is scripts/X_old.py, which is not in the repository: `git show ddc9ffab:scripts/X.py > scripts/X_old.py` for X in swap_preflight.]

usage (repo root): python3 -I scripts/probes/preflight_next_gate.py [a b c d ...]      (default all; about 15 minutes, (b) is most of it)
Writes only under work/t191/preflight/gate/ (fixtures, objects); reads recon/, tools/swaps.txt, work/m4, work/retail_relink.
  (a) F1 hostDelegate_x1f with the extern named compareNames (not _530f68), line `5319b0 6e29d1 DATAEND=6e29e0`: FAIL, `bound elsewhere`,
      both addresses (0x530f68, 0x4aedb4) and the owning file; F2 the committed file, line `5319b0 6e29d1`: FAIL, `give DATAEND=6e29e0`;
      F3 snowfall_p2a with processArguments (work/t190/lead/snow/..., line `54b440 6e6fdc DATAEND=6e7000`): FAIL `order` against snowfall_p2b;
      and the committed lines (x1f with DATAEND, the committed snowfall_p2a line): PASS. The fixtures run against a copy of tools/swaps.txt
      without their own line (SS_SWAPS), the real list is never touched.
  (b) every 15th active line of tools/swaps.txt, old tool and new tool: the same first line; every difference is listed (a line that is in
      the passing relink and FAILS in the new tool is a false alarm and counts against the gate; one that fails in both is a finding).
  (c) the old gate's cases G1-G4 (scripts/probes/swap_preflight_gate.py) give the same SCORE line on the old and the new tool (G5 is covered by (b)).
  (d) median time per line of (b): new not more than 25 percent above old.
Last line GATE PASSED or GATE FAILED (n)."""
import os, re, subprocess, sys, time, statistics, concurrent.futures as cf
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); sys.path.insert(0, ROOT + '/scripts/probes')
G = ROOT + '/work/t191/preflight/gate'
OLD = ROOT + '/scripts/swap_preflight_old.py'; NEW = ROOT + '/scripts/swap_preflight.py'
SNOW = ROOT + '/work/t190/lead/snow/program/code/snowfall_p2a.cpp'

def run(tool, args, swaps=None, out=None):
    env = dict(os.environ, SS_PF_OUT=out or 'work/t191/preflight/gate/out')
    if swaps: env['SS_SWAPS'] = swaps
    else: env.pop('SS_SWAPS', None)
    t = time.time(); p = subprocess.run([sys.executable, '-I', tool] + args, capture_output=True, text=True, cwd=ROOT, env=env)
    return p.stdout + p.stderr, time.time() - t

def without(name, key):
    os.makedirs(G, exist_ok=True); p = '%s/swaps_%s.txt' % (G, name)
    open(p, 'w').write(''.join(l for l in open(ROOT + '/tools/swaps.txt', errors='replace') if key not in l.split('#')[0]))
    return p

def fixture(name, src, edit=None):
    d = '%s/%s/program/code' % (G, name); os.makedirs(d, exist_ok=True); p = d + '/' + os.path.basename(src)
    t = open(src).read(); open(p, 'w').write(edit(t) if edit else t); return p

def main(argv):
    want = set(argv) or {'a', 'b', 'c', 'd'}; fails = 0; tl = {'old': [], 'new': []}
    if 'a' in want:
        x1f = ROOT + '/recon/program/code/hostDelegate_x1f.cpp'
        cases = [
            ('F1 name clash', fixture('f1', x1f, lambda t: t.replace('compareNames_530f68', 'compareNames')), ['5319b0', '6e29d1', 'DATAEND=6e29e0'], 'hostDelegate_x1f',
             [r'^PREFLIGHT FAIL', r'reason: external bound elsewhere: .*0x530f68.*0x4aedb4 \(recon/program/code/fearPlugin_p1\.cpp\)']),
            ('F2 last dword', fixture('f2', x1f), ['5319b0', '6e29d1'], 'hostDelegate_x1f', [r'^PREFLIGHT PASS \(1 WARNING\)', r'WARNING \(trap 17.*tail dword: .*give DATAEND=6e29e0']),
            ('F3 data order', fixture('f3', SNOW), ['54b440', '6e6fdc', 'DATAEND=6e7000'], 'snowfall_p2a',
             [r'^PREFLIGHT FAIL', r'reason: order: .*snowfall_p2b\.cpp']),
        ]
        for name, src, a, key, rx in cases:
            out, dt = run(NEW, [src] + a, without(name.split()[0], key)); miss = [r for r in rx if not re.search(r, out, re.M)]
            print('(a) %s: %s (%.1f s)%s' % (name, 'answer as wanted (FAIL; F2: PASS with the trap-17 WARNING)' if not miss else 'MISS', dt, ''.join('\n      not found: ' + r for r in miss) + ('\n      ' + out.splitlines()[0][:150] if miss else '')))
            fails += bool(miss)
        import swap_preflight as sp
        for no, line, src, t, pl in sp.swaps_lines():
            if src.endswith(('hostDelegate_x1f.cpp', 'snowfall_p2a.cpp')):
                out, dt = run(NEW, line.split()); ok = out.startswith('PREFLIGHT PASS'); fails += not ok
                print('(a) committed line %d `%s`: %s (%.1f s)%s' % (no, line, 'PASS as wanted' if ok else 'MISS', dt, '' if ok else '\n      ' + out.splitlines()[0][:150]))
    if 'b' in want:
        import swap_preflight as sp
        lines = sp.swaps_lines()[::15]; res = {}
        def one(L):
            no, line, src, t, pl = L; a = line.split()
            o, dto = run(OLD, a, out='work/preflight'); n, dtn = run(NEW, a)
            return no, line, o, dto, n, dtn
        with cf.ThreadPoolExecutor(3) as ex: rs = list(ex.map(one, lines))
        diff = 0; bothfail = []; nfail = 0
        for no, line, o, dto, n, dtn in rs:
            tl['old'].append(dto); tl['new'].append(dtn)
            po, pn = o.startswith('PREFLIGHT PASS'), n.startswith('PREFLIGHT PASS')
            if not po and not pn: bothfail.append((no, line, [l.strip() for l in o.splitlines() if l.startswith('  reason')][:2]))
            if po != pn:
                diff += 1; print('(b) DIFFERENT line %d `%s`: old %s, new %s' % (no, line, 'PASS' if po else 'FAIL', 'PASS' if pn else 'FAIL'))
                for l in n.splitlines():
                    if l.startswith('  reason'): print('      new ' + l.strip()[:260])
                if not pn: nfail += 1
        for no, line, why in bothfail: print('(b) fails in BOTH (finding) line %d `%s`: %s' % (no, line, ' | '.join(w[:150] for w in why)))
        print('(b) %d lines (every 15th of %d): %d differ, %d of them new-only FAIL (false alarms), %d fail in both' % (len(lines), len(sp.swaps_lines()), diff, nfail, len(bothfail)))
        fails += nfail
    if 'c' in want:
        import swap_preflight_gate as og, io, contextlib
        sc = {}
        for lab, tool in (('old', OLD), ('new', NEW)):
            og.TOOL = [sys.executable, '-I', tool]; og.GATE = G + '/oldgate_' + lab; b = io.StringIO()
            with contextlib.redirect_stdout(b): og.main(['G1', 'G2', 'G3', 'G4'])
            sc[lab] = b.getvalue().strip().splitlines()[-1]
        print('(c) old gate G1-G4 (G2 and G4 are stale against today\'s list: lines merged since 2026-11-30): old tool `%s`, new tool `%s`: %s' % (sc['old'], sc['new'], 'unchanged' if sc['old'] == sc['new'] else 'CHANGED'))
        fails += sc['old'] != sc['new']
    if 'd' in want and tl['old']:
        mo, mn = statistics.median(tl['old']), statistics.median(tl['new'])
        print('(d) median per line: old %.2f s, new %.2f s (%.0f%%)' % (mo, mn, 100 * mn / mo)); fails += mn > 1.25 * mo
    print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % fails)
    return 1 if fails else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
