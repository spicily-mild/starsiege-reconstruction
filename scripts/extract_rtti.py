#!/usr/bin/env python3
"""Extract Borland C++ RTTI (tpid records) and vtables from a Win32 PE.

usage: python3 -I extract_rtti.py <exe> <outdir>

Observed layout in Starsiege_1004.exe (Borland C++ 5.x):
  tpid+0  u32 tpSize        (sizeof the type)
  tpid+4  u16 tpMask        (flags; class types have bit 0/1 set)
  tpid+6  u16 tpName        (offset from tpid to NUL-terminated name)
  tpid+16 u16 tpcBaseList   (offset from tpid to list of {tpid*, offset, flags}, 0-terminated)
  tpid+18 u16 tpcVbaseList
  vtable layout in .data:  [tpid*][0][0][vfunc0][vfunc1]...   (vptr = &vfunc0)
Writes classes.csv (tpid,name,size,mask,bases) and class_vtables.csv
(class,vtable,slot,func,inherited_from) where inherited_from names the first
base class whose vtable has the same function in the same slot.
"""
import sys, struct, csv, os, re, collections
exe, od = sys.argv[1], sys.argv[2]
d = open(exe, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]
nsec = struct.unpack_from('<H', d, pe + 6)[0]; optsz = struct.unpack_from('<H', d, pe + 20)[0]
opt = pe + 24; base = struct.unpack_from('<I', d, opt + 28)[0]
rr, rs = struct.unpack_from('<II', d, opt + 96 + 40)
secs = []
for i in range(nsec):
    o = opt + optsz + i * 40
    vsz, va, rsz, roff = struct.unpack_from('<IIII', d, o + 8)
    secs.append((d[o:o + 8].rstrip(b'\0').decode(), base + va, rsz, roff))
def off(v):
    for n, va, sz, ro in secs:
        if va <= v < va + sz: return ro + v - va
    return None
def u32(v):
    o = off(v); return struct.unpack_from('<I', d, o)[0] if o is not None else None
def u16(v):
    o = off(v); return struct.unpack_from('<H', d, o)[0] if o is not None else None
text = secs[0]; in_text = lambda v: text[1] <= v < text[1] + text[2]
relocs = []
p = off(base + rr); e = p + rs
while p < e:
    pg, sz = struct.unpack_from('<II', d, p)
    if not sz: break
    for k in range((sz - 8) // 2):
        x = struct.unpack_from('<H', d, p + 8 + 2 * k)[0]
        if x >> 12 == 3: relocs.append(base + pg + (x & 0xfff))
    p += sz
relset = set(relocs)
name_ok = re.compile(rb'^[A-Za-z_][\w:<>,\s\*&~\(\)\[\]\-]*$')
def tpid_name(t):
    if t is None or not in_text(t): return None
    n = u16(t + 6)
    if n is None or not (8 <= n <= 0x200): return None
    o = off(t + n)
    if o is None: return None
    z = d.find(b'\0', o, o + 300)
    if z <= o: return None
    s = d[o:z]
    return s.decode() if name_ok.match(s) else None

tpids = {}
for r in relocs:
    v = u32(r)
    if v not in tpids:
        nm = tpid_name(v)
        if nm: tpids[v] = nm
# class records and bases
classes = {}
for t, nm in tpids.items():
    size, mask, _ = struct.unpack_from('<IHH', d, off(t))
    bases = []
    bl = u16(t + 16)
    if bl and 16 < bl < 0x200 and (mask & 3):
        x = t + bl
        for _ in range(16):
            bt = u32(x)
            if not bt or bt not in tpids: break
            bases.append((bt, u32(x + 4))); x += 12
    classes[t] = (nm, size, mask, bases)
# vtables: reloc'd .data slot holding tpid, followed by two zero dwords, then text ptrs
vts = collections.defaultdict(list)
for r in relocs:
    if in_text(r): continue
    v = u32(r)
    if v in classes and u32(r + 4) == 0 and u32(r + 8) == 0 and (r + 12) in relset and in_text(u32(r + 12) or 0):
        slots = []; x = r + 12
        while x in relset and in_text(u32(x)) and (x == r + 12 or u32(x) not in classes):
            slots.append(u32(x)); x += 4
        vts[v].append((r + 12, slots))
# primary vtable for inheritance comparison = the first (lowest address) vtable
prim = {t: min(v)[1] for t, v in vts.items()}
def inherited(t, i, f, seen=0):
    for bt, _ in classes[t][3]:
        bv = prim.get(bt)
        if bv and i < len(bv) and bv[i] == f:
            return inherited(bt, i, f, seen + 1) or classes[bt][0]
    return None
os.makedirs(od, exist_ok=True)
with open(os.path.join(od, 'classes.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['tpid', 'name', 'size', 'mask', 'bases', 'vtables'])
    for t in sorted(classes):
        nm, sz, mk, bs = classes[t]
        w.writerow([f'{t:#x}', nm, sz, mk, ';'.join(f'{classes[b][0]}@{o}' for b, o in bs),
                    ';'.join(f'{v:#x}({len(s)})' for v, s in sorted(vts.get(t, [])))])
n = 0
with open(os.path.join(od, 'class_vtables.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['class', 'vtable', 'slot', 'func', 'inherited_from'])
    for t in sorted(vts):
        for v, slots in sorted(vts[t]):
            for i, f in enumerate(slots):
                w.writerow([classes[t][0], f'{v:#x}', i, f'{f:#x}', inherited(t, i, f) or '' if v == min(vts[t])[0] else '']); n += 1
print('tpids', len(tpids), 'class-like', sum(1 for c in classes.values() if c[2] & 3),
      'with vtables', len(vts), 'vtable slots', n)
