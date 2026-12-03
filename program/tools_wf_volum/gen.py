import os, subprocess
ROOT='/home/olli/claude/transfer/linux_kit/starsiege'
FLAGS='-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE'.split()
BS='class BitSet16 { unsigned short bset; public: BitSet16(){bset=0;} BitSet16(unsigned short s){bset=s;} operator unsigned int() const {return bset;} unsigned short test(unsigned short s) const {return bset&s;} };\nstruct S116{int a[29];};struct P3{float x,y,z;};struct P3c{float x,y,z;P3c(){}};\n'
FG={
 'base':'BitSet16 flagsGet() { return flags; }',
 'str1':'BitSet16 flagsGet() { char s[] = "abc"; return flags; }',
 'str2':'BitSet16 flagsGet() { char s[116] = "abc"; return flags; }',
 'cs':'BitSet16 flagsGet() { const char s[116] = {0}; return flags; }',
 'asz':'BitSet16 flagsGet() { char s[116]; s[0]=0; return flags; }',
 'asz2':'BitSet16 flagsGet() { char s[116]; s[0]=0; BitSet16 r=flags; return r;}',
 'fa':'BitSet16 flagsGet() { float s[29]; return flags; }',
}
BODY='''struct Img { int pad; BitSet16 flags; %s };
extern void g(int); extern void gp(void *, int);
void __fastcall f2(Img *i, int *q) { int a = q[0], b = q[1], c = q[2]; gp(&a, 4); gp(&b, 4); gp(&c, 4);
  { unsigned short t = i->flagsGet() & 0x3f; gp(&t, 2); } }
void __fastcall f5(Img *i) { BitSet16 faces = i->flagsGet(); gp(&faces, 2); if (faces.test(1)) g(1); }
'''
import re
for k,fg in FG.items():
    src='w_%s.cpp'%k
    open(src,'w').write(BS+BODY%fg)
    p=subprocess.run([ROOT+'/tools/bcc32']+FLAGS+['-c',src],capture_output=True,text=True)
    obj=src[:-4]+'.obj'
    if not os.path.exists(obj): print(k,'FAIL',p.stdout[-200:]);continue
    out=[]
    for sym in('@f2$qqrp3Imgpi','@f5$qqrp3Img'):
        d=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/objdis.py',obj,sym],capture_output=True,text=True).stdout
        m=re.search(r'add\s+esp,\s*(-?\w+)',d)
        out.append(sym[1:3]+':'+(m.group(1) if m else '?'))
    print('%-10s %s'%(k,' '.join(out)))
