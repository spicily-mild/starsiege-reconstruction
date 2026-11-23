"""Starsiege network packet decoder (analysis tool; independent reimplementation of behaviour
first read in the 1.004 exe, now checked against retail 1.000). Packet = PacketStream header + per-client sections.
Huffman tables are read from the exe itself: retail 1.000 (freq table 0x6e928c, char-type table 0x71c592; the default) or
1.004 (0x710748, 0x744ACA; reference only). Both exes hold the same two tables byte for byte (2026-11-23)."""
import struct, sys, os
sys.dont_write_bytecode = True      # run in place from the exchange: leave no __pycache__ there (2026-11-23)
sys.path.insert(0, os.path.dirname(__file__))
from ssbits import Bits

def _exe_reader(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]
    so = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    secs = [struct.unpack_from('<8sIIII', d, so + 40 * i) for i in range(n)]
    def off(va):
        for _, vs, va0, rs, ro in secs:
            if va0 <= va - 0x400000 < va0 + max(vs, rs): return ro + va - 0x400000 - va0
    return d, off

# (frequency table, char-type table) by exe: retail 1.000 first (the target; HuffmanProcessor::buildTables 0x55bee4 loads the
# frequency table with `mov edi, 0x6e928c`), 1.004 as reference only (its recorder is known to be broken, owner 2026-11-23)
TABLES = (('retail 1.000', 0x6e928c, 0x71c592, b'\xbf\x8c\x92\x6e\x00'), ('1.004', 0x710748, 0x744ACA, b'\xbf\x48\x07\x71\x00'))

class Huff:
    def __init__(self, exe):
        d, off = _exe_reader(exe)
        for name, fa, ca, code in TABLES:
            if code in d: break
        else: raise ValueError('%s: neither retail 1.000 nor 1.004 (no reference to a known Huffman frequency table)' % exe)
        self.exe = name
        freq = struct.unpack_from('<256I', d, off(fa)); ct = struct.unpack_from('<256H', d, off(ca))
        leafw = [freq[i] + (1 if ct[i] & 0x104 else 0) + 1 for i in range(256)]
        nodes = [None]                     # node 0 reserved for the root
        lst = [('L', i) for i in range(256)]
        w = lambda e: nodes[e[1]][0] if e[0] == 'N' else leafw[e[1]]
        ref = lambda e: e[1] if e[0] == 'N' else -(e[1] + 1)
        n = 256
        while n != 1:
            m1, m2 = 0xFFFFFFFE, 0xFFFFFFFF; a = b = -1
            for i in range(n):
                x = w(lst[i])
                if x < m1: b, a, m2, m1 = a, i, m1, x
                elif x < m2: b, m2 = i, x
            nodes.append((w(lst[a]) + w(lst[b]), ref(lst[a]), ref(lst[b])))
            lo, hi = min(a, b), max(a, b)
            lst[lo] = ('N', len(nodes) - 1)
            if b != n - 1: lst[hi] = lst[n - 1]
            n -= 1
        nodes[0] = nodes[lst[0][1]]
        self.nodes = nodes
    def read(self, bs):
        if bs.flag():
            n = bs.int(8); out = bytearray()
            for _ in range(n):
                i = 0
                while i >= 0:
                    i = self.nodes[i][2] if bs.flag() else self.nodes[i][1]
                out.append(-(i + 1))
            return out.decode('latin-1')
        n = bs.int(8); return bs.bytes(n).decode('latin-1')

def base_unpack(bs):           # 0x590D44: SimEvent address
    if bs.flag(): return ('ghost', bs.int(10))
    if bs.flag(): return ('obj', bs.int(10))
    return ('id', bs.int(32))

def s8(bs): n = bs.int(8); return bs.bytes(n).decode('latin-1')

def ev_message(bs):
    a = base_unpack(bs)
    for nb in (1, 4, 8, 16, 32):
        if bs.flag(): return dict(to=a, msg=bs.int(nb))
    return dict(to=a, msg=None)

EVENTS = {}   # type -> (name, fn(bs, huff))
def ev(t, name):
    def deco(fn): EVENTS[t] = (name, fn); return fn
    return deco

