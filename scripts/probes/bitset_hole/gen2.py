"""Probe (2026-11-20): does a 1999 spelling of the inline flagsGet() leave a dead 0x74 block in its callers' frames
(simVolumetric, retail)? Compiles one file per variant, prints each caller's prologue. usage (here): python3 -I gen2.py"""
import os, re, subprocess
ROOT = os.path.abspath('../../..')
FLAGS = '-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE'.split()
BS = 'class BitSet16 { unsigned short bset; public: BitSet16(){bset=0;} BitSet16(unsigned short s){bset=s;} operator unsigned int() const {return bset;} unsigned short test(unsigned short s) const {return bset&s;} };\n'
FG = {
 'tribes':  'BitSet16 flagsGet() { return flags; }',
 'named':   'BitSet16 flagsGet() { BitSet16 r = flags; return r; }',
 'constfn': 'BitSet16 flagsGet() const { return flags; }',
 'ref':     'const BitSet16 & flagsGet() const { return flags; }',
 'mask':    'BitSet16 flagsGet() { return BitSet16(flags); }',
 'noinl':   'BitSet16 flagsGet();',
}
BODY = '''
struct Img { int pad; BitSet16 flags; %s };
extern void g(int); extern void gp(void *, int);
void __fastcall f2(Img *i, int *q) { int a = q[0], b = q[1], c = q[2]; gp(&a, 4); gp(&b, 4); gp(&c, 4);
  { unsigned short t = i->flagsGet() & 0x3f; gp(&t, 2); } }
void __fastcall f5(Img *i) { BitSet16 faces = i->flagsGet(); gp(&faces, 2); if (faces.test(1)) g(1); }
'''
for k, fg in FG.items():
    src = 'w_%s.cpp' % k
    open(src, 'w').write(BS + BODY % fg)
    p = subprocess.run([ROOT + '/tools/bcc32'] + FLAGS + ['-c', src], capture_output=True, text=True)
    obj = src[:-4] + '.obj'
    if not os.path.exists(obj): print(k, 'COMPILE FAILED', p.stdout[-200:]); continue
    out = []
    for sym in ('@f2$qqrp3Imgpi', '@f5$qqrp3Img'):
        d = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, sym], capture_output=True, text=True).stdout
        lines = [l.split(None, 1)[1] for l in d.splitlines()[1:6] if l.strip()]
        out.append(sym[1:3] + ': ' + ' / '.join(lines[:4]))
    print('%-8s %s' % (k, '   '.join(out)))
