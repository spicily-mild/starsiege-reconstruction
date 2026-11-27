"""Walk a Starsiege .rec file (frame-stepped format; Starsiege files only, Tribes is reference), first read in the 1.004 code, checked
against retail 1.000 (the 1.004 exe's recording tools are known to be broken, owner 2026-11-23; files of different versions differ):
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
Reconstruction from the binary, not original code.
2026-11-23 (owner: make the .rec tools solid): client-1 kind 8 = a camera kind with no state (retail processRecorderStream 0x41a0c8 has
no case 8; the writer puts the kind byte only: 73,072 such records in the corpus); a timed layout (u32 ms before each record) is
refused as not Starsiege: retail 1.000 cannot write it (mode flag 0x714338 = 1 in the file, no code writes it); Tribes recordings use it; a
control block (kind 4.1) is sized per record (5 floats Herc/Tank, 8 Flyer) by what follows it (vehicle='auto', the default).
GATE (2026-11-26, again after the sticky control size: 75 distinct, 60 Starsiege, 59 to the end, the same one stop). GATE (2026-11-23): 71 distinct .rec held (data/, the archive's picks): 15 are Tribes recordings (trorbs.zip), not Starsiege; of the 56
Starsiege ones 55 walk to their end byte for byte (V 001.000r 16, V 000.147r-0.305r 39), 1 stops: Daves_Example.rec of the Oct 1998
pick (a pre-release layout). Events (ssnet.py) of 67,230 packets: 99 fail (0.15%; 89 in the campaign cinematics cin*.rec): event
types without an unpacker yet (0x41d 19, 0x429 7, 0x47e 4, 0x436 4, 0x476 4, 0x41e 3), RemoteCreateEvent (7), and EOF after them.
Flyer control block (2026-11-26): tested on the lab's four R-033 (a) recordings (retail 1.000 server, 1.003r client, a Banshee):
all four walk to their end with the size kept from the previous block (one player vehicle per file); before that, three stopped."""
import struct, sys, collections
CONTROL = {'herc': 20, 'tank': 20, 'flyer': 32}
def _client1(d, p, vehicle, stats):
    """one record of recorder client 1 (PlayerPacketStreamClient::processRecorderStream, retail 0x41a0c8) at P (after the type byte);
    -> new position, or a string saying why it stops. VEHICLE 'auto' sizes a control block (kind 4.1) by what follows it."""
    sub = d[p]; p += 1; stats[f'c1.{sub}'] += 1
    if sub == 1:                              # retail: u8 length + version text ("V 001.000r") + 2 floats; some recordings
        if d[p + 1:p + 3] == b'V ': n = d[p]; p += 1 + n + 8   # (Daves_Example and 15 more) carry no text, only 3 floats
        else: p += 12; stats['c1.1.noversion'] += 1
    elif sub in (2, 8):                       # 2: playback ends; 8: a camera kind with no state (the writer puts only the kind byte)
        pass
    elif sub == 3: p += 5
    elif sub == 4:
        k = d[p]; p += 1; stats[f'c1.4.{k}'] += 1
        if k == 0: p += 8
        elif k == 1:
            if vehicle != 'auto': p += CONTROL[vehicle]
            else: p += _control_size(d, p, stats)
        elif k == 2: p += 4
        elif k in (3, 5): p += 1
        elif k == 4:
            n = d[p]; p += 1
            for _ in range(n):
                m = d[p]; p += 1 + m
        elif k == 6: pass
        else: return f'vehicle record kind {k} at 0x{p-1:x}'
    elif sub == 5:
        fl = d[p]; p += 1
        if fl & 1: p += 4
        p += 12 * sum(1 for b in (2, 4, 8, 16) if fl & b)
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
        fl = d[p]; p += 1
        if fl: p += 16
    else:
        return f'client 1 subtype {sub} at 0x{p-2:x}'
    return p

