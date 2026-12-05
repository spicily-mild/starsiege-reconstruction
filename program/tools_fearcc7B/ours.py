# fearcc7_B: print our compiled consoleCallback instructions in an offset range. usage: ours.py OBJ LO HI (hex, function-relative)
import sys; sys.path.insert(0,'scripts')
import switch_cases as S
c=S.c; obj=sys.argv[1]; lo=int(sys.argv[2],16); hi=int(sys.argv[3],16)
pubs,segs,fix,names=c.parse_omf(obj)
ti=[si for si,sn in names.items() if sn=='_TEXT'][0]; seg=bytes(segs[ti])
lst=sorted((o,n) for n,(s,o) in pubs.items() if s==ti)
k,(off,nm)=[(k,x) for k,x in enumerate(lst) if '@ESBasePlugin@consoleCallback' in x[1]][0]
end=lst[k+1][0] if k+1<len(lst) else len(seg)
S.MD.skipdata=True
for i in S.MD.disasm(seg[off+lo:off+hi],lo):
    if lo<=i.address<hi: print('%x  %s %s'%(i.address,i.mnemonic,i.op_str))
