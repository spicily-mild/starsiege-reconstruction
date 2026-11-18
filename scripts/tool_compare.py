#!/usr/bin/env python3
"""Compare a compiled object with other 1999 builds of the same file: the Dynamix tool binaries built with assertions on
(WORK_PACKAGES C1). The exes are read as data only, never run.

usage (repo root, .venv/bin/python -I):
  scripts/tool_compare.py OBJ EXE...  [--quiet] [--min N]
      for each public function of OBJ's _TEXT: its bytes, fixup bytes as wildcards and trailing padding dropped, are searched in
      each EXE's first section. One line per function and exe (found once / several times / not found), then per exe
      `N of M functions found whole` (all functions, and those with at least --min fixed bytes, default 16: shorter ones match by chance).
  scripts/tool_compare.py --compile SRC [--flags 'EXTRA'] [--out DIR]
      compile a recon file with the calibrated flags plus EXTRA (default: DEBUG_FLAGS below, the Tribes makefile's dbCPPFLAGS
      plus -r-; with it most blkstrm functions are found whole in VT.EXE and mpMerger.exe, PROGRESS_LOG C1b) into
      DIR (default work/dbg; never work/m4). Prints the object path.
"""
import os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

# darkstar/makes/BORLAND.MAK dbCPPFLAGS (appended to the release CPPFLAGS: -pc overrides -pr, -x/-k/-Od override -x-/-k-/-O2) + -r-
DEBUG_FLAGS = '-v -vi- -pc -DDEBUG -x -Od -k -r-'


def first_section(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    if d[:2] != b'MZ' or d[pe:pe + 4] != b'PE\0\0': return None, 0
    so = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    base = struct.unpack_from('<I', d, pe + 52)[0]
    vsz, rva, rsz, raw = struct.unpack_from('<IIII', d, so + 8)
    return d[raw:raw + min(rsz, vsz or rsz)], base + rva


def functions(obj):
    """-> [(name, bytes, set of wildcard offsets)] for the publics of _TEXT, each ending before the next public, padding dropped"""
    pubs, segs, fix, names = c.parse_omf(obj)
    ti = next((i for i, n in names.items() if n == '_TEXT'), None)
    if ti is None: return []
    tx = bytes(segs[ti]); fm = fix.get(ti, set())
    starts = sorted((off, n) for n, (si, off) in pubs.items() if si == ti)
    out = []
    for k, (off, n) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(tx)
        while end > off + 1 and tx[end - 1] in (0x90, 0x00) and end - 1 not in fm: end -= 1     # alignment padding
        out.append((n, tx[off:end], {x - off for x in fm if off <= x < end}))
    return out


def main():
    a = sys.argv[1:]
    if a and a[0] == '--compile':
        src = os.path.abspath(a[1])
        extra = a[a.index('--flags') + 1] if '--flags' in a else DEBUG_FLAGS
        out = os.path.abspath(a[a.index('--out') + 1]) if '--out' in a else ROOT + '/work/dbg'
        if os.path.abspath(out) == ROOT + '/work/m4': sys.exit('not into work/m4')
        obj = c.compile_at(src, out, (c.BASE + ' ' + extra).strip())
        print(obj if obj else 'COMPILE FAILED: see %s/%s.log' % (out, os.path.basename(src).rsplit('.', 1)[0]))
        return
    quiet = '--quiet' in a
    mn = int(a[a.index('--min') + 1]) if '--min' in a else 16
    pos = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] != '--min')]
    if len(pos) < 2: sys.exit(__doc__)
    obj, exes = pos[0], pos[1:]
    fs = functions(obj)
    print('%s: %d public functions in _TEXT, %d with at least %d fixed bytes' % (os.path.basename(obj), len(fs), sum(len(b) - len(m) >= mn for _, b, m in fs), mn))
    for exe in exes:
        blob, va = first_section(exe)
        tag = os.path.basename(exe)
        if blob is None: print('%-16s not a PE file' % tag); continue
        tot = [0, 0]; big = [0, 0]
        for n, b, m in fs:
            pat = b''.join(b'.' if i in m else re.escape(b[i:i + 1]) for i in range(len(b)))
            h = [x.start() for x in re.finditer(b'(?=' + pat + b')', blob, re.S)]
            fixed = len(b) - len(m)
            tot[1] += 1; tot[0] += bool(h)
            if fixed >= mn: big[1] += 1; big[0] += bool(h)
            if not quiet:
                print('  %-16s %-58s %5d B %-9s %s' % (tag[:16], n[:58], len(b), 'once' if len(h) == 1 else 'several' if h else 'NOT FOUND',
                                                         '%x' % (va + h[0]) if h else ''))
        print('%-16s %d of %d functions found whole; with at least %d fixed bytes: %d of %d' % (tag, tot[0], tot[1], mn, big[0], big[1]))


if __name__ == "__main__":
    main()