_MODE = {}
def _next_ok(d, p):
    """is P the start of a plausible next record (in the mode being walked)?"""
    if p > len(d): return False
    if p == len(d): return True
    if _MODE.get('timed'):
        if p + 4 > len(d): return False
        t = struct.unpack_from('<I', d, p)[0]
        return t == 0xFFFFFFFF or (p + 4 < len(d) and d[p + 4] in (0xFF, 1) and t >= _MODE.get('t', 0))
    return d[p] in (0xFF, 0xFE, 1)

def _control_size(d, p, stats):
    """a vehicle control block is 5 floats (Herc, Tank) or 8 (Flyer): Vehicle slot 76 of the controlled vehicle"""
    # sticky (2026-11-26, lab R-033 (a)): a recording holds only the recording player's vehicle, so the size of the previous block
    # is tried first; trying 20 first lost three Flyer recordings when byte 20 of a 32-byte block happened to be 0xFE.
    # Retail sizes: Flyer::readRecordedControls 0x4427e8 reads 8 x 4 bytes (+0xb40..+0xb54, +0xb70, +0xb74).
    order = ((20, 'herc'), (32, 'flyer'))
    if _MODE.get('control') == 32: order = order[::-1]
    for n, k in order:
        if _next_ok(d, p + n): stats[f'control.{k}'] += 1; _MODE['control'] = n; return n
    stats['control.unsure'] += 1; return _MODE.get('control', 20)

def walk(d, verbose=False, vehicle='auto', packets=None, timed=None):
    """walk a recording: frame-stepped (0xFE ends a frame, FF FF FF ends the file) or timed (a u32 time in ms before each
    record, u32 FFFFFFFF ends it); TIMED None = decide from the first record. -> dict(stop, pos, size, stats, frames, ...)"""
    mgr, own = struct.unpack_from('<II', d, 0)
    if timed is None: timed = len(d) > 8 and d[8] not in (0xFF, 0xFE, 1)
    if timed:                                  # Starsiege-only tool (owner, 2026-11-23): retail 1.000 never writes the timed layout
        return dict(stop='not a Starsiege recording: timed layout (Tribes recordings use it; Starsiege 1.000 cannot write it)',
                    stats=collections.Counter(), frames=0, timed=True, version=None)
    _MODE.clear(); _MODE['timed'] = timed
    p = 8; frames = 0; stats = collections.Counter(); last = None; tm = 0
    while p < len(d):
        if timed:
            if p + 4 > len(d): break
            tm = struct.unpack_from('<I', d, p)[0]; p += 4
            if tm == 0xFFFFFFFF: stats['end'] += 1; break
            _MODE['t'] = tm
        t = d[p]; p += 1
        if t == 0xFF:
            (n,) = struct.unpack_from('<H', d, p); p += 2
            if n == 0xFFFF: stats['end'] += 1; break
            if packets is not None: packets.append((tm if timed else frames, d[p:p+n]))
            p += n; stats['packet'] += 1
        elif t == 0xFE and not timed:
            frames += 1; stats['frame'] += 1
        elif t == 1:
            r = _client1(d, p, vehicle, stats)
            if isinstance(r, str): return dict(stop=r, stats=stats, frames=frames, last=last, timed=timed)
            p = r
        else:
            return dict(stop=f'unknown type 0x{t:02x} at 0x{p-1:x}', stats=stats, frames=frames, last=last, timed=timed)
        last = p
    i = d.find(b'V 0', 8, 8 + 300)              # the protocol version of the kind-1 record: files of different versions differ
    ver = d[i:i + 10].decode('latin-1') if i >= 0 else None
    return dict(stop='eof' if p >= len(d) else 'end marker', pos=p, size=len(d), stats=stats, frames=frames, header=(mgr, own),
                timed=False, version=ver)

if __name__ == '__main__':
    for fn in sys.argv[1:]:
        print(fn, walk(open(fn, 'rb').read(), True, __import__('os').environ.get('SSVEH', 'auto')))
