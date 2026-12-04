"""usage: odis.py OBJ SYMSUB START END  -- disassemble ours bytes [START,END) of a function (objdis stops at a jump table)."""
import sys
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/scripts')
import calibrate as c, capstone
obj,want,a,b=sys.argv[1],sys.argv[2],int(sys.argv[3],0),int(sys.argv[4],0)
pubs,segs,fix,names=c.parse_omf(obj)
si=[s for s,n in names.items() if n=='_TEXT'][0]
off=[o for n,(s,o) in pubs.items() if s==si and want in n][0]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in md.disasm(bytes(segs[si][off+a:off+b]),a):
    print('%x  %s %s'%(i.address,i.mnemonic,i.op_str))
