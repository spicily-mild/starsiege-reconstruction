# usage: seg.py OBJ START END  -> disassemble bytes [START,END) of the object's first segment (compiled side), for the statics port_file does not list
import sys
sys.path.insert(0,'scripts')
import calibrate as c, capstone
pubs,segs,fix,names=c.parse_omf(sys.argv[1])
t=bytes(segs[1][int(sys.argv[2],0):int(sys.argv[3],0)])
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(t,int(sys.argv[2],0)): print(hex(i.address),i.mnemonic,i.op_str)
