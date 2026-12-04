# fearcc 2026-12-04: running maximum frame offset of retail vs our consoleCallback every N bytes (fild temps at the bottom excluded)
# usage: python3 -I framerun.py RET.dis OUR.dis [step]   (retdis.py 0x4afd38 0x4bb71d > RET.dis; objdis.py OBJ consoleCallback > OUR.dis)
import re,sys
def run(f,base):
    out={};m=0
    fl=set(re.findall(r'fild \w+ ptr \[ebp - 0x([0-9a-f]+)\]',open(f).read()))
    fl|={hex(int(x,16)+4)[2:] for x in fl}
    for l in open(f):
        a=re.match(r'\s*([0-9a-f]+)\s',l)
        if not a: continue
        off=int(a.group(1),16)-base
        if 'fild' not in l:
          for x in re.findall(r'ebp - 0x([0-9a-f]{1,5})\]',l):
            v=int(x,16)
            if x not in fl: m=max(m,v)
        out[off]=m
    return out
r=run(sys.argv[1],0x4afd38); o=run(sys.argv[2],0); st=int(sys.argv[3]) if len(sys.argv)>3 else 2000
def at(d,x):
    ks=[k for k in d if k<=x]; return d[max(ks)] if ks else 0
for x in range(0,47000,st): print(hex(x),hex(at(r,x)),hex(at(o,x)),hex(at(o,x)-at(r,x)) if at(o,x)>=at(r,x) else '-'+hex(at(r,x)-at(o,x)))