ev(0x401, 'SimMessageEvent')(lambda bs, h: ev_message(bs))
@ev(0x408, 'SimConsoleEvent')
def _(bs, h):
    n = bs.int(5); return dict(argv=[h.read(bs) for _ in range(max(n, 1))])
@ev(0x40F, 'Sfx::SoundEvent')
def _(bs, h):
    a = base_unpack(bs); ch = bs.int(2); name = h.read(bs); x = bs.int(32)
    pos = [bs.int(24) for _ in range(3)] if bs.flag() else None
    return dict(to=a, ch=ch, sound=name, x=x, pos=pos)
@ev(0x423, 'SimSoundSequenceEvent')
def _(bs, h):
    a = base_unpack(bs); x = bs.int(32); c = bs.int(6); f = bs.flag()
    return dict(to=a, x=x, c=c, extra=bs.bytes(0x34).hex() if f else None)
@ev(0x425, 'SimPathEvent')
def _(bs, h):
    a = base_unpack(bs); pid = bs.int(32)
    if not bs.flag(): return dict(to=a, path=pid, points=None)
    closed = bs.flag(); n = struct.unpack('<i', bs.bytes(4))[0]
    return dict(to=a, path=pid, closed=closed, points=[bs.bytes(0x30).hex() for _ in range(max(n, 0))])
ev(0x445, 'SimCameraOrbitEvent')(lambda bs, h: dict(obj=bs.int(10) if bs.flag() else None, data=bs.bytes(12).hex()))
@ev(0x447, 'SimCameraEasyEvent')
def _(bs, h):
    a = bs.int(4); o1 = bs.int(10) if bs.flag() else None; o2 = bs.int(10) if bs.flag() else None
    return dict(a=a, o1=o1, o2=o2, b=bs.int(4), data=bs.bytes(28).hex())
ev(0x44A, 'WeaponArrayMountEvent')(lambda bs, h: dict(data=bs.bytes(8).hex()))
ev(0x44C, 'VehicleCreateRequestEvent')(lambda bs, h: dict(vehicle=bs.int(8) - 2))
@ev(0x44D, 'PlayerAddEvent')
def _(bs, h):
    pid = struct.unpack('<I', bs.bytes(4))[0]; name = s8(bs); n2 = s8(bs); t = bs.bytes(1)[0]
    a, b = struct.unpack('<II', bs.bytes(8)); return dict(player=pid, name=name, s2=n2, team=t, a=a, b=b)
ev(0x44E, 'PlayerRemoveEvent')(lambda bs, h: dict(player=struct.unpack('<I', bs.bytes(4))[0]))
@ev(0x450, 'ChatEvent')
def _(bs, h):
    a = base_unpack(bs); r = dict(to=a, x=bs.int(12), sender=bs.int(10) + 0x800, ch=bs.int(4), y=bs.int(16))
    if bs.flag(): r['name'] = bs.bytes(bs.int(6)).decode('latin-1')
    if bs.flag(): r['text'] = bs.bytes(bs.int(9)).decode('latin-1')
    if bs.flag(): r['pos'] = (bs.int(32), [bs.int(24) for _ in range(3)])
    return r
@ev(0x453, 'ESDestroyEvent')
def _(bs, h):
    a = base_unpack(bs); return dict(to=a, k=bs.int(7), v=[bs.sint(10) for _ in range(6)])
@ev(0x456, 'PlayerReadyEvent')
def _(bs, h):
    a = base_unpack(bs); return dict(to=a, data=bs.bytes(9).hex())
@ev(0x457, 'PlayerSelectVehicleEvent')
def _(bs, h):
    # pack 0x423C94: u32 player id (+0x28), flag, int(8) length, then a persisted Vehicle object
    # (HERC/TANK/FLYR tag, size, version, LZH payload; see VEHICLE_CONFIG_FORMAT.md)
    a = base_unpack(bs); pid = struct.unpack('<I', bs.bytes(4))[0]
    blob = bs.bytes(bs.int(8)).hex() if bs.flag() else None
    return dict(to=a, player=pid, blob=blob)
