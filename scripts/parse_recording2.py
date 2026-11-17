"""Walk a Starsiege .rec file (untimed / frame-stepped format), per the 1.004 code:
  header: u32 managerId, u32 ownId
  records: u8 type
     0xFF: u16 len (0xFFFF = end), len bytes of packet (BitStream)
     0xFE: end of frame
     other t: recorder client t reads its own record (client 1 = PlayerPacketStreamClient,
              0x41C7B0): u8 subtype; 1 = u8 len + version string + 2 floats; 2 = end; 3 = u8 + u32;
              4 = vehicle record (0x4793E4): u8 k; 0: 8 bytes (action event); 1: vehicle control
                  block (Vehicle vfunc 76: Herc/Tank 5 floats, Flyer 8 floats); 2: u32 target id;
                  3: u8 (pilot+0xE4); 4: weapon-group table (u8 n; n x (u8 m; m x u8)); 5: u8; 6: none
              5 = camera (0x406CE4): u8 flags; &1 u32 object id; &2,&4,&8,&16 each 12 bytes
              6 = 0x40A494: u8 a; if a: u8 b; b==0: 20 + 24 bytes; else u8 c; c: 52 bytes; then 24 bytes
              7 = 0x493C28: 76 bytes (view/orbit state)
              9 = chat message (0x55D070): u32,u32,u8,u32, u32 n + n bytes, u32 n + n bytes, u8 f; f: 4+12
Reconstruction from the binary, not original code."""
import struct, sys, collections
CONTROL = {'herc': 20, 'tank': 20, 'flyer': 32}
def walk(d, verbose=False, vehicle='herc', packets=None):
    p = 8; frames = 0; stats = collections.Counter(); last = None
    mgr, own = struct.unpack_from('<II', d, 0)
    while p < len(d):
        t = d[p]; p += 1
        if t == 0xFF:
            (n,) = struct.unpack_from('<H', d, p); p += 2
            if n == 0xFFFF: stats['end'] += 1; break
            if packets is not None: packets.append((frames, d[p:p+n]))
            p += n; stats['packet'] += 1
        elif t == 0xFE:
            frames += 1; stats['frame'] += 1
        elif t == 1:
            sub = d[p]; p += 1; stats[f'c1.{sub}'] += 1
            if sub == 1:
                n = d[p]; s = d[p+1:p+1+n].decode('latin-1'); p += 1 + n
                f1, f2 = struct.unpack_from('<ff', d, p); p += 8
                if verbose: print('version', repr(s), f1, f2)
            elif sub == 2: pass
            elif sub == 3: p += 5
            elif sub == 4:
                k = d[p]; p += 1; stats[f'c1.4.{k}'] += 1
                if k == 0: p += 8
                elif k == 1: p += CONTROL[vehicle]
                elif k == 2: p += 4
                elif k in (3, 5): p += 1
                elif k == 4:
                    n = d[p]; p += 1
                    for _ in range(n):
                        m = d[p]; p += 1 + m
                elif k == 6: pass
                else: return dict(stop=f'vehicle record kind {k} at 0x{p-1:x}', stats=stats, frames=frames)
            elif sub == 5:
                f = d[p]; p += 1
                if f & 1: p += 4
                p += 12 * sum(1 for b in (2, 4, 8, 16) if f & b)
            elif sub == 6:
                a = d[p]; p += 1
                if a:
                    b = d[p]; p += 1
                    if b == 0: p += 20 + 24
                    else:
                        c = d[p]; p += 1
                        if c: p += 52
                        p += 24
            elif sub == 7: p += 76
            elif sub == 9:
                p += 13
                for _ in range(2):
                    (n,) = struct.unpack_from('<i', d, p); p += 4 + max(n, 0)
                f = d[p]; p += 1
                if f: p += 16
            else:
                return dict(stop=f'client 1 subtype {sub} at 0x{p-2:x}', stats=stats, frames=frames, last=last)
        else:
            return dict(stop=f'unknown type 0x{t:02x} at 0x{p-1:x}', stats=stats, frames=frames, last=last)
        last = p
    return dict(stop='eof' if p >= len(d) else 'end marker', pos=p, size=len(d), stats=stats, frames=frames, header=(mgr, own))
if __name__ == '__main__':
    for fn in sys.argv[1:]:
        print(fn, walk(open(fn, 'rb').read(), True, sys.argv[0] and __import__('os').environ.get('SSVEH', 'herc')))
