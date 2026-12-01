#!/usr/bin/env python3
"""What recon/ already declares inside a retail address range (WORK_PACKAGES 4a, owner 2026-11-30; make_brief.py section "Known elsewhere").

usage (repo root):
  python3 -I scripts/known_elsewhere.py 0xLO 0xHI [--rev REV] [--max N] [--skip PATH_PART]... [--own CLASSNAME]
--own: files whose path contains the class's short name are its own: one count line each, listed last (make_brief passes the class).
Scans recon/include/**/*.h and recon/*/code/*.cpp (the working tree, or the recon commit REV) for every `0xADDR` with LO <= ADDR < HI and
prints the hits per file, each with the class or struct it sits in ("[in X]", the last `class X`/`struct X` line above it). A hit outside the
run's own files is a stand-in class, method or member the run must reuse or rename, not re-declare (the 129th case: waitRoomDelegate_p.h
held 5 functions and 2 members of GuiPlayerInfoController as `PlayerInfo_g`; the agent did not see them and the rename cost ~17 requests).
Prints at most N hit lines (default 60) and says how many it left out. --skip drops files whose path contains the text (the run's own file).

GATE (2026-11-30, 130th, one round): 0x4ee184-0x4ee888 --own PlayerInfoController at recon ccc7ee9~1 (before the rename) lists
waitRoomDelegate_p.h first with `[in PlayerInfo_g]` and all 5 of its methods (getInfo, checkValid, setEnabled, m4ee74c, m4ee5a4) and their
callers in waitRoomDelegate.cpp/_p5.cpp: met. Second case of 2026-11-23, PageB_g (GuiServerInfoController), 0x4fa8c4-0x4fb400 at recon
3c5e2af~1: first round MISSED it (its 5 methods were raw-address names `m4faec8`.. without a `0x` comment); second round matches names that
end in a 6-digit address too: `[in PageB_g]` with all 5 methods and their 11 calls: met. Not replayed: AimObj, BindingList_g, HudScoreList,
the free function. Known noise: a file-bounds comment of a neighbouring file (vehCustController.cpp) or a helper set's file name.
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RECON = os.path.join(ROOT, 'recon')
# `0x4ee5d8`, and raw-address names like `m4faec8`, `sub_4885a8` (the PageB_g stand-in had only those; 2026-11-30)
ADDR = re.compile(r'(?:0x|(?<=[A-Za-z_]))([4-6][0-9a-fA-F]{5})\b')
CLS = re.compile(r'^\s*(?:class|struct)\s+(?:\w+\s+)?([A-Za-z_][\w:]*)\s*(?::[^;]*)?(?:\{|$)')


def files(rev):
    if rev:
        out = subprocess.run(['git', 'ls-tree', '-r', '--name-only', rev], cwd=RECON, capture_output=True, text=True).stdout.split()
    else:
        out = subprocess.run(['git', 'ls-files', '--cached', '--others', '--exclude-standard'], cwd=RECON, capture_output=True, text=True).stdout.split()
    return [f for f in out if (f.startswith('include/') and f.endswith('.h')) or re.match(r'[^/]+/code/[^/]+\.(cpp|h)$', f)]


def text(f, rev):
    if rev:
        return subprocess.run(['git', 'show', '%s:%s' % (rev, f)], cwd=RECON, capture_output=True, text=True, errors='replace').stdout
    try:
        return open(os.path.join(RECON, f), errors='replace').read()
    except OSError:
        return ''


def scan(lo, hi, rev=None, skip=()):
    """-> list of (file, line number, class or '', line text)."""
    hits = []
    for f in files(rev):
        if any(s in f for s in skip): continue
        t = text(f, rev)
        if not ADDR.search(t): continue
        cur = ''
        for n, l in enumerate(t.splitlines(), 1):
            code = l.split('//')[0]
            m = CLS.match(code)
            if m and not code.rstrip().endswith(';'): cur = m.group(1)
            for a in ADDR.findall(l):
                if lo <= int(a, 16) < hi:
                    hits.append((f, n, cur, l.strip())); break
    return hits


def report(lo, hi, rev=None, skip=(), mx=60, own=None):
    """own: the class's short name; files whose path contains it (case aside) are the run's own and get one count line each, after the rest."""
    h = scan(lo, hi, rev, skip)
    if not h:
        return ['nothing: no recon header or code file names an address in %#x-%#x%s' % (lo, hi, ' at ' + rev if rev else '')]
    per = {}
    for f, n, c, l in h: per.setdefault(f, []).append((n, c, l))
    o = ['%d lines in %d files name an address in %#x-%#x%s:' % (len(h), len(per), lo, hi, ' (recon ' + rev + ')' if rev else '')]
    shown = 0
    isown = lambda f: bool(own) and own.lower() in f.lower()
    for f in sorted(per, key=lambda k: (isown(k), -len(per[k]))):
        if isown(f):
            o.append('recon/%s: %d lines (the class own file: not listed)' % (f, len(per[f]))); continue
        cl = sorted({c for _, c, _ in per[f] if c})
        o.append('recon/%s: %d lines; classes: %s' % (f, len(per[f]), ', '.join(cl) or '(none above)'))
        for n, c, l in per[f]:
            if shown >= mx: continue
            o.append('  %5d %s%s' % (n, '[in %s] ' % c if c else '', l[:150])); shown += 1
    if shown < len(h):
        o.append('(left out: %d more lines, the own files and those over --max; --max to see them)' % (len(h) - shown))
    return o


def main(a):
    rev, mx, skip, own = None, 60, [], None
    for k in ('--rev', '--max', '--skip', '--own'):
        while k in a:
            i = a.index(k); v = a[i + 1]; del a[i:i + 2]
            if k == '--rev': rev = v
            elif k == '--max': mx = int(v)
            elif k == '--own': own = v
            else: skip.append(v)
    if len(a) != 2: sys.exit(__doc__)
    print('\n'.join(report(int(a[0], 16), int(a[1], 16), rev, skip, mx, own)))


if __name__ == '__main__':
    main(sys.argv[1:])
