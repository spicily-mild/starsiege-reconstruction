# Dump a retail Borland type descriptor (@$xt$): size, destructible-subobject counts (+0x20/+0x24), base / vbase / member lists by name.
# usage (repo root): .venv/bin/python -I recon/program/tools_pertag/xtdump.py 0xADDR... (165th; checked on HudMtrRadar 0x4ca53c, HudMtrCtrl 0x45b20c against hand reads)
# dump a Borland type descriptor's base and member lists (retail): name, then (xt name, offset) pairs
import sys, struct
sys.path.insert(0, 'scripts'); from delink import PE
pe = PE('data/builds/Starsiege_1000_retail.exe')
def rd(a, n): return pe.read(a, n)
def u32(a): return struct.unpack('<I', rd(a, 4))[0]
def name(a):
    no = struct.unpack('<H', rd(a + 6, 2))[0]; b = rd(a + no, 80); return b.split(b'\0')[0].decode('latin1')
for x in sys.argv[1:]:
    a = int(x, 16); nm = name(a); no = struct.unpack('<H', rd(a + 6, 2))[0]
    p = a + no + len(nm) + 1; p = (p + 3) & ~3
    print('%s size %#x dtorcnt %d,%d  %s' % (x, u32(a), u32(a + 0x20), u32(a + 0x24), nm))
    for lst in ('bases', 'vbases', 'members'):
        while True:
            t = u32(p); 
            if t == 0: p += 4; break
            o = u32(p + 4); print('   %-7s +%#x %s (%#x)' % (lst, o, name(t), t)); p += 8 if lst == 'members' else 12
