# Is a candidate beyond the cap reloaded like a spilled candidate (edx/ecx scratch) or like a plain local (eax)?
import sys
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def U(v,k): return ''.join('g1(%s);'%v for _ in range(k))
def fn(name,nfill,puses,inloop):
    s='void %s(){'%name
    s+=''.join('int f%d=h(%d);'%(i,200+i) for i in range(nfill))
    s+='S*p=(S*)mk(1);'
    body=''.join('g1(p->b);g1(p->a);' for _ in range(puses))
    s+=('while(cond(0)){%s}'%body) if inloop else body
    s+=''.join(U('f%d'%i,4) for i in range(nfill))+'}'
    return s
HD='struct S{int a,b;};\n'
fs={'cap_p3':fn('cap_p3',40,3,True),'cap_p1':fn('cap_p1',40,1,False),'few_p3':fn('few_p3',3,3,True),'few_p1':fn('few_p1',3,1,False),'few_spill':fn('few_spill',8,1,False)}
out,msg=build('beyond',fs,HDR+HD)
for k,v in out.items():
    ls=[l.strip() for l in v.splitlines()]
    i=[j for j,l in enumerate(ls) if 'call' in l and 'mk' in l]
    print(k); print('\n'.join(ls[i[0]-1:i[0]+9]) if i else v[:400])
