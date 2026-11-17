"""Disassemble one public function of an OMF object (fixup bytes shown as-is; targets are unrelocated).
usage: .venv/bin/python scripts/objdis.py OBJ SYMBOL-SUBSTRING"""
import sys, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
pubs, segs, fix, names = c.parse_omf(sys.argv[1])
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for si, sn in names.items():
    if sn != '_TEXT': continue
    lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
    for k, (off, nm) in enumerate(lst):
        if sys.argv[2] not in nm: continue
        end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
        print(nm)
        for i in md.disasm(bytes(segs[si][off:end]), off):
            print('  %5x  %s %s%s' % (i.address, i.mnemonic, i.op_str, '   ; fixup' if any(i.address <= x < i.address + i.size for x in fix[si]) else ''))
