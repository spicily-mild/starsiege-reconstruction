"""Find where a compiled function (or every function of an object) sits in retail 1.000 code, by its bytes.

usage: .venv/bin/python -I scripts/find_in_retail.py OBJ [SYMBOL-SUBSTRING ...] [--near 0xADDR] [--top N]
  OBJ       a compiled object (e.g. work/m4/scan.obj after port_file.py)
  SYMBOL    one or more name substrings; none = every function of the object
  --near A  rank hits by distance to A as well (port_file's guessed address, for instance)
  --top N   hits shown per function (default 3)
  --exe P   search another exe instead of retail 1.000 (a tool or another build; reference only)

Why (thirteenth session, 2026-11-19): port_file.py places functions by name/order guesses ("prev", "next", "order"). Three times
in one session the guess was wrong (scan CMDlex 0x90 too early; tedPlugin's FselectNamedSelection "104 B" because a removed
helper was guessed inside it), and the DIFF looked like a code difference. This searches retail's code sections for the compiled
bytes instead: fixup bytes and the rel32 of E8/E9 calls/jumps are wildcards, the first 24 non-wildcard-heavy bytes are the search
key, each hit is then scored over the whole function (equal bytes / compared bytes outside wildcards).

Output per function: compiled size, then up to N hits `addr  score%  (distance to --near)`. A score of 100% means the bytes are
equal outside relocations and in-object call distances: the function is at that address. "no hit" usually means the function is
changed in 1999 (or absent: check its strings with scripts/absent_check.py)."""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

def functions(obj):
    """-> [(name, bytes, wildcard offsets)] for every public in _TEXT, in object order"""
    pubs, segs, fix, names = c.parse_omf(obj)
    out = []
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (off, nm) in enumerate(lst):
            end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
            raw = bytes(segs[si][off:end])
            wild = {x - off for x in fix[si] if off <= x < end}
            for x in list(wild):                                      # a fixup covers 4 bytes
                wild.update((x + 1, x + 2, x + 3))
            for i, b in enumerate(raw[:-4]):                          # rel32 of call/jmp: distance depends on layout
                if b in (0xE8, 0xE9) and i not in wild: wild.update(range(i + 1, i + 5))
            while raw and raw[-1] in (0xCC, 0x90, 0x00) and len(raw) - 1 not in wild: raw = raw[:-1]
            out.append((nm, raw, wild))
    return out

def code_sections(exe):
    d, secs = exe
    return [(b, d[rp:rp + sz]) for b, sz, rp in secs]

def search(raw, wild, secs, top):
    if len(raw) < 6: return []
    # key: the first window of 24 bytes (or the whole function) with the fewest wildcards
    k = min(24, len(raw)); best = 0; bw = k + 1
    for s in range(0, max(1, len(raw) - k + 1), 4):
        w = sum(1 for i in range(s, s + k) if i in wild)
        if w < bw: best, bw = s, w
        if w == 0: break
    pat = b''.join(b'.' if i in wild else re.escape(bytes([raw[i]])) for i in range(best, best + k))
    rx = re.compile(pat, re.S)
    hits = []
    for base, data in secs:
        for m in rx.finditer(data):
            start = m.start() - best
            if start < 0: continue
            cand = data[start:start + len(raw)]
            if len(cand) < len(raw): continue
            n = eq = 0
            for i, b in enumerate(raw):
                if i in wild: continue
                n += 1; eq += cand[i] == b
            hits.append((base + start, 100.0 * eq / max(n, 1)))
    hits.sort(key=lambda h: -h[1])
    return hits[:top * 4]

def main():
    args = sys.argv[1:]
    if not args: sys.exit(__doc__)
    near = None; top = 3
    if '--near' in args: k = args.index('--near'); near = int(args[k + 1], 16); del args[k:k + 2]
    if '--top' in args: k = args.index('--top'); top = int(args[k + 1]); del args[k:k + 2]
    if '--exe' in args: k = args.index('--exe'); c.EXE = os.path.abspath(args[k + 1]); del args[k:k + 2]   # another build (2026-11-20)
    obj, subs = args[0], args[1:]
    secs = code_sections(c.load_exe())
    for nm, raw, wild in functions(obj):
        if subs and not any(s in nm for s in subs): continue
        hits = search(raw, wild, secs, top)
        if near is not None: hits.sort(key=lambda h: (-round(h[1]), abs(h[0] - near)))
        txt = '  '.join('%x %.1f%%%s' % (a, s, '' if near is None else ' (%+#x)' % (a - near)) for a, s in hits[:top]) or 'no hit'
        print('%-60s %5d B  %s' % (nm[:60], len(raw), txt))

if __name__ == '__main__':
    main()
