#!/usr/bin/env python3
"""People and words in Starsiege recordings (.rec): player handles and squad fields, chat lines, game info text, for the archive's
register (request A-005, 2026-11-22).

usage (repo root): python3 -I scripts/rec_people.py EXE OUT.csv FILE.rec [...]
  EXE   a 1.004 exe (the Huffman tables ssnet.py reads are at 1.004 addresses), e.g. data/archive/Starsiege_1004.exe
One row per event that carries a name or a text: file, sha256, frame, offset (of the packet in the file), event (PlayerAddEvent,
PlayerInfoEvent, ChatEvent, GameInfoEvent, ServerPriorityMessageEvent, SimCameraOrbitKilledByEvent), player (id), name, squad
(the second string of the player events: a squad tag, often a URL), team, text, readable (n: a control character other than a line end or a final NUL;
handles use Windows-1252 decoration such as 0x95, i.e. the event did not decode right: the ATR2 recordings,
protocol 0.305, give such chat texts, bit-shifted). Prints per file: packets, undecoded packets, rows.
Decoding is scripts/ssnet.py (events) over scripts/parse_recording2.py (container); a packet whose event section does not decode is
counted, not guessed. GATE (2026-11-22): the four Dynamix recordings decode with 0 undecoded packets (RECORDING_FORMAT.md: 9,858
packets); a Tribes recording is another format and must be reported as not decoded, not read as rows (checked on trorbs files).
Future uses: every new .rec the archive or the lab sends; the joins give each session's roster in join order."""
import csv, hashlib, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ssnet import Huff, packet_events, Unknown
from parse_recording2 import walk

KEEP = ('PlayerAddEvent', 'PlayerInfoEvent', 'ChatEvent', 'GameInfoEvent', 'ServerPriorityMessageEvent', 'SimCameraOrbitKilledByEvent')

def main():
    if len(sys.argv) < 4 or sys.argv[1].startswith('-'):
        print(__doc__); return
    h = Huff(sys.argv[1]); rows = []
    for fn in sys.argv[3:]:
        d = open(fn, 'rb').read(); sha = hashlib.sha256(d).hexdigest(); pk = []
        try:
            walk(d, packets=pk)
        except Exception as e:
            print('%-40s NOT DECODED (container: %s)' % (os.path.basename(fn)[:40], str(e)[:60])); continue
        if not pk:
            print('%-40s NOT DECODED (no packets: another format, e.g. Tribes)' % os.path.basename(fn)[:40]); continue
        bad = n = 0; pos = 0
        for frame, data in pk:
            off = d.find(data, pos); pos = off + 1 if off >= 0 else pos
            try:
                _, evs, _ = packet_events(data, h)
            except (Unknown, EOFError, Exception):
                bad += 1; continue
            for name, seq, f in evs:
                if name not in KEEP: continue
                rows.append(dict(file=os.path.basename(fn), sha256=sha, frame=frame, offset=off, event=name, player=f.get('player', f.get('sender', '')),
                                 name=f.get('name', ''), squad=f.get('s2', ''), team=f.get('team', f.get('t', '')), text=f.get('text', '')))
                rows[-1]['readable'] = 'y' if all(32 <= ord(c) < 127 or 128 <= ord(c) < 256 or c in '\n\r\t' for c in (rows[-1]['name'] + rows[-1]['squad'] + rows[-1]['text']).rstrip('\0')) else 'n'
                n += 1
        print('%-40s packets %6d  undecoded %5d  rows %4d' % (os.path.basename(fn)[:40], len(pk), bad, n))
    with open(sys.argv[2], 'w', newline='') as fh:
        w = csv.DictWriter(fh, ['file', 'sha256', 'frame', 'offset', 'event', 'player', 'name', 'squad', 'team', 'text', 'readable'], lineterminator='\n')
        w.writeheader(); w.writerows(rows)
    print('%d rows -> %s' % (len(rows), sys.argv[2]))

if __name__ == '__main__':
    main()
