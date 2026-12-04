"""usage: .venv/bin/python -I recon/program/tools_dc_skel/ours_range.py OBJ LO HI : disassemble our consoleCallback bytes in [LO,HI) (objdis stops at the jump table)."""
import sys,os
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0,R+'/scripts')
import calibrate as c, capstone, obj_externs as oe
obj=sys.argv[1]; lo=int(sys.argv[2],0); hi=int(sys.argv[3],0)
pubs,segs,fix,names=c.parse_omf(obj)
si=[s for s,n in names.items() if n=='_TEXT'][0]
off=[o for n,(s,o) in pubs.items() if s==si and 'consoleCallback' in n][0]
tgt={}
for seg,o,sr,kind,name,add in oe.fixups(obj):
    if seg=='_TEXT': tgt[o]=name
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in md.disasm(bytes(segs[si][off+lo:off+hi]),lo):
    t=[tgt[x+off] for x in range(i.address,i.address+i.size) if x+off in tgt]
    print('%5x  %s %s %s'%(i.address,i.mnemonic,i.op_str,('; '+t[0][:50]) if t else ''))
