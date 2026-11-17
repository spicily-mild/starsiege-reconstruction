#!/usr/bin/env python3
"""Split a Starsiege recording (.rec) into records. PARTIAL: see notes.

usage: python3 -I parse_recording.py <file.rec> [...]
Established from the code:
  * Record writer, PacketStream::handlePacket (0x690640), record mode ([+0x9E8]==2):
      [u32 time delta, only if the byte at 0x73C8D8 is 0] 0xFF u16 len data[len]
  * Playback, PacketStream::processRecorder (0x690DB8), mode 3: reads a type byte;
      0xFF -> u16 len, data, handlePacket; any other value t -> recorder client t from the
      table at [+0x58], whose virtual +0x6C reads its own payload (variable length).
      After each record it reads a u32 next-time value into [+0x9B0].
Observed in 4 sample files (heuristic walker below):
  * a short header (25-247 bytes, includes 'V 000.305', the game version string);
  * long runs of 0xFF packet blocks, interleaved with single 0xFE bytes;
  * '0x01' client records (01 03 04 00 00 00 00, 01 04 ..), of varying length.
Open: how the per-record u32 time read by playback appears in the file (it is not
present between back-to-back packets in the samples), what 0xFE is, and the 0x01 client's
payload format. The walker stops at the first byte it cannot classify.
"""
import sys, struct, os, collections

def run(d, o, limit=None, stats=None):
    n = ticks = 0
    while o < len(d):
        b = d[o]
        if b == 0xfe:
            ticks += 1; o += 1; continue
        if b == 0xff and o + 3 <= len(d):
            ln = struct.unpack_from('<H', d, o + 1)[0]
            if ln == 0xffff: return n, ticks, o + 3, 'footer'
            if o + 3 + ln > len(d): return n, ticks, o, 'truncated'
            o += 3 + ln; n += 1
            if limit and n >= limit: return n, ticks, o, 'limit'
            continue
        if b == 0x01 and o + 7 <= len(d) and d[o + 1] == 0x03:   # only the fixed-size form is known
            if stats is not None: stats[d[o:o + 7].hex()] += 1
            o += 7; continue
        return n, ticks, o, f'unclassified byte {b:02x}'
    return n, ticks, o, 'eof'

for f in sys.argv[1:]:
    d = open(f, 'rb').read()
    start = next((o for o in range(4096) if d[o] == 0xff and run(d, o, 5)[0] >= 5), None)
    if start is None:
        print(os.path.basename(f), 'no packet run found'); continue
    st = collections.Counter()
    n, t, end, why = run(d, start, None, st)
    print(f'{os.path.basename(f)}: header {start} B, packets {n}, FE bytes {t}, 01-records {sum(st.values())}, '
          f'parsed {end}/{len(d)} ({100 * end // len(d)}%), stop: {why}')
