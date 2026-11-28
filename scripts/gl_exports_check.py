#!/usr/bin/env python3
"""Does an opengl32.dll (or glu32.dll) export every name retail 1.000 asks it for? Reads the file, runs nothing.

    python3 -I scripts/gl_exports_check.py DLL [DLL ...] [--table tables/gl_required_exports.csv]

Why: retail 1.000's OpenGL loader (0x633158-, the file glLoader.cpp of the relink) does LoadLibrary("opengl32.dll") and
"glu32.dll" by bare name (the exe's folder is searched first), then GetProcAddress for each name of a fixed list (360 from
opengl32, 2 from glu32: tables/gl_required_exports.csv, taken from the reconstructed file that links byte-identical) and
gives up on OpenGL at the first name that is missing. One of the names, wglGetDefaultProcAddress, is an export of
Microsoft's opengl32.dll that replacement DLLs often lack: the community's mem.dll patch renames that string in 1.003 and
1.004 ("Patch to handle custom opengl32.dll's", OpenGLFixes.cpp 97-99), not in 1.000. So a drop-in OpenGL DLL for the
unpatched 1.000 exe must pass this check, or be wrapped by a forwarding DLL that adds the missing names.
Prints per DLL: machine (the game needs 32-bit x86), exports, which required names are missing, forwarded exports.
The DLL is untrusted data: stdlib PE parsing only. The table sits beside this script or under ../tables.

Gate (2026-11-27): Microsoft's OPENGL32.DLL of the Action Pack CD (733,296 B), Windows 11's SysWOW64 opengl32.dll and
glu32.dll and Wine's 32-bit opengl32.dll: 0 missing, PASS (expected: the game runs on them). Negative: glu32.dll under the
name opengl32 misses 360 of 360, FAIL; the 64-bit System32 opengl32.dll FAILs as x64. One round.
Future uses: any wrapper the lab or the owner wants to try (Mesa, a GL-to-Direct3D wrapper); a glu32.dll of a wrapper.
"""
import csv
import os
import struct
import sys


def exports(path):
    d = open(path, 'rb').read()
    if d[:2] != b'MZ':
        raise ValueError('not a PE file')
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    if d[pe:pe + 4] != b'PE\0\0':
        raise ValueError('not a PE file')
    machine, nsec = struct.unpack_from('<HH', d, pe + 4)
    optsz = struct.unpack_from('<H', d, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from('<H', d, opt)[0]
    dd = opt + (96 if magic == 0x10b else 112)
    erva, esz = struct.unpack_from('<II', d, dd)
    secs = []
    for i in range(nsec):
        o = opt + optsz + 40 * i
        vsz, va, rsz, raw = struct.unpack_from('<IIII', d, o + 8)
        secs.append((va, max(vsz, rsz), raw))

    def off(rva):
        for va, sz, raw in secs:
            if va <= rva < va + sz:
                return rva - va + raw
        raise ValueError('rva 0x%x in no section' % rva)

    def cstr(rva):
        o = off(rva)
        return d[o:d.index(b'\0', o)].decode('latin-1')

    names, fwd = set(), {}
    if erva:
        e = off(erva)
        nfun, nname = struct.unpack_from('<II', d, e + 20)
        afun, aname, aord = struct.unpack_from('<III', d, e + 28)
        for i in range(nname):
            n = cstr(struct.unpack_from('<I', d, off(aname) + 4 * i)[0])
            o = struct.unpack_from('<H', d, off(aord) + 2 * i)[0]
            f = struct.unpack_from('<I', d, off(afun) + 4 * o)[0]
            names.add(n)
            if erva <= f < erva + esz:
                fwd[n] = cstr(f)
    return machine, names, fwd


def main():
    a = sys.argv[1:]
    table = None
    if '--table' in a:
        i = a.index('--table')
        table = a[i + 1]
        del a[i:i + 2]
    if not a:
        sys.exit(__doc__)
    here = os.path.dirname(os.path.abspath(__file__))
    for t in ([table] if table else []) + [os.path.join(here, 'gl_required_exports.csv'), os.path.join(here, '..', 'tables', 'gl_required_exports.csv')]:
        if t and os.path.exists(t):
            table = t
            break
    else:
        sys.exit('gl_required_exports.csv not found (beside the script, ../tables, or --table)')
    need = {}
    for r in csv.DictReader(open(table)):
        need.setdefault(r['dll'], []).append(r['export'])
    bad = 0
    for p in a:
        try:
            machine, names, fwd = exports(p)
        except (ValueError, struct.error, OSError) as e:
            print('%s: cannot read: %s' % (p, e))
            bad += 1
            continue
        kind = 'glu32.dll' if 'glu' in os.path.basename(p).lower() else 'opengl32.dll'
        req = need[kind]
        miss = [n for n in req if n not in names]
        m = {0x14c: '32-bit x86: right for the game', 0x8664: '64-bit x64: NOT loadable by the game'}.get(machine, 'machine 0x%x: NOT loadable by the game' % machine)
        print('%s  (%d B, checked as %s)' % (p, os.path.getsize(p), kind))
        print('   %s; %d named exports, %d of them forwarded%s' % (m, len(names), len(fwd), (' (e.g. %s -> %s)' % next(iter(fwd.items()))) if fwd else ''))
        print('   required by retail 1.000: %d; missing: %d%s' % (len(req), len(miss), (': ' + ', '.join(miss[:40]) + (' ...' if len(miss) > 40 else '')) if miss else ''))
        ok = not miss and machine == 0x14c
        print('   -> %s' % ('PASS: retail 1.000 can load its OpenGL table from this file' if ok else 'FAIL: retail 1.000 would report no OpenGL with this file'))
        bad += not ok
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
