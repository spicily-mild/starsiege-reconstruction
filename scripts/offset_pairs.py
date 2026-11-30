"""Where a file's member offsets part from retail: every `[reg + 0xN]` displacement pair (ours -> retail) over all placed DIFF
functions of a recon file, as one table. A run of pairs with the same delta that starts at some offset marks a member the
1999 class lacks (delta < 0) or has extra (delta > 0) just below that offset.

usage: .venv/bin/python -I scripts/offset_pairs.py NAME [--min 0xN] [--max 0xN]
  NAME    recon file name as for port_file.py (builds it first)
  --min/--max  only displacements in this range (default 0x10 - 0x4000; small ones are mostly locals and fields of small structs)

Output: `ours -> retail  delta  count  functions`, sorted by our offset; lines where the delta changes are marked `*`.
Then name the members with `scripts/class_layout.py HEADER CLASS --range ...` (which class: look at the base register in one
of the listed functions with funcdiff.py). esp/ebp-based slots are left out (stack layout, see funcdiff.py --slots).
Built from the hand-made version used on tedwindow/simTed (thirteenth session, 2026-11-19): 0x26d->0x269 ... 0x2f8->0x2f4."""
import collections, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = ROOT + '/.venv/bin/python'

def main():
    a = sys.argv[1:]
    if not a: sys.exit(__doc__)
    lo, hi = 0x10, 0x4000
    if '--min' in a: k = a.index('--min'); lo = int(a[k + 1], 16); del a[k:k + 2]
    if '--max' in a: k = a.index('--max'); hi = int(a[k + 1], 16); del a[k:k + 2]
    name = a[0]
    p = subprocess.run([PY, '-I', 'scripts/port_file.py', name], capture_output=True, text=True, cwd=ROOT).stdout
    m = re.search(r'^(recon/\S+\.cpp):', p, re.M | re.I)
    if not m: sys.exit(p[-2000:])
    obj = os.path.join(os.environ.get('SS_WORK', 'work/m4'), os.path.basename(m.group(1))[:-4] + '.obj')
    rows = [l.split() for l in p.splitlines() if l.startswith('@') and ' DIFF ' in l]
    pairs = collections.defaultdict(lambda: [0, set()])
    for r in rows:
        sym, addr, size = r[0], r[1], r[4]
        d = subprocess.run([PY, '-I', 'scripts/funcdiff.py', obj, sym, '0x' + addr, size, '-C', '0'],
                           capture_output=True, text=True, cwd=ROOT).stdout
        for line in d.splitlines():
            if not line.startswith('!') or '|' not in line: continue
            ours, ret = line[1:].split('|', 1)
            xs = re.findall(r'\[(?!esp|ebp)[a-z]{3}(?: \+ [a-z]{3}\*\d)? \+ (0x[0-9a-f]+)\]', ours)
            ys = re.findall(r'\[(?!esp|ebp)[a-z]{3}(?: \+ [a-z]{3}\*\d)? \+ (0x[0-9a-f]+)\]', ret)
            for x, y in zip(xs, ys):
                x, y = int(x, 16), int(y, 16)
                if x != y and lo <= x <= hi:
                    e = pairs[(x, y)]; e[0] += 1; e[1].add(sym.split('$')[0][:40])
    if not pairs: print('no displacement differences in %d DIFF functions' % len(rows)); return
    last = None
    for (x, y), (n, fs) in sorted(pairs.items()):
        delta = y - x
        mark = '*' if delta != last else ' '
        last = delta
        print('%s %#6x -> %#6x  %+5d  %3d  %s' % (mark, x, y, delta, n, ', '.join(sorted(fs))[:90]))

if __name__ == '__main__':
    main()
