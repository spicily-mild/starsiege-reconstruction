#!/usr/bin/env python3
r"""Probe: which Borland compiler made which Dynamix build? Compiles recon files with each installed compiler and counts how many
of their functions are found whole in each reference binary (tool_compare.py's search: fixup bytes wildcarded; binaries only read).

usage (repo root): .venv/bin/python -I scripts/probes/compiler_compare.py [--files a.cpp,b.cpp] [--flags NAME='EXTRA' ...] EXE [EXE...]
  compilers  C:\BC5 (Borland C++ 5.02, bcc32 5.2, the calibrated one) and C:\CB3 (C++Builder 3, bcc32 5.3; installed 2026-11-22
             beside it from the Internet Archive image, docs/TOOLCHAIN.md). tools/bcwine takes the folder from BC5_DIR.
  --files    recon files under recon/core/code (default blkstrm.cpp,filrstrm.cpp,volstrm.cpp: byte-exact in retail 1.000)
  --flags    flag sets after the calibrated release flags; default: release='' and asserts='-pc -DDEBUG -x -k -r-' (dBshow.exe)
--detail lists every function the two compilers compile differently and which binaries hold which form.
Prints one row per flag set and file: `found/total` (functions with at least 16 fixed bytes; the publics of _TEXT and
the functions in their own virtual segment, which is where bcc32 5.3 puts every function) per binary.
GATE (2026-11-22): 5.2 with the release flags must find every function of the three files in retail 1.000 (they are in the relink).
Objects go to work/cc/<compiler>/<set>; never work/m4.
"""
import os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, tool_compare as tc

from vseg_funcs import funcs, same, found

a = sys.argv[1:]
files = 'blkstrm.cpp,filrstrm.cpp,volstrm.cpp'
if '--files' in a:
    i = a.index('--files'); files = a[i + 1]; del a[i:i + 2]
sets = []
while '--flags' in a:
    i = a.index('--flags'); k, v = a[i + 1].split('=', 1); sets.append((k, v)); del a[i:i + 2]
sets = sets or [('release', ''), ('asserts', '-pc -DDEBUG -x -k -r-')]
if not a: sys.exit(__doc__)
detail = '--detail' in a
a = [x for x in a if x != '--detail']
exes = [(os.path.basename(e), tc.first_section(e)) for e in a]
print('per binary: functions the two compilers compile alike that are found | of those they compile differently: the 5.2 form found / the 5.3 form found')
print('%-8s %-13s %-22s %s' % ('flags', 'file', 'functions', '  '.join('%-17s' % n[:17] for n, _ in exes)))
for sname, extra in sets:
    for f in files.split(','):
        src = os.path.abspath(f if '/' in f else ROOT + '/recon/core/code/' + f)
        objs = {}
        for comp, d in (('BC5', 'C:\\BC5'), ('CB3', 'C:\\CB3')):
            os.environ['BC5_DIR'] = d
            objs[comp] = c.compile_at(src, '%s/work/cc/%s/%s' % (ROOT, comp, sname), (c.BASE + ' ' + extra).strip())
        if not all(objs.values()):
            print('%-8s %-13s no compile: %s' % (sname, os.path.basename(f), [k for k, v in objs.items() if not v])); continue
        f2, f3 = funcs(objs['BC5']), funcs(objs['CB3'])
        names = [n for n in f2 if n in f3 and len(f2[n][0]) - len(f2[n][1]) >= 16]
        alike = [n for n in names if same(f2[n], f3[n])]
        diff = [n for n in names if n not in alike]
        cells = []
        for n_, (blob, va) in exes:
            cells.append('%d/%d | %d/%d %d/%d' % (sum(found(f2[n], blob) for n in alike), len(alike),
                         sum(found(f2[n], blob) for n in diff), len(diff), sum(found(f3[n], blob) for n in diff), len(diff)))
        print('%-8s %-13s %-22s %s' % (sname, os.path.basename(f)[:13], '%d alike, %d differ' % (len(alike), len(diff)), '  '.join('%-17s' % x for x in cells)))
        if detail:
            for n in diff:
                print('      %-46s 5.2 %4d B  5.3 %4d B   5.2 form in: %s | 5.3 form in: %s' % (n[:46], len(f2[n][0]), len(f3[n][0]),
                      ','.join(x[:14] for x, (blob, va) in exes if found(f2[n], blob)) or '-', ','.join(x[:14] for x, (blob, va) in exes if found(f3[n], blob)) or '-'))
