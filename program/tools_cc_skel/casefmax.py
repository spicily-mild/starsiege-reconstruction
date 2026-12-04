# fearcc 2026-12-04: per case (retail order): deepest frame offset reached INSIDE the case in retail and in ours (fild temps excluded),
# and the running maxima, to see which case's locals take more or less frame than retail's. usage (repo root, SS_WORK set):
#   .venv/bin/python -I recon/program/tools_cc_skel/casefmax.py OBJ
import sys,re,struct,csv,bisect
sys.path.insert(0,'scripts')
import switch_cases as S
c=S.c
LIM=int(sys.argv[2],16) if len(sys.argv)>2 else 0x23e4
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
groups={}
for v in sorted(rcases): groups.setdefault(rcases[v],[]).append(v)
rm=cm=0
print('value  retail_in ours_in | run_retail run_ours diff')
for ra,vals in sorted(groups.items()):
    if ra==rdef: continue
    ca=ccases.get(vals[0])
    if ca is None or ca==cdef or ca not in cbod: continue
    rbeg,rfin=rbod[ra]; cbeg,cfin=cbod[ca]
    ri=[i for i in S.MD.disasm(c.retail_bytes(exe,rbeg,rfin-rbeg),rbeg)]
    ci=[i for i in S.MD.disasm(seg[cbeg:cfin],cbeg)]
    a,b=fmax(ri,RFL),fmax(ci,CFL); rm=max(rm,a); cm=max(cm,b)
    print('%-5d %#6x %#6x | %#6x %#6x %+d'%(vals[0],a,b,rm,cm,cm-rm))
