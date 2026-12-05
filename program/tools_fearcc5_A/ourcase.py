# usage: ourcase.py OBJ START_HEX END_HEX : our compiled consoleCallback bytes disassembled (objdis stops at the inline table)
import sys
sys.path.insert(0,'scripts')
import calibrate as c, capstone
pubs,segs,fix,names=c.parse_omf(sys.argv[1])
ti=[si for si,sn in names.items() if sn=='_TEXT'][0]; seg=bytes(segs[ti])
off=[o for n,(s,o) in pubs.items() if 'consoleCallback' in n][0]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
a=int(sys.argv[2],16);b=int(sys.argv[3],16)
for i in md.disasm(seg[off+a:off+b],a):
    print('%x  %s %s'%(i.address,i.mnemonic,i.op_str))
