"""Parse a Starsiege campaign save (savedGames/<name>), per the 1.004 save writer 0x55B838.
The file is one LZH stream (see lzh_decode.py). Reconstruction from the binary, not original code."""
import struct, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from lzh_decode import lzh_decode as lzh

class R:
    def __init__(s, d): s.d = d; s.p = 0
    def u32(s): v = struct.unpack_from('<I', s.d, s.p)[0]; s.p += 4; return v
    def f32(s): v = struct.unpack_from('<f', s.d, s.p)[0]; s.p += 4; return v
    def u8(s): v = s.d[s.p]; s.p += 1; return v
    def raw(s, n): v = s.d[s.p:s.p + n]; s.p += n; return v
    def str(s): n = s.u32(); return s.raw(n).rstrip(b'\0').decode('latin-1')

def pilot(r):                                   # 0x5592E8
    p = dict(id=r.u32())
    for k in ('name', 's24', 's28', 'face', 's2c'): p[k] = r.str()
    p['i14'], p['i18'], p['b10'] = r.u32(), r.u32(), r.u8()
    p['stats'] = [r.f32() for _ in range(10)]   # +0xF0..+0x114 (skill, accuracy, aggressiveness, ...)
    p['b30'], p['b31'] = r.u8(), r.u8()
    p['strings'] = [r.str() for _ in range(8)]  # +0x118..+0x134
    if r.u8():
        p['extra'] = [r.str() for _ in range(46)]
    return p

def inventory(r):                               # 0x55A050: SaveGame::Inventory payload, 5,408 bytes
    return dict(a=r.raw(0x400), b=r.raw(0x1000), c=r.raw(0x100), d=r.raw(0x20))

def campaign(r):                                # 0x55A4D4
    c = {k: r.str() for k in ('s0c', 's10', 's18', 's1c', 's20')}
    c['b30'] = r.u8()
    c.update({k: r.str() for k in ('s24', 's28', 's2c')})
    c['b14'] = r.u8(); n = r.u32()
    c['inventories'] = [inventory(r) for _ in range(n)]
    c['i_fe78'], c['i_fe74'], c['i_fe7c'] = r.u32(), r.u32(), r.u32()
    c['s_fe88'], c['s_fe8c'] = r.str(), r.str()
    return c

def parse(data):
    r = R(data); s = dict(version=r.u32())
    s['player'] = pilot(r)
    s['roster'] = [pilot(r) for _ in range(r.u32())]
    s['others'] = [pilot(r) for _ in range(r.u32())]
    s['campaign'] = campaign(r)
    s['inventory'] = inventory(r)
    s['s16e8'], s['s16ec'] = r.str(), r.str()
    s['squad_vehicles'] = [r.raw(r.u32()) for _ in range(4)]   # vehicle configs (HERC/TANK records)
    s['squad_slots'] = [struct.unpack('<i', r.raw(4))[0] for _ in range(3)]  # roster indices, -1 = empty
    s['pairs'] = [(r.str(), r.str()) for _ in range(r.u32())]
    s['strings'] = [r.str() for _ in range(r.u32())]
    s['end'] = (r.p, len(data))
    return s

if __name__ == '__main__':
    for fn in sys.argv[1:]:
        d = lzh(open(fn, 'rb').read()); s = parse(d)
        print(fn, 'version', hex(s['version']), 'decoded', len(d), 'parsed to', s['end'])
        print('  roster', len(s['roster']), 'others', len(s['others']), 'inventories', len(s['campaign']['inventories']),
              'squad slots', s['squad_slots'], 'vehicles', [v[:4] for v in s['squad_vehicles']],
              'pairs', len(s['pairs']), 'strings', len(s['strings']))
