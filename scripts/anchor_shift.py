"""After a failed relink: list the delinked-chunk anchors (publics anc_<retail address>) that landed elsewhere, first one first.
The first misplaced anchor sits just after the file whose code/data/communals came out the wrong size.
usage: python3 -I scripts/anchor_shift.py [work/retail_relink/x.map]"""
import re, sys
import os
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/')   # per-agent work folder (HARNESS: parallel agents)
RRR = os.environ.get('SS_RELINK', 'work/retail_relink').rstrip('/')   # relink output folder (per agent when SS_WORK is set)
base = {'0001': 0x401000, '0002': 0x6b4000, '0003': 0x71d21c}     # .text, .data, .bss starts in the relink map
seen, bad = set(), []
for l in open(sys.argv[1] if len(sys.argv) > 1 else RRR + '/x.map', errors='replace'):
    m = re.match(r'\s*(000[123]):([0-9A-F]{8})\s+(anc_([0-9a-f]+))\s*$', l)
    if not m or m.group(3) in seen: continue
    seen.add(m.group(3)); off = int(m.group(2), 16)
    a = off if off >= 0x400000 else base[m.group(1)] + off
    if a != int(m.group(4), 16): bad.append((int(m.group(4), 16), a))
bad.sort()
print('%d anchors, %d misplaced' % (len(seen), len(bad)))
for w, a in bad[:10]: print('  %#x -> %#x  (%+d)' % (w, a, a - w))
