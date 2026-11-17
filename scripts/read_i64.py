#!/usr/bin/env python3
"""Minimal reader for IDA 7+ .i64 databases (no IDA needed), stdlib only.

usage: python3 -I read_i64.py <db.i64> <outdir>
Extracts the ID0 B-tree ("B-tree v2") and decodes the netnode records we need:
  names.csv     ea, name                      (tag 'N' on the ea's netnode)
  comments.csv  ea, kind(regular|repeatable), text   (tag 'S' index 0 / 1)
  tagstats.txt  counts of netnode tags seen on addresses in the image
Key layout (64-bit db): b'.' + ea(8 bytes big-endian) + tag(1 byte) [+ index(8 bytes BE)].
Leaf keys are prefix-compressed (each entry stores how many bytes it shares with the
previous key). Format notes come from public reverse-engineering of the IDB format;
anything not decoded here is left alone.
"""
import sys, os, struct, zlib, csv, collections
db, od = sys.argv[1], sys.argv[2]
os.makedirs(od, exist_ok=True)
d = open(db, 'rb').read()
assert d[:4] == b'IDA2', 'not an IDA2 database'
id0_off = struct.unpack_from('<Q', d, 6)[0]
comp = d[id0_off]; ln = struct.unpack_from('<Q', d, id0_off + 1)[0]
id0 = d[id0_off + 9:id0_off + 9 + ln]
if comp == 2: id0 = zlib.decompress(id0)
_, PS, root, nrec, npages = struct.unpack_from('<IHIII', id0, 0)
assert id0[19:28] == b'B-tree v2'

def page(n): return id0[n * PS:(n + 1) * PS]
def rec(p, ofs):
    kl = struct.unpack_from('<H', p, ofs)[0]; k = p[ofs + 2:ofs + 2 + kl]
    vl = struct.unpack_from('<H', p, ofs + 2 + kl)[0]; v = p[ofs + 4 + kl:ofs + 4 + kl + vl]
    return k, v

def walk(n):
    """in-order traversal yielding (key, value)"""
    p = page(n); pp, cnt = struct.unpack_from('<IH', p, 0)
    if pp == 0:  # leaf
        prev = b''
        for i in range(cnt):
            indent, _, ofs = struct.unpack_from('<HHH', p, 6 + 6 * i)
            k, v = rec(p, ofs); k = prev[:indent] + k; prev = k
            yield k, v
    else:
        yield from walk(pp)
        for i in range(cnt):
            child, ofs = struct.unpack_from('<IH', p, 6 + 6 * i)
            yield rec(p, ofs)
            yield from walk(child)

names, comments = [], []
tags = collections.Counter(); n = 0
LO, HI = 0x400000, 0x900000
for k, v in walk(root):
    n += 1
    if len(k) >= 10 and k[0:1] == b'.':
        ea = int.from_bytes(k[1:9], 'big'); tag = chr(k[9])
        if LO <= ea < HI:
            tags[tag] += 1
            if tag == 'N' and len(k) == 10:
                names.append((ea, v.rstrip(b'\0').decode('latin-1')))
            elif tag == 'S' and len(k) == 18:
                idx = int.from_bytes(k[10:18], 'big')
                if idx in (0, 1):
                    comments.append((ea, 'regular' if idx == 0 else 'repeatable', v.rstrip(b'\0').decode('latin-1')))
with open(os.path.join(od, 'names.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['ea', 'name']); w.writerows((f'{a:#x}', s) for a, s in sorted(names))
with open(os.path.join(od, 'comments.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['ea', 'kind', 'text']); w.writerows((f'{a:#x}', k, t) for a, k, t in sorted(comments))
with open(os.path.join(od, 'tagstats.txt'), 'w') as fh:
    fh.write(f'records walked {n} (header says {nrec})\n')
    for t, c in tags.most_common(): fh.write(f'{t!r} {c}\n')
print(open(os.path.join(od, 'tagstats.txt')).read()); print('names', len(names), 'comments', len(comments))