@ev(0x458, 'PlayerInfoEvent')
def _(bs, h):
    a = base_unpack(bs); pid = struct.unpack('<I', bs.bytes(4))[0]; n1 = s8(bs); n2 = s8(bs)
    return dict(to=a, player=pid, name=n1, s2=n2, t=bs.bytes(1)[0])
@ev(0x45A, 'FadeEvent')
def _(bs, h): return dict(k=bs.int(2), data=bs.bytes(16).hex())
ev(0x45B, 'MissionInfoEvent')(lambda bs, h: dict(to=base_unpack(bs), text=s8(bs)))
@ev(0x45E, 'MissionEndNotifyEvent')
def _(bs, h):
    a = base_unpack(bs); n = bs.bytes(1)[0]; return dict(to=a, text=bs.bytes(n).decode('latin-1') if n else '')
@ev(0x45F, 'ScoreColumnInfoEvent')
def _(bs, h):
    a = base_unpack(bs); f = bs.flag(); x = struct.unpack('<4i', bs.bytes(16))
    return dict(to=a, f=f, x=x[:3], text=bs.bytes(max(x[3], 0)).decode('latin-1'))
@ev(0x460, 'ScoreRowInfoEvent')
def _(bs, h):
    a = base_unpack(bs); f = bs.flag(); x = struct.unpack('<2i', bs.bytes(8))
    return dict(to=a, f=f, row=x[0], text=bs.bytes(max(x[1], 0)).decode('latin-1'))
ev(0x461, 'ScoreInfoRequestEvent')(lambda bs, h: dict(to=base_unpack(bs), data=bs.bytes(8).hex()))
ev(0x463, 'PlayerSuicideEvent')(lambda bs, h: dict(to=base_unpack(bs), data=bs.bytes(4).hex()))
ev(0x465, 'ServerPriorityMessageEvent')(lambda bs, h: dict(to=base_unpack(bs), text=s8(bs)))
ev(0x466, 'ESRegenEvent')(lambda bs, h: dict(to=base_unpack(bs), k=bs.int(7)))
ev(0x468, 'HostilitiesChangedEvent')(lambda bs, h: dict(teams=[bs.int(4) for _ in range(4)]))
@ev(0x46A, 'HudTimerEvent')
def _(bs, h):
    k = bs.int(3); s = h.read(bs); t = bs.int(14) if bs.flag() else None
    return dict(k=k, text=s, t=t, f=bs.flag())
@ev(0x46B, 'ESNavMarkerEvent')
def _(bs, h):
    o = bs.int(10) if bs.flag() else None; return dict(obj=o, on=bs.flag())
@ev(0x46C, 'ChannelEvent')
def _(bs, h):
    a = base_unpack(bs); x = bs.int(16); k = bs.int(2); r = dict(to=a, x=x, k=k)
    if k == 0: r['a'], r['b'] = bs.int(2) + 1, bs.int(3) + 1
    return r
ev(0x46E, 'HudMapViewOffsetEvent')(lambda bs, h: dict(data=bs.bytes(8).hex()))
@ev(0x46F, 'GameInfoEvent')
def _(bs, h):
    a = base_unpack(bs); n = struct.unpack('<i', bs.bytes(4))[0]; return dict(to=a, text=bs.bytes(max(n, 0)).decode('latin-1'))
ev(0x470, 'DropPodParamEvent')(lambda bs, h: dict(data=bs.bytes(24).hex()))
@ev(0x471, 'CDAudioCommandEvent')
def _(bs, h):
    a = base_unpack(bs); c, n = struct.unpack('<2i', bs.bytes(8)); return dict(to=a, cmd=c, args=[bs.bytes(4).hex() for _ in range(max(n, 0))])
@ev(0x472, 'PreLoadEvent')
def _(bs, h):
    a = base_unpack(bs); n = struct.unpack('<i', bs.bytes(4))[0]; s = bs.bytes(max(n, 0)).decode('latin-1')
    return dict(to=a, file=s, x=bs.bytes(4).hex())
