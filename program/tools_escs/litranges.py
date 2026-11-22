"""Per function of the ESCSDelegate range (retail 0x45c838-0x460a44): the literal addresses (0x6c3b9c-0x6c4318) its code references, the end of its
last literal (NUL included) and whether that end is dword aligned. Used to find cut points for partial files (HARNESS: Partial files).
usage: .venv/bin/python -I recon/program/tools_escs/litranges.py"""
import sys, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
exe = c.load_exe()
starts = [0x45c800,0x45c808,0x45c838,0x45c8a0,0x45cd58,0x45ce20,0x45cecc,0x45d5c8,0x45dff8,0x45e084,0x45e0cc,0x45e444,0x45e4b0,0x45e57c,0x45e8e0,0x45ea20,0x45eb44,0x45eed0,0x45f380,0x45f6c8,0x45fa54,0x45fb84,0x45fbf8,0x45fdf8,0x45ff3c,0x46009c,0x460180,0x4602b8,0x460350,0x4603c8,0x46040c,0x460454,0x4604cc,0x4605e4]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
lo, hi = 0x6c3b9c, 0x6c4318
# literal table: addresses of NUL-terminated strings in [lo,hi)
data = c.retail_bytes(exe, lo, hi - lo)
for a, b in zip(starts, starts[1:] + [0x460a44]):
    code = c.retail_bytes(exe, a, b - a)
    refs = set()
    for i in md.disasm(code, a):
        for m in re.finditer(r'0x([0-9a-f]{6,7})\b', i.op_str):
            v = int(m.group(1), 16)
            if lo <= v < hi: refs.add(v)
    if not refs: print('%x-%x  no literals' % (a, b)); continue
    last = max(refs); e = last + data[last - lo:].index(b'\0') + 1
    print('%x-%x  literals %x..%x end %x %s' % (a, b, min(refs), last, e, 'ALIGNED' if e % 4 == 0 else ''))
