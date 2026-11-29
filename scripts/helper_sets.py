#!/usr/bin/env python3
"""Where the shared unreferenced header-helper sets sit in retail 1.000, and which helpers each holds.

Many Starsiege-only files open with the same block of small out-of-line header helpers that nothing calls (trap 17's g00,
0x401108-0x401218, is one; simGuiHud2's 0x5245c4-0x5246b8 another). This tool takes the helpers of one known copy as byte
signatures (absolute addresses and call displacements masked), finds every copy of each in the exe, chains copies that
follow each other (allowing only 0x90 or 0x00 filler up to the next 4-byte boundary), and prints one row per chain: start,
end, bytes, the helper sequence, the match_status entry the start falls in, and the first bytes after the chain (a helper
not in the list shows there). The final lines count the distinct sequences.

usage (repo root): python3 -I scripts/helper_sets.py [--csv OUT.csv] [--min N]   (--min: shortest chain printed, default 2)
Score (2026-11-28, first round): the two known copies are found whole: 0x5245c4 (10 helpers: A B C D E D E R0 R1 R2,
0x5245c4-0x5246b8) and the g00 chain from 0x401108; see the PROGRESS_LOG entry of that day for the full count.
"""
import csv, os, re, struct, sys, bisect
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'data/builds/Starsiege_1000_retail.exe')
# name: (start, end, [masked 4-byte fields]) of the simGuiHud2 copy (0x5245c4-0x5246b8)
SIGS = {
    'A':  (0x5245c4, 0x5245dc, [0x5245d3]),            # p = *this; p ? p->f154 : 0.0f
    'B':  (0x5245dc, 0x5245e2, []),                    # CamAxis::clear (value +0x44 = 0)
    'C':  (0x5245e4, 0x5245f3, [0x5245ea]),            # CamAxis::get (refresh 0x484010, return value)
    'D':  (0x5245f4, 0x52461c, [0x524603]),            # flag at +0 && (+0x14)->f1c > 0
    'E':  (0x52461c, 0x524638, [0x52462c]),            # p = +0x10; p ? p->fc0 : 0.0f
    'R0': (0x52467c, 0x52468e, [0x524682]),            # RunTimer ctor (Timer ctor 0x55dcb8, started = 0)
    'R1': (0x524690, 0x52469a, [0x524695]),            # RunTimer::reset (started = 1, Timer::reset 0x55dcf4)
    'R2': (0x52469c, 0x5246b8, [0x5246a3, 0x5246aa]),  # RunTimer::getElapsed (started ? Timer::getElapsed : 0.0)
}


def load():
    exe = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    opt = struct.unpack_from('<H', exe, pe + 20)[0]
    ib = struct.unpack_from('<I', exe, pe + 52)[0]
    vs, va, rs, ra = struct.unpack_from('<IIII', exe, pe + 24 + opt + 8)   # first section = .text
    return exe[ra:ra + rs], va + ib


def main(argv):
    out = argv[argv.index('--csv') + 1] if '--csv' in argv else None
    mn = int(argv[argv.index('--min') + 1]) if '--min' in argv else 2
    text, base = load()
    hits = []
    for name, (a, b, masks) in SIGS.items():
        bs = text[a - base:b - base]
        ms = set()
        for m in masks:
            ms.update(range(m - a, m - a + 4))
        pat = b''.join(b'.' if i in ms else re.escape(bytes([c])) for i, c in enumerate(bs))
        for m in re.finditer(pat, text, re.S):
            hits.append((m.start() + base, m.end() + base, name))
    hits.sort()
    starts = {h[0]: h for h in hits}
    used, chains = set(), []
    for h in hits:
        if h[0] in used:
            continue
        ch = [h]
        used.add(h[0])
        while True:
            e = ch[-1][1]
            nxt = (e + 3) & ~3
            if any(text[x - base] not in (0x90, 0x00) for x in range(e, nxt)):
                break
            if nxt in starts and nxt not in used:
                ch.append(starts[nxt]); used.add(nxt)
            else:
                break
        chains.append(ch)
    ms = sorted((int(r['addr'], 16), r) for r in csv.DictReader(open(os.path.join(ROOT, 'tables/match_status.csv'))))
    keys = [k for k, _ in ms]
    rows = []
    for ch in chains:
        if len(ch) < mn:
            continue
        s, e = ch[0][0], ch[-1][1]
        i = bisect.bisect_right(keys, s) - 1
        r = ms[i][1]
        where = '%s %s%s' % (r['status'], r['addr'], '' if keys[i] == s else ' (inside)')
        after = text[((e + 3) & ~3) - base:((e + 3) & ~3) - base + 6].hex()
        rows.append((hex(s), hex(e), e - s, ' '.join(c[2] for c in ch), where, r['tu'][:50], after))
    for r in rows:
        print('%-9s %-9s %4d  %-28s %-34s %-50s %s' % r)
    c = Counter(r[3] for r in rows)
    print('-- %d chains of %d+ helpers, %d B; %d distinct sequences:' % (len(rows), mn, sum(r[2] for r in rows), len(c)))
    for seq, n in c.most_common():
        print('   %3d  %s' % (n, seq))
    single = Counter(h[2] for ch in chains if len(ch) < mn for h in ch)
    print('-- helpers outside any chain (left out above):', dict(single))
    if out:
        with open(out, 'w', newline='') as f:
            w = csv.writer(f)
            w.writerow(['start', 'end', 'bytes', 'sequence', 'match_status', 'tu', 'bytes_after'])
            w.writerows(rows)


if __name__ == '__main__':
    main(sys.argv[1:])
