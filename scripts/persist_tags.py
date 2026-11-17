#!/usr/bin/env python3
"""Recover Persistent class registrations (class -> tag/id) from static initialisers,
then count which tags occur in the game's saved-object files.

usage: python3 -I persist_tags.py <outdir> <listing.asm> <data_dir> [<data_dir> ...]
Pattern (Borland static init, checked at 0x4079f8):
    mov DWORD PTR ds:OBJ, <vtable of Persistent::TaggedClass<X>>
    ...                                   (within a few instructions)
    mov DWORD PTR ds:OBJ+0x90, <id>
The id is a FOURCC for tagged classes (e.g. 'SGct' = SimGui::Control) or a small number.
writes outdir/persist_classes.csv: class, reg_obj, id, id_hex, fourcc, files_using, example_files, read_func, identified_by
'PERS' marks classes identified by name in files (PERS, u32 size, u16 len, name).
Tag occurrences in files are counted by scanning for the 4 bytes followed by a plausible
u32 chunk size; this is a heuristic count, not a full parse of the object stream.
"""
import sys, os, re, csv, struct, collections, glob
od, asm, dirs = sys.argv[1], sys.argv[2], sys.argv[3:]
tc = {}
for r in csv.DictReader(open(os.path.join(od, 'classes.csv'))):
    m = re.match(r'Persistent::TaggedClass<(.+)>$', r['name'])
    if m and r['vtables']:
        for v in r['vtables'].split(';'):
            tc[int(v.split('(')[0], 16)] = m.group(1)
lines = [l for l in open(asm) if re.match(r'^\s*[0-9a-f]+:', l)]
regs = {}
st = re.compile(r'mov\s+DWORD PTR ds:0x([0-9a-f]+),0x([0-9a-f]+)$')
for i, l in enumerate(lines):
    m = st.search(l)
    if not m: continue
    obj, vt = int(m.group(1), 16), int(m.group(2), 16)
    if vt not in tc: continue
    for l2 in lines[i + 1:i + 8]:
        m2 = st.search(l2)
        if m2 and int(m2.group(1), 16) == obj + 0x90:
            regs[obj] = (tc[vt], int(m2.group(2), 16)); break
read_fn = {}
for r in csv.DictReader(open(os.path.join(od, 'vtable_slot_names.csv'))):
    if r['slot'] == '0': read_fn.setdefault(r['class'], r['func'])
def fourcc(v):
    b = struct.pack('<I', v)
    return b.decode() if all(32 < c < 127 for c in b) else ''
use = collections.defaultdict(set)
tags = {fourcc(v): v for _, v in regs.values() if fourcc(v) and fourcc(v) != 'PERS'}
named = collections.defaultdict(set)   # 'PERS' = class identified by name in the file
pat = re.compile(b'|'.join(re.escape(t.encode()) for t in tags)) if tags else None
for dd in dirs:
    for p in glob.glob(os.path.join(dd, '*')):
        if not os.path.isfile(p) or p.endswith('.csv'): continue
        d = open(p, 'rb').read()
        for m in re.finditer(rb'PERS(.{4})(..)', d, re.S):
            n = struct.unpack('<H', m.group(2))[0]
            nm = d[m.end():m.end() + n].rstrip(b'\0')
            if 0 < n < 80 and nm.replace(b':', b'').replace(b'_', b'').isalnum():
                named[nm.decode()].add(os.path.relpath(p, os.path.dirname(dd)))
        for m in pat.finditer(d):
            if m.start() + 8 <= len(d):
                sz = struct.unpack_from('<I', d, m.start() + 4)[0]
                if 0 < sz <= len(d) - m.start():
                    use[m.group().decode()].add(os.path.relpath(p, os.path.dirname(dd)))
with open(os.path.join(od, 'persist_classes.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['class', 'reg_obj', 'id', 'id_hex', 'fourcc', 'files_using', 'example_files', 'read_func', 'identified_by'])
    for obj, (c, v) in sorted(regs.items(), key=lambda x: x[1][0]):
        f = fourcc(v)
        u = named.get(c, set()) if f == 'PERS' else use.get(f, set())
        w.writerow([c, f'{obj:#x}', v, f'{v:#x}', f, len(u), ';'.join(sorted(u)[:4]),
                    read_fn.get(c, ''), 'name' if f == 'PERS' else ('tag' if f else 'numeric id')])
print('registrations', len(regs), 'with fourcc', sum(1 for _, v in regs.values() if fourcc(v)),
      'tags seen in files', sum(1 for t in tags if use.get(t)), 'named classes seen', sum(1 for c, _ in regs.values() if named.get(c)))
