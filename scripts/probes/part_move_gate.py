#!/usr/bin/env python3
"""Gate of scripts/part_move.py: the four hand moves of the 126th session (recon a5b7adf..0f4b6f9, swaps lines of 55f0636), replayed on a test tree.

usage (repo root):  python3 -I scripts/probes/part_move_gate.py [CASE ...]        cases: orbit fly tank herc; about 6 s each
Known truth per case: the part and the draft as committed in recon 0f4b6f9, and the part's line in tools/swaps.txt of 55f0636.
The state BEFORE each move is rebuilt in work/part_move_gate/<case>/: the part of recon a5b7adf (Orbit: no part yet); the draft of
0f4b6f9 with its "moved to" line turned back into the committed function block (the body edit that made the function exact is the
lead's work before the move, so the block is in its exact form); the swaps list of 55f0636 with the part's line turned back (Orbit:
no line; Fly: start 48c300) and the family's lines pointing into the test tree. Then part_move.py runs for real on that tree (its own
preflight included) with the note and the --include lines of the hand move, and four things are compared byte for byte:
  block   the moved function block inside the new part            draft   the whole draft
  swaps   the whole swaps list                                    part    the whole part: the count of lines that differ is printed
                                                                          (the head comment's free text is the lead's, not the tool's)
Reads git objects only; writes work/part_move_gate/ and work/part_move/. Result of 2026-11-30: scripts/part_move.py, docstring."""
import difflib, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import part_move as pm
OUT = ROOT + '/work/part_move_gate'
R0, R1, M1 = 'a5b7adf', '0f4b6f9', '55f0636'
AC = '#include "actionCoordinator.h"   // ActionCoordinator::find, getFade'
ST = '#include "simTerrain.h"          // SimTerrain::CurrentScopeDistance (was the stand-in worldFarPlane)'
NOTE = 'Sfx::Manager::setListenerTransform'
CASES = {   # case: (draft, address, part, --include lines, the part's start address before the move or None)
    'orbit': ('simCameraOrbit.cpp', 0x405518, 'simCameraOrbit_p3b.cpp', [AC], None),
    'fly':   ('simCameraFly.cpp', 0x48c0dc, 'simCameraFly_p1.cpp', [AC], '48c300'),
    'tank':  ('tank_p1.cpp', 0x430730, 'tank_p1e.cpp', [AC, ST], '430674'),
    'herc':  ('herc_p1.cpp', 0x49c204, 'herc_p1e.cpp', [AC, ST], '49c148'),
}


def show(repo, rev, path):
    p = subprocess.run(['git', '-C', repo, 'show', '%s:%s' % (rev, path)], capture_output=True)
    return p.stdout.decode('latin-1') if p.returncode == 0 else None


def one(case):
    draft, addr, part, incs, before = CASES[case]
    hp = show(ROOT + '/recon', R1, 'program/code/' + part); hd = show(ROOT + '/recon', R1, 'program/code/' + draft)
    bp = show(ROOT + '/recon', R0, 'program/code/' + part); hs = show(ROOT, M1, 'tools/swaps.txt')
    hpl = hp.split('\n'); blk = [(a, i, k) for a, i, k in pm.blocks(hpl) if a == addr]
    assert len(blk) == 1, 'the committed part has no block at %#x' % addr
    blk = hpl[blk[0][1]:blk[0][2] + 1]
    dl = hd.split('\n'); mv = [i for i, l in enumerate(dl) if l.startswith('// %#x ' % addr) and ' moved to ' in l]
    assert len(mv) == 1, 'the committed draft has no "moved to" line of %#x' % addr
    bd = dl[:mv[0]] + blk + dl[mv[0] + 1:]
    tdir = '%s/%s/code' % (OUT, case); os.makedirs(tdir, exist_ok=True)
    for f in os.listdir(tdir): os.remove(tdir + '/' + f)
    open(tdir + '/' + draft, 'w', encoding='latin-1', newline='').write('\n'.join(bd))
    if bp is not None: open(tdir + '/' + part, 'w', encoding='latin-1', newline='').write(bp)
    fam = re.sub(r'_p\w*$', '', draft.rsplit('.', 1)[0]); trel = os.path.relpath(tdir, ROOT)
    tomap = lambda l: re.sub(r'^recon/program/code/(%s(_p\w*)?\.\w+)' % re.escape(fam), trel + r'/\1', l)
    want = [tomap(l) for l in hs.split('\n')]; bs = []
    for l in want:
        f = l.split('#')[0].split()
        if len(f) >= 2 and f[0] == trel + '/' + part:
            if before is None: continue
            l = re.sub(r'^(\S+\s+)[0-9a-fA-F]+', lambda m: m.group(1) + before, l)
        bs.append(l)
    tlist = '%s/%s/swaps.txt' % (OUT, case); open(tlist, 'w', encoding='latin-1', newline='').write('\n'.join(bs))
    cmd = [sys.executable, '-I', 'scripts/part_move.py', trel + '/' + draft, '%#x' % addr, part, '--note', NOTE, '--date', '2026-11-30']
    for x in incs: cmd += ['--include', x]
    p = subprocess.run(cmd, cwd=ROOT, env=dict(os.environ, SS_SWAPS=tlist), capture_output=True, text=True)
    out = (p.stdout + p.stderr).splitlines()
    rd = lambda q: open(q, encoding='latin-1', newline='').read() if os.path.exists(q) else ''
    nd, np_, ns = rd(tdir + '/' + draft), rd(tdir + '/' + part), rd(tlist)
    npl = np_.split('\n'); nb = [(a, i, k) for a, i, k in pm.blocks(npl) if a == addr]
    okb = bool(nb) and npl[nb[0][1]:nb[0][2] + 1] == blk
    dd = [l for l in difflib.ndiff(hpl, npl) if l[:1] in '+-']
    res = dict(run=out[0][:150] if out else '(no output)', block=okb, draft=nd == hd, swaps=ns == '\n'.join(want), part=np_ == hp, partdiff=dd)
    print('%-5s %s' % (case, res['run']))
    print('      block %s | draft %s | swaps %s | part %s' % tuple('IDENTICAL' if res[x] else 'DIFFERS' for x in ('block', 'draft', 'swaps', 'part'))
          + ('' if res['part'] else ' (%d lines of %d: %d of the committed part gone, %d new)' % (len(dd), len(hpl), sum(l[0] == '-' for l in dd), sum(l[0] == '+' for l in dd))))
    for l in dd[:10]: print('        ' + l[:210])
    if not res['draft']:
        for l in list(difflib.unified_diff(hd.split('\n'), nd.split('\n'), 'committed', 'tool', n=0, lineterm=''))[2:10]: print('        draft ' + l[:200])
    if not res['swaps']:
        for l in list(difflib.unified_diff(want, ns.split('\n'), 'committed', 'tool', n=0, lineterm=''))[2:10]: print('        swaps ' + l[:200])
    if p.returncode != 0:
        for l in out[1:14]: print('        ' + l[:210])
    return res


def main(argv):
    cases = argv or list(CASES); rs = [one(c) for c in cases]
    n = len(rs)
    print('GATE: block %d of %d, draft %d of %d, swaps %d of %d byte-identical; whole part %d of %d (differing lines: %s)' % (
        sum(r['block'] for r in rs), n, sum(r['draft'] for r in rs), n, sum(r['swaps'] for r in rs), n, sum(r['part'] for r in rs), n,
        ', '.join('%s %d' % (c, len(r['partdiff'])) for c, r in zip(cases, rs))))
    return 0 if all(r['block'] and r['draft'] and r['swaps'] for r in rs) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
