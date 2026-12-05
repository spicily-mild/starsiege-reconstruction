# fearcc6 2026-12-04: slots.py OBJ VALUE: A-region slots (< 0xae0, use counts) of one case, retail vs ours (side by side). Derived from casefmax.py.
# fearcc 2026-12-04: per case (retail order): deepest frame offset reached INSIDE the case in retail and in ours (fild temps excluded),
# and the running maxima, to see which case's locals take more or less frame than retail's. usage (repo root, SS_WORK set):
#   .venv/bin/python -I recon/program/tools_cc_skel/casefmax.py OBJ
import sys,re,struct,csv,bisect
sys.path.insert(0,'scripts')
import switch_cases as S
c=S.c
LIM=int(sys.argv[3],16) if len(sys.argv)>3 else 0xae0
obj=sys.argv[1]; want='@ESBasePlugin@consoleCallback'; raddr=0x4afd38
pubs,segs,fix,names=c.parse_omf(obj)
ti=[si for si,sn in names.items() if sn=='_TEXT'][0]; seg=bytes(segs[ti])
lst=sorted((o,n) for n,(s,o) in pubs.items() if s==ti)
k,(off,nm)=[(k,x) for k,x in enumerate(lst) if want in x[1]][0]
end=lst[k+1][0] if k+1<len(lst) else len(seg)
cins=list(S.MD.disasm(seg[off:end],off))
ctab,ccases,cdef,cb=S.find_switch(cins,lambda x:struct.unpack_from('<I',seg,x)[0])
exe=c.load_exe(); rend=raddr+47668
rb=c.retail_bytes(exe,raddr,rend-raddr); rins=list(S.MD.disasm(rb,raddr))
rtab,rcases,rdef,rb_=S.find_switch(rins,lambda x:struct.unpack('<I',c.retail_bytes(exe,x,4))[0])
cbod,rbod=S.bodies(ccases,ctab,off,end),S.bodies(rcases,rtab,raddr,rend)
def flset(ins):
    fl={m for i in ins if i.mnemonic=='fild' for m in re.findall(r'ebp - (0x[0-9a-f]+)\]',i.op_str)}
    return fl|{hex(int(x,16)+4) for x in fl}
RFL=flset(rins); CFL=flset(cins)
def fmax(ins,fl):
    m=0
    for i in ins:
        for x in re.findall(r'ebp - (0x[0-9a-f]+)\]',i.op_str):
            if x not in fl and LIM > int(x,16): m=max(m,int(x,16))
    return m

import collections
want_v=int(sys.argv[2])
ra=rcases[want_v]; ca=ccases[want_v]
rbeg,rfin=rbod[ra]; cbeg,cfin=cbod[ca]
def slots(ins,fl):
    d=collections.Counter()
    for i in ins:
        for x in re.findall(r'ebp - (0x[0-9a-f]+)\]',i.op_str):
            if x not in fl and int(x,16)<LIM: d[int(x,16)]+=1
    return d
R=slots(S.MD.disasm(c.retail_bytes(exe,rbeg,rfin-rbeg),rbeg),RFL); C=slots(S.MD.disasm(seg[cbeg:cfin],cbeg),CFL)
print('retail:',' '.join('%x:%d'%(k,R[k]) for k in sorted(R)))
print('ours  :',' '.join('%x:%d'%(k,C[k]) for k in sorted(C)))