ev(0x473, 'SplineUpdateEvent')(lambda bs, h: dict(to=base_unpack(bs), x=bs.bytes(4).hex()))
ev(0x474, 'SimCameraOrbitKilledByEvent')(lambda bs, h: dict(text=bs.bytes(bs.int(7)).decode('latin-1')))
ev(0x475, 'CameraLockFocusEvent')(lambda bs, h: dict(on=bs.flag()))
# events that only carry the base address (shared 0x590D44 unpack)
for t, n in [(0x400,'SimTimeEvent'),(0x402,'SimLoseFocusEvent'),(0x403,'SimGainFocusEvent'),(0x404,'SimGroupObjectIdEvent'),
             (0x405,'SimObjectTransformEvent'),(0x406,'SimFrameEndNotifyEvent'),(0x40A,'SimTimerEvent'),(0x40B,'SimActionEvent'),
             (0x412,'SimGui::Event'),(0x414,'SimCameraMountEvent'),(0x415,'SimCameraUnmountEvent'),(0x416,'SimInputEvent'),
             (0x418,'Sim3DMouseEvent'),(0x419,'SimEditEvent'),(0x41F,'SimMovementCollisionEvent'),(0x420,'SimTriggerEvent'),
             (0x422,'SimPolledUpdateEvent'),(0x426,'SimCameraRemountEvent'),(0x427,'SimMCINotifyEvent'),(0x428,'SimMIXNotifyEvent'),
             (0x433,'SimDamageEvent'),(0x44B,'VehicleCollisionEvent'),(0x451,'DamageChangedEvent'),(0x452,'TargeteurChangedEvent'),
             (0x455,'LocalNavigationArrivedEvent'),(0x459,'RecordingMarkerEvent'),(0x45D,'GameStatusEvent'),(0x462,'PlayerResumeEvent'),
             (0x464,'IssueOrderEvent'),(0x467,'LocalNavigationTimedOutEvent'),(0x469,'ScanEvent'),(0x46D,'RecordingTimeoutEvent')]:
    EVENTS.setdefault(t, (n, lambda bs, h: dict(to=base_unpack(bs))))

class Unknown(Exception): pass

def read_events(bs, h, out):
    """EventManager::readPacket (0x691C28)."""
    prev = -4 & 0xffffffff
    while bs.flag():
        seq = None
        if bs.flag():
            if bs.flag(): seq = (prev + 1) & 0x7f
            elif bs.flag(): seq = bs.int(7)
            prev = seq if seq is not None else prev
        t = bs.int(7) + 0x400
        if t == 0x421: raise Unknown('Net::RemoteCreateEvent needs class unpack')
        if t not in EVENTS: raise Unknown(f'event 0x{t:x}')
        name, fn = EVENTS[t]
        out.append((name, seq, fn(bs, h)))

def packet_events(data, h):
    """Decode the PacketStream header and the EventManager section (client 0) of one packet.
    Returns (header, events, bitpos_after_events). Clients 1 (PlayerPacketStreamClient) and 2
    (GhostManager) follow and are not decoded yet."""
    bs = Bits(data); hdr = []
    if bs.flag(): hdr.append(('rate', bs.int(10), bs.int(10)))
    if bs.flag(): hdr.append(('rate2', bs.int(10), bs.int(10)))
    out = []
    if bs.flag(): read_events(bs, h, out)
    return hdr, out, bs.pos

if __name__ == '__main__':
    # usage: ssnet.py <Starsiege.exe> <file.rec> : prints the event timeline (frame, event, fields)
    from parse_recording2 import walk
    h = Huff(sys.argv[1]); pk = []
    walk(open(sys.argv[2], 'rb').read(), packets=pk)
    for frame, data in pk:
        try:
            _, evs, _ = packet_events(data, h)
        except (Unknown, EOFError) as e:
            print(frame, 'UNDECODED', e); continue
        for name, seq, fields in evs:
            if name in ('PreLoadEvent',): continue
            print(frame, name, fields)

# ---------------- client 1: PlayerPacketStreamClient (0x41C298) ----------------
def read_flags4(bs, n1, n2):                       # 0x46967C(buf, bs, n1, n2)
    r = [bs.flag(), bs.flag()]
    if n1 and bs.flag(): r.append(('a', bs.flag(), bs.int(n1)))
    if n2 and bs.flag(): r.append(('b', bs.flag(), bs.int(n2)))
    return r

