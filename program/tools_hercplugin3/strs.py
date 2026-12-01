# prints, for the range of HercPlugin::consoleCallback, every string pushed/loaded (addr: string) and call targets. usage: .venv/bin/python -I recon/program/tools_hercplugin3/strs.py LO HI
import sys, os, re
sys.path.insert(0, os.getcwd() + '/scripts')
import calibrate as c, capstone
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
exe = c.load_exe(); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def cstr(a):
    try: b = c.retail_bytes(exe, a, 80)
    except Exception: return None
    s = b.split(b'\0')[0]
    return s.decode('latin1') if len(s) >= 2 and all(32 <= x < 127 for x in s) else None
for i in md.disasm(c.retail_bytes(exe, lo, hi - lo), lo):
    m = re.findall(r'0x([0-9a-f]{6,7})\b', i.op_str)
    if i.mnemonic in ('push', 'mov') and m:
        s = cstr(int(m[0], 16))
        if s: print('%x: %r' % (i.address, s))
    if i.mnemonic == 'call' and m: print('%x:   call %s' % (i.address, m[0]))
