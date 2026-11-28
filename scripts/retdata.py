"""Show retail bytes at an address as hex, dwords, floats and the strings in the range (game data, constants, string pools).
usage: python3 -I scripts/retdata.py ADDR [NBYTES=0x40 | END] [--floats] [--strings]      (a second argument above ADDR is an END address)
  default: hex rows of 16 B with the dword and float value of each aligned dword; --strings: only the NUL-separated strings;
  --floats: one float per dword. Retail 1.000 addresses (data/builds/Starsiege_1000_retail.exe). Ninth session."""
import sys, os, struct
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
args = [x for x in sys.argv[1:] if not x.startswith('--')]
if not args: sys.exit(__doc__)
a = int(args[0], 16); n = int(args[1], 0) if len(args) > 1 else 0x40
if n > a: n -= a                      # an END address, as retdis.py and blockmap.py take it (2026-11-28)
b = c.retail_bytes(c.load_exe(), a, n)
if not b: sys.exit('%#x is not inside a section of the retail exe' % a)
if '--strings' in sys.argv:
    o = 0
    for s in b.split(b'\0'):
        if s: print('%x  %r' % (a + o, s.decode('latin-1')))
        o += len(s) + 1
elif '--floats' in sys.argv:
    for o in range(0, len(b) - 3, 4): print('%x  %08x  %g' % (a + o, struct.unpack_from('<I', b, o)[0], struct.unpack_from('<f', b, o)[0]))
else:
    for o in range(0, len(b), 16):
        row = b[o:o + 16]
        dw = ' '.join('%08x' % struct.unpack_from('<I', row, k)[0] for k in range(0, len(row) - 3, 4))
        txt = ''.join(chr(x) if 32 <= x < 127 else '.' for x in row)
        print('%x  %-47s  %-35s  %s' % (a + o, row.hex(' '), dw, txt))
