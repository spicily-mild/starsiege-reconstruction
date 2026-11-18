"""Print the _DATA of Borland OMF objects and which _DATA offsets their code (and communals) reference.

usage (repo root): .venv/bin/python -I scripts/obj_data.py OBJ... [--literal-only]
  One line per object: _DATA length, the offsets referenced from outside _DATA, the first bytes.
  --literal-only: only objects whose whole _DATA is unreferenced (nothing outside _DATA points into it), the O3 case
  (BORLAND_QUIRKS.md): retail has no _DATA at all for most such files (2026-11-18, eighth session)."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf, obj_externs as oe

def segment_bytes(obj, want='_DATA'):
    """-> (declared length, bytes) of the named non-communal segment of an OMF object."""
    d = open(obj, 'rb').read(); lnames = ['']; segs = ['']; lens = {}; buf = bytearray()
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += oe._names(b)
        elif t in (0x98, 0x99):
            ln = struct.unpack_from('<H' if t == 0x98 else '<I', b, 1)[0]; k = 1 + (2 if t == 0x98 else 4)
            ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni]); lens[lnames[ni]] = ln
        elif t in (0xA0, 0xA1):
            si, k = oe._idx(b, 0)
            if si < 0x4000 and segs[si] == want:
                off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; body = b[k + (4 if t == 0xA1 else 2):]
                if len(buf) < off + len(body): buf.extend(b'\0' * (off + len(body) - len(buf)))
                buf[off:off + len(body)] = body
    return lens.get(want, 0), bytes(buf)

def main(argv):
    only = '--literal-only' in argv; objs = [a for a in argv if not a.startswith('--')]
    if not objs: print(__doc__); return 2
    for o in objs:
        L, b = segment_bytes(o)
        refs = sorted({f[5] for f in oe.fixups(o) if f[3] == 'seg' and f[4] == '_DATA' and f[0] != '_DATA'})
        if only and (not L or refs): continue
        print(f'{os.path.basename(o):28} _DATA {L:5}  refs {refs[:10]}{" ..." if len(refs) > 10 else ""}  {b[:48]!r}')
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