def vehicle_controlled_state(bs, kind='herc'):     # Vehicle slot 74 (0x483B98) + Herc/Tank/Flyer override
    s = {'bits': [bs.flag() for _ in range(13)]}   # 10 status bits, 2 sub-state flags, bit 0x8000
    s['b5'] = bs.flag()
    if bs.flag(): s['pair'] = (bs.int(32), bs.int(32))
    s['weapons'] = (bs.int(12), bs.flag())         # 0x49A908 (weapon array)
    if bs.flag(): s['target'] = bs.int(10) if bs.flag() else 0
    s['a6'] = bs.int(6); s['x16'] = bs.int(16); s['y16'] = bs.int(16); s['b6'] = bs.int(6)
    s['f4'] = read_flags4(bs, 4, 5)
    if kind in ('herc', 'tank'):
        if bs.flag(): s['aim'] = (bs.int(10), bs.int(10))
    else:
        raise Unknown('flyer slot 74 tail not implemented')
    return s

def read_player_client(bs, kind='herc'):
    r = {}
    if bs.flag(): r['vehicle'] = vehicle_controlled_state(bs, kind)
    if bs.flag(): r['camera'] = tuple(bs.sint(16) * 4 for _ in range(3))
    return r

# ---------------- client 2: GhostManager (0x69296C) ----------------
# Net class ids (registration +0x94, the small id Persistent::create() takes when < 0x800),
# recovered from the 1.004 static initialisers. Ghost records carry these as int(10).
NET_CLASS_IDS = {1: 'SimVolume', 2: 'SimTerrain', 3: 'SimPalette', 4: 'SimInterior', 5: 'SimSky',
    6: 'SimLight', 7: 'SimPlanet', 8: 'SimStarField', 10: 'SimExplosionCloud', 11: 'SimFire',
    12: 'SimDebris', 13: 'SimDebrisCloud', 14: 'SimInteriorGrouping', 15: 'SimMovingInterior',
    16: 'SimInteriorShape', 17: 'SimShapeGroupRep', 129: 'SimMarker', 130: 'SimDropPoint',
    131: 'SimSoundSource', 132: 'SimTrigger', 133: 'SimMagnet', 134: 'SimVolumetric',
    256: 'StaticShape', 257: 'Herc', 258: 'Snowfall', 262: 'ESNavMarker', 264: 'ShapeGroupRep',
    265: 'Turret', 267: 'Tank', 269: 'SimCameraPathRep', 270: 'SimCameraPathGroup',
    271: 'SimCameraWaypoint', 272: 'ESPalette', 274: 'Flyer'}

def ghost_header(bs):
    """GhostManager::readPacket prologue: flag ghostAlways, int(3) idSize (index width = idSize + 3).
    Returns (ghostAlways, indexBits). The records that follow need each class's unpackUpdate."""
    g = bs.flag(); return g, bs.int(3) + 3

def packet_sections(data, h):
    """Header, events, then the player-client and ghost sections as far as they can be walked.
    In recordings the player-client section is present (flag 1) but EMPTY: PlayerPacketStreamClient
    reads only when its +0x58 flag is set, which it is not during these sessions. The ghost section
    follows directly. Returns dict(events, player_flag, ghost=(always, indexBits) or None,
    first_ghost=(index, deleted, oNumber, classId) or None)."""
    hdr, evs, pos = packet_events(data, h)
    bs = Bits(data); bs.pos = pos; r = dict(header=hdr, events=evs)
    r['player_flag'] = bs.flag()
    r['ghost'] = r['first_ghost'] = None
    if bs.flag():
        g, n = ghost_header(bs); r['ghost'] = (g, n)
        if bs.flag():
            idx = bs.int(n); dele = bs.flag(); onum = cls = None
            # a new ghost carries [oNumber int(32) if ghostAlways] + class id int(10);
            # whether the index is new depends on earlier packets, so this is only a guess
            r['first_ghost'] = (idx, dele, bs.pos)
    return r
