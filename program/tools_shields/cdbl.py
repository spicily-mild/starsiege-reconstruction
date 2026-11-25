"""Print the double / float at retail addresses: python3 -I cdbl.py ADDR [ADDR...]; the shortest decimal that gives the same bits.
Reads data/builds/Starsiege_1000_retail.exe through retdata.py (image base 0x400000 mapping done there)."""
import struct, subprocess, sys, re
ROOT = __file__.rsplit('/recon/', 1)[0]
def raw(a, n):
    out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/retdata.py', hex(a), hex(n)], capture_output=True, text=True).stdout
    b = b''
    for line in out.splitlines():
        m = re.match(r'([0-9a-f]+)\s+((?:[0-9a-f]{2} ){1,16})', line)
        if m: b += bytes.fromhex(m.group(2).replace(' ', ''))
    return b[:n]
def short(v, fmt):
    for p in range(1, 18):
        s = '%.*g' % (p, v)
        if struct.pack(fmt, float(s)) == struct.pack(fmt, v): return s
    return repr(v)
for a in sys.argv[1:]:
    a = int(a, 16)
    b = raw(a, 8)
    print(hex(a), 'double', short(struct.unpack('<d', b)[0], '<d'), ' float', short(struct.unpack('<f', b[:4])[0], '<f'))
