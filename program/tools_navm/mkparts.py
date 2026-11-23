#!/usr/bin/env python3
"""navm helper: cut partial files from the draft recon/program/code/esNavMarker.cpp (retail address runs, by the '// 0xADDR' comment lines).
usage: mkparts.py  (writes esNavMarker_p1.cpp ...)   Each part = a header comment + the includes of the draft + the draft's lines from the first
function marker of the run to just before the first marker after the run."""
import re, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/'
src = open(ROOT + 'esNavMarker.cpp').read().split('\n')
inc = [l for l in src if l.startswith('#include')]
marks = {}
for i, l in enumerate(src):
    m = re.match(r'// (0x[0-9a-f]+)', l)
    if m: marks.setdefault(int(m.group(1), 16), i)
def cut(first, after):
    a = marks[first]
    b = marks[after] if after else len(src)
    return '\n'.join(src[a:b]).rstrip('\n') + '\n'
parts = {
 'p1': (0x4884c4, 0x4885a8, 'ESNavMarker onAdd and onRemove (no constructor/destructor: they emit the vtable)'),
 'p1b': (0x48861c, 0x48868c, 'ESNavMarker shapeOn (0x4885a8, the thread step, stays out: vehicle_m5d calls it as sub_4885a8)'),
 'p2': (0x488a80, 0x488b1c, 'ESNavMarker processEvent and indexOfId (findEnabled 0x488b1c stays out: vehicle_m5d calls it as sub_488b1c)'),
 'p2b': (0x488b60, 0x488cb0, 'ESNavMarker findByName and the team/name test 0x488bd0'),
}
for name, (f, a, what) in parts.items():
    body = cut(f, a)
    if name == 'p2b':
        k = next(i for i, l in enumerate(src) if l.startswith('inline bool navAllied'))
        k0 = k
        while not src[k0 - 1].startswith('// the test at the head'): k0 -= 1
        k0 -= 1
        body = '\n'.join(src[k0:marks[0x488b60]]).rstrip('\n') + '\n\n' + body
    txt = ('// Reconstruction (partial file %s of esNavMarker.cpp, retail 1.000 from 0x%x): %s.\n// See esNavMarker.cpp for the file bounds, the evidence and esNavMarker_p.h for the layout. Names are GUESSES.\n' % (name, f, what))
    txt += '\n'.join(inc) + '\n\n' + body
    open(ROOT + 'esNavMarker_%s.cpp' % name, 'w').write(txt)
    print(name, 'written', len(body.split('\n')), 'lines')
