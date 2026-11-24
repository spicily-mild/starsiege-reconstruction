#!/usr/bin/env python3
"""Lead's own, independent reader of Dynamix's June 1999 MSVC 5.0 debug build (data/tribes_initial_80988cf), written 2026-11-24 to CHECK
scripts/msvc1999.py (built by an agent) and to look at the evidence first-hand (owner: "look at that msvc thing yourself").
It shares no code with msvc1999.py on purpose: two readers that agree are the gate.

usage (repo root, python3 -I):
  scripts/probes/msvc1999_check.py names ROOT WORD [WORD..]   decorated C++ names of all objects and library members that hold every WORD
  scripts/probes/msvc1999_check.py pdb PDB                    container and type stream summary (streams, version, records by leaf)
  scripts/probes/msvc1999_check.py type PDB CLASS [--methods] class layout from the PDB: size, bases, data members (offset, type, name)
  scripts/probes/msvc1999_check.py classes PDB [WORD]         defined classes/structs/unions/enums (name, size, member count)
  scripts/probes/msvc1999_check.py locals OBJ WORD [PDB]      parameter and local variable names, types and frame offsets of the functions named like WORD
  scripts/probes/msvc1999_check.py sizes ROOT [--csv OUT]     every class of every PDB, in every size it occurs with, against the retail 1.000 RTTI size
Formats, as verified on these files (see the `pdb` output): PDB 2.00 "JG" container (header: page size at 0x2c, root stream size at
0x34, 16-bit page numbers from 0x3c; root: stream count, then size pairs, then page lists); stream 2 = types, version 19961031, a
header that carries its own length; CodeView type records of the generation with 32-BIT type indices and length-byte names (LF_CLASS
0x1004, LF_STRUCTURE 0x1005, LF_FIELDLIST 0x1203, LF_MEMBER 0x1405, LF_ONEMETHOD 0x140b; LF_ENUMERATE stays 0x0403). The objects' own
.debug$T hold only LF_TYPESERVER 0x0016. The older 16-bit leaves are read too (none occur).
Gate of THIS reader: every type stream must parse to its exact byte length with no unknown field-list leaf; `pdb` prints both."""
import os, struct, sys, collections

# ---------------------------------------------------------------- COFF names
def coff_names(b, off=0):
    m, ns, t, symp, nsym, opt, ch = struct.unpack_from('<HHIIIHH', b, off)
    if m != 0x14c or symp == 0: return []
    strtab = off + symp + nsym * 18; out = []; i = 0
    while i < nsym:
        e = b[off + symp + i * 18: off + symp + i * 18 + 18]
        if len(e) < 18: break
        if e[:4] == b'\0\0\0\0':
            o = struct.unpack_from('<I', e, 4)[0]; end = b.index(b'\0', strtab + o); nm = b[strtab + o:end].decode('latin-1')
        else: nm = e[:8].rstrip(b'\0').decode('latin-1')
        val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', e, 8)
        if cls == 2: out.append((nm, sec > 0))
        i += 1 + aux
    return out

def all_names(root):
    res = collections.defaultdict(set)          # name -> set of (file, defined)
    for dp, dn, fn in os.walk(root):
        for f in sorted(fn):
            p = os.path.join(dp, f); e = f.lower().rsplit('.', 1)[-1]
            if e == 'obj':
                for nm, d in coff_names(open(p, 'rb').read()): res[nm].add((os.path.relpath(p, root), d))
            elif e == 'lib':
                b = open(p, 'rb').read(); off = 8
                while off + 60 <= len(b) and b[off + 58:off + 60] == b'`\n':
                    size = int(b[off + 48:off + 58].strip() or b'0'); name = b[off:off + 16].strip()
                    if not name.startswith(b'/'):
                        for nm, d in coff_names(b, off + 60): res[nm].add((os.path.relpath(p, root) + ':' + name.decode('latin-1'), d))
                    elif name not in (b'/', b'//') and size > 20:
                        try:
                            for nm, d in coff_names(b, off + 60): res[nm].add((os.path.relpath(p, root), d))
                        except Exception: pass
                    off += 60 + size + (size & 1)
    return res

# ---------------------------------------------------------------- PDB 2.00 (JG)
def streams(b):
    assert b[0x28:0x2a] == b'JG', 'not a JG container'
    bs, = struct.unpack_from('<I', b, 0x2c)
    free, total = struct.unpack_from('<HH', b, 0x30)
    toc_size, unk = struct.unpack_from('<II', b, 0x34)
    n = (toc_size + bs - 1) // bs
    pages = struct.unpack_from('<%dH' % n, b, 0x3c)
    toc = b''.join(b[p * bs:(p + 1) * bs] for p in pages)[:toc_size]
    ns, res = struct.unpack_from('<HH', toc, 0)
    sizes = [struct.unpack_from('<I', toc, 4 + i * 8)[0] for i in range(ns)]
    off = 4 + ns * 8; out = []
    for sz in sizes:
        if sz in (0xffffffff, 0): out.append(b''); continue
        k = (sz + bs - 1) // bs
        pg = struct.unpack_from('<%dH' % k, toc, off); off += 2 * k
        out.append(b''.join(b[p * bs:(p + 1) * bs] for p in pg)[:sz])
    return dict(page=bs, pages=total, toc=toc_size, sizes=sizes), out

def numeric(d, o):
    v, = struct.unpack_from('<H', d, o)
    if v < 0x8000: return v, o + 2
    fmt = {0x8000: '<b', 0x8001: '<h', 0x8002: '<H', 0x8003: '<i', 0x8004: '<I', 0x8009: '<q', 0x800a: '<Q'}.get(v)
    if not fmt: raise ValueError('numeric leaf %#x' % v)
    return struct.unpack_from(fmt, d, o + 2)[0], o + 2 + struct.calcsize(fmt)

def pname(d, o):
    n = d[o]; return d[o + 1:o + 1 + n].decode('latin-1'), o + 1 + n

class Types:
    def __init__(self, tpi):
        self.ver, = struct.unpack_from('<I', tpi, 0)
        if self.ver < 19960000:      # old header: version, first, last (WORD), size, hash stream
            self.first, self.last, self.size = struct.unpack_from('<HHI', tpi, 4); hdr = 16
        else:                        # header with its own length
            hdr, self.first, self.last, self.size = struct.unpack_from('<IIII', tpi, 4)
        self.rec = {}; o = hdr; ti = self.first; self.leafs = collections.Counter()
        end = hdr + self.size
        while o + 4 <= end:
            ln, leaf = struct.unpack_from('<HH', tpi, o)
            self.rec[ti] = (leaf, tpi[o + 4:o + 2 + ln]); self.leafs[leaf] += 1
            o += 2 + ln; ti += 1
        self.parsed_to = o; self.end = end; self.next = ti; self.unknown_field = collections.Counter()

    PRIM = {0x00: 'notype', 0x03: 'void', 0x10: 'char', 0x11: 'short', 0x12: 'long', 0x13: '__int64', 0x20: 'unsigned char', 0x21: 'unsigned short',
            0x22: 'unsigned long', 0x23: 'unsigned __int64', 0x30: 'bool', 0x40: 'float', 0x41: 'double', 0x68: '__int8', 0x69: 'unsigned __int8',
            0x70: 'char', 0x71: 'wchar_t', 0x72: 'short', 0x73: 'unsigned short', 0x74: 'int', 0x75: 'unsigned int', 0x76: '__int64', 0x77: 'unsigned __int64'}

    def name(self, t, depth=0):
        if t < 0x1000:
            base = self.PRIM.get(t & 0xff, 'prim%#x' % (t & 0xff)); return base + ('*' if t & 0x700 else '')
        if t not in self.rec or depth > 12: return 'T%#x' % t
        leaf, d = self.rec[t]
        if leaf == 0x1001:
            ut, attr = struct.unpack_from('<IH', d, 0); return ('const ' if attr & 1 else '') + ('volatile ' if attr & 2 else '') + self.name(ut, depth + 1)
        if leaf == 0x1002:
            ut, attr = struct.unpack_from('<II', d, 0); mode = (attr >> 5) & 7
            return self.name(ut, depth + 1) + ('&' if mode == 1 else '*' if mode == 0 else '::*')
        if leaf == 0x1003:
            et, it = struct.unpack_from('<II', d, 0); n, o = numeric(d, 8); return '%s[%d bytes]' % (self.name(et, depth + 1), n)
        if leaf in (0x1004, 0x1005):
            n, o = numeric(d, 16); return pname(d, o)[0]
        if leaf == 0x1006:
            n, o = numeric(d, 8); return pname(d, o)[0]
        if leaf == 0x1007: return pname(d, 12)[0]
        if leaf == 0x1008:
            rv, call, res, cnt, arg = struct.unpack_from('<IBBHI', d, 0); return '%s (*)(%s)' % (self.name(rv, depth + 1), self.args(arg, depth))
        if leaf == 0x1009:
            rv, cls, this, call, res, cnt, arg = struct.unpack_from('<IIIBBHI', d, 0); return '%s (%s::)(%s)' % (self.name(rv, depth + 1), self.name(cls, depth + 1), self.args(arg, depth))
        if leaf == 0x1205:
            ut, ln, pos = struct.unpack_from('<IBB', d, 0); return '%s : %d (bit %d)' % (self.name(ut, depth + 1), ln, pos)
        if leaf == 0x0001:
            attr, ut = struct.unpack_from('<HH', d, 0); return ('const ' if attr & 1 else '') + ('volatile ' if attr & 2 else '') + self.name(ut, depth + 1)
        if leaf == 0x0002:
            attr, ut = struct.unpack_from('<HH', d, 0); mode = (attr >> 5) & 7
            return self.name(ut, depth + 1) + ('&' if mode == 1 else '*' if mode == 0 else '::*')
        if leaf == 0x0003:
            et, it = struct.unpack_from('<HH', d, 0); n, o = numeric(d, 4); return '%s[%d bytes]' % (self.name(et, depth + 1), n)
        if leaf in (0x0004, 0x0005):
            n, o = numeric(d, 10); return pname(d, o)[0]
        if leaf == 0x0006:
            n, o = numeric(d, 6); return pname(d, o)[0]
        if leaf == 0x0007: return pname(d, 8)[0]
        if leaf == 0x0008:
            rv, call, res, cnt, arg = struct.unpack_from('<HBBHH', d, 0); return '%s (*)(%s)' % (self.name(rv, depth + 1), self.args(arg, depth))
        if leaf == 0x0009:
            rv, cls, this, call, res, cnt, arg = struct.unpack_from('<HHHBBHH', d, 0); return '%s (%s::)(%s)' % (self.name(rv, depth + 1), self.name(cls, depth + 1), self.args(arg, depth))
        if leaf == 0x0206:
            ln, pos, ut = struct.unpack_from('<BBH', d, 0); return '%s : %d (bit %d)' % (self.name(ut, depth + 1), ln, pos)
        return 'leaf%#06x' % leaf

    def args(self, t, depth=0):
        if t in self.rec and self.rec[t][0] == 0x1201:
            d = self.rec[t][1]; n, = struct.unpack_from('<I', d, 0)
            return ', '.join(self.name(x, depth + 1) for x in struct.unpack_from('<%dI' % n, d, 4))
        if t not in self.rec or self.rec[t][0] != 0x0201: return '?'
        d = self.rec[t][1]; n, = struct.unpack_from('<H', d, 0)
        return ', '.join(self.name(x, depth + 1) for x in struct.unpack_from('<%dH' % n, d, 2))

    def fields(self, t):
        """-> list of (kind, offset_or_value, type string, name, attr)"""
        out = []
        while t in self.rec and self.rec[t][0] in (0x0204, 0x1203):
            d = self.rec[t][1]; o = 0; t = None
            while o + 2 <= len(d):
                if d[o] >= 0xf0: o += d[o] & 0x0f or 1; continue
                leaf, = struct.unpack_from('<H', d, o); o += 2
                if leaf == 0x1400:
                    attr, bt = struct.unpack_from('<HI', d, o); off, o = numeric(d, o + 6); out.append(('base', off, self.name(bt), '', attr))
                elif leaf in (0x1401, 0x1402):
                    attr, bt, vt = struct.unpack_from('<HII', d, o); a2, o = numeric(d, o + 10); c, o = numeric(d, o); out.append(('vbase', a2, self.name(bt), '', attr))
                elif leaf == 0x1403:
                    ft, = struct.unpack_from('<I', d, o + 2); nm, o = pname(d, o + 6); out.append(('friend', 0, self.name(ft), nm, 0))
                elif leaf == 0x1404:
                    t, = struct.unpack_from('<I', d, o + 2); o += 6
                elif leaf == 0x1405:
                    attr, mt = struct.unpack_from('<HI', d, o); off, o = numeric(d, o + 6); nm, o = pname(d, o); out.append(('member', off, self.name(mt), nm, attr))
                elif leaf == 0x1406:
                    attr, mt = struct.unpack_from('<HI', d, o); nm, o = pname(d, o + 6); out.append(('static', 0, self.name(mt), nm, attr))
                elif leaf == 0x1407:
                    cnt, ml = struct.unpack_from('<HI', d, o); nm, o = pname(d, o + 6); out.append(('method', cnt, self.methods(ml), nm, 0))
                elif leaf == 0x1408:
                    nt, = struct.unpack_from('<I', d, o + 2); nm, o = pname(d, o + 6); out.append(('nested', 0, self.name(nt), nm, 0))
                elif leaf == 0x1409:
                    o += 6; out.append(('vfptr', 0, '', '', 0))
                elif leaf == 0x140a:
                    o += 6
                elif leaf == 0x140b:
                    attr, mt = struct.unpack_from('<HI', d, o); o += 6; vo = None
                    if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', d, o); o += 4
                    nm, o = pname(d, o); out.append(('method', 1, self.name(mt) + (' [vtable +%#x]' % vo if vo is not None else ''), nm, attr))
                elif leaf == 0x140c:
                    o += 10
                elif leaf == 0x0400:
                    bt, attr = struct.unpack_from('<HH', d, o); off, o = numeric(d, o + 4); out.append(('base', off, self.name(bt), '', attr))
                elif leaf in (0x0401, 0x0402):
                    bt, vt, attr = struct.unpack_from('<HHH', d, o); a, o = numeric(d, o + 6); c, o = numeric(d, o); out.append(('vbase', a, self.name(bt), '', attr))
                elif leaf == 0x0403:
                    attr, = struct.unpack_from('<H', d, o); v, o = numeric(d, o + 2); nm, o = pname(d, o); out.append(('enumerator', v, '', nm, attr))
                elif leaf == 0x0404:
                    ft, = struct.unpack_from('<H', d, o); nm, o = pname(d, o + 2); out.append(('friend', 0, self.name(ft), nm, 0))
                elif leaf == 0x0405:
                    t, = struct.unpack_from('<H', d, o); o += 2
                elif leaf == 0x0406:
                    mt, attr = struct.unpack_from('<HH', d, o); off, o = numeric(d, o + 4); nm, o = pname(d, o); out.append(('member', off, self.name(mt), nm, attr))
                elif leaf == 0x0407:
                    mt, attr = struct.unpack_from('<HH', d, o); nm, o = pname(d, o + 4); out.append(('static', 0, self.name(mt), nm, attr))
                elif leaf == 0x0408:
                    cnt, ml = struct.unpack_from('<HH', d, o); nm, o = pname(d, o + 4); out.append(('method', cnt, self.methods(ml), nm, 0))
                elif leaf == 0x0409:
                    nt, = struct.unpack_from('<H', d, o); nm, o = pname(d, o + 2); out.append(('nested', 0, self.name(nt), nm, 0))
                elif leaf == 0x040a:
                    o += 2; out.append(('vfptr', 0, '', '', 0))
                elif leaf == 0x040b:
                    o += 2
                elif leaf == 0x040c:
                    attr, mt = struct.unpack_from('<HH', d, o); o += 4; vo = None
                    if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', d, o); o += 4
                    nm, o = pname(d, o); out.append(('method', 1, self.name(mt) + (' [vtable +%#x]' % vo if vo is not None else ''), nm, attr))
                elif leaf == 0x040d:
                    o += 6
                else:
                    self.unknown_field[leaf] += 1; break
        return out

    def methods(self, ml):
        if ml in self.rec and self.rec[ml][0] == 0x1206:
            d = self.rec[ml][1]; o = 0; out = []
            while o + 8 <= len(d):
                attr, pad, mt = struct.unpack_from('<HHI', d, o); o += 8; vo = None
                if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', d, o); o += 4
                out.append(self.name(mt) + (' [vtable +%#x]' % vo if vo is not None else ''))
            return ' | '.join(out)
        if ml not in self.rec or self.rec[ml][0] != 0x0207: return '?'
        d = self.rec[ml][1]; o = 0; out = []
        while o + 4 <= len(d):
            attr, mt = struct.unpack_from('<HH', d, o); o += 4; vo = None
            if (attr >> 2) & 7 in (4, 6): vo, = struct.unpack_from('<I', d, o); o += 4
            out.append(self.name(mt) + (' [vtable +%#x]' % vo if vo is not None else ''))
        return ' | '.join(out)

    def udts(self):
        """-> list of (kind, name, size, fieldlist index, member count) for definitions (no forward references)"""
        out = []
        for t, (leaf, d) in self.rec.items():
            if leaf in (0x1004, 0x1005):
                cnt, prop, fl, dl, vs = struct.unpack_from('<HHIII', d, 0); size, o = numeric(d, 16); nm = pname(d, o)[0]
                if not prop & 0x80: out.append(('class' if leaf == 0x1004 else 'struct', nm, size, fl, cnt))
            elif leaf == 0x1006:
                cnt, prop, fl = struct.unpack_from('<HHI', d, 0); size, o = numeric(d, 8); nm = pname(d, o)[0]
                if not prop & 0x80: out.append(('union', nm, size, fl, cnt))
            elif leaf == 0x1007:
                cnt, prop, ut, fl = struct.unpack_from('<HHII', d, 0); nm = pname(d, 12)[0]
                if not prop & 0x80: out.append(('enum', nm, 0, fl, cnt))
            elif leaf in (0x0004, 0x0005):
                cnt, fl, prop, dl, vs = struct.unpack_from('<HHHHH', d, 0); size, o = numeric(d, 10); nm = pname(d, o)[0]
                if not prop & 0x80: out.append(('class' if leaf == 4 else 'struct', nm, size, fl, cnt))
            elif leaf == 0x0006:
                cnt, fl, prop = struct.unpack_from('<HHH', d, 0); size, o = numeric(d, 6); nm = pname(d, o)[0]
                if not prop & 0x80: out.append(('union', nm, size, fl, cnt))
            elif leaf == 0x0007:
                cnt, ut, fl, prop = struct.unpack_from('<HHHH', d, 0); nm = pname(d, 8)[0]
                if not prop & 0x80: out.append(('enum', nm, 0, fl, cnt))
        return out

def debug_syms(obj_bytes):
    """CodeView symbol records of every .debug$S section of a COFF object (the 1997 form: a 4-byte signature, then records of
    WORD length, WORD kind). -> list of (kind, data) in file order; also the type server's PDB path from .debug$T."""
    b = obj_bytes; m, ns, t, symp, nsym, opt, ch = struct.unpack_from('<HHIIIHH', b, 0); out = []; pdb = None
    for i in range(ns):
        sh = b[20 + opt + i * 40: 20 + opt + i * 40 + 40]; name = sh[:8].rstrip(b'\0'); size, ptr = struct.unpack_from('<II', sh, 16)
        if name == b'.debug$T' and size > 12:
            d = b[ptr:ptr + size]; ln, leaf = struct.unpack_from('<HH', d, 4)
            if leaf == 0x0016: pdb = pname(d, 16)[0]
        if name != b'.debug$S' or size < 8: continue
        d = b[ptr:ptr + size]; o = 4
        while o + 4 <= len(d):
            ln, kind = struct.unpack_from('<HH', d, o)
            if ln < 2: break
            out.append((kind, d[o + 4:o + 2 + ln])); o += 2 + ln
    return out, pdb

def locals_of(obj, word, T):
    """Parameters and locals of the functions whose name holds WORD: (function, [(kind, where, type, name)])."""
    syms, pdb = debug_syms(open(obj, 'rb').read()); res = []; cur = None; kinds = collections.Counter(k for k, _ in syms)
    for kind, d in syms:
        if kind in (0x100a, 0x100b):          # S_LPROC32 / S_GPROC32: parent, end, next, length, dbg start, dbg end, type, offset, segment, flags, name
            ln, ds, de, ti = struct.unpack_from('<IIII', d, 12); nm = pname(d, 35)[0]
            cur = [nm, ln, T.name(ti) if T else '%#x' % ti, []] if word in nm else None
            if cur: res.append(cur)
        elif kind in (0x0204, 0x0205):        # the same with 16-bit type indices
            ln, ds, de = struct.unpack_from('<III', d, 12); nm = pname(d, 33)[0]
            cur = [nm, ln, '', []] if word in nm else None
            if cur: res.append(cur)
        elif cur is not None:
            if kind == 0x1006:
                off, ti = struct.unpack_from('<iI', d, 0); cur[3].append(('param' if off > 0 else 'local', '[ebp%+d]' % off, T.name(ti) if T else '', pname(d, 8)[0]))
            elif kind == 0x1001:
                ti, reg = struct.unpack_from('<IH', d, 0); cur[3].append(('register', 'reg %d' % reg, T.name(ti) if T else '', pname(d, 6)[0]))
            elif kind == 0x1007:
                ti, off, seg = struct.unpack_from('<IIH', d, 0); cur[3].append(('static', '', T.name(ti) if T else '', pname(d, 10)[0]))
    return res, pdb, kinds

ACC = {1: 'private', 2: 'protected', 3: 'public'}

def load(pdb):
    hdr, st = streams(open(pdb, 'rb').read())
    return hdr, st, Types(st[2])

if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) < 2: sys.exit(__doc__)
    if a[0] == 'names':
        res = all_names(a[1]); words = a[2:]; n = 0
        for nm in sorted(res):
            if all(w in nm for w in words):
                n += 1
                if n <= 60:
                    where = sorted({f.split(':')[0] for f, d in res[nm] if d}) or ['(undefined reference)']
                    print('%s   [%s]' % (nm, ', '.join(os.path.basename(w) for w in where)[:60]))
        print('%d names hold %s (of %d distinct external names)' % (n, words, len(res)))
    elif a[0] == 'pdb':
        hdr, st, T = load(a[1])
        print('page size %d, pages %d, root %d B, streams %d: sizes %s' % (hdr['page'], hdr['pages'], hdr['toc'], len(st), hdr['sizes'][:12]))
        print('type stream: version %d, indices %#x..%#x, records %d, parsed to %d of %d bytes%s' % (
            T.ver, T.first, T.last, len(T.rec), T.parsed_to, T.end, '' if T.parsed_to == T.end and T.next == T.last else '   <-- MISMATCH'))
        print('records by leaf: ' + ', '.join('%#06x x%d' % (k, v) for k, v in sorted(T.leafs.items())))
        u = T.udts(); bad = 0; mem = 0
        for kind, nm, size, fl, cnt in u:
            f = T.fields(fl); mem += sum(1 for x in f if x[0] == 'member')
            offs = [x[1] for x in f if x[0] == 'member' and ': ' not in x[2]]
            if kind != 'union' and offs != sorted(offs): bad += 1
        print('definitions: %s; data members %d; classes whose member offsets are not ascending: %d; unknown field leaves: %s' % (
            dict(collections.Counter(k for k, *_ in u)), mem, bad, dict(T.unknown_field) or 'none'))
    elif a[0] == 'classes':
        hdr, st, T = load(a[1]); w = a[2] if len(a) > 2 else ''
        for kind, nm, size, fl, cnt in sorted(T.udts(), key=lambda r: r[1]):
            if w in nm: print('%-6s %6d B %4d fields  %s' % (kind, size, cnt, nm))
    elif a[0] == 'locals' and len(a) >= 3:
        # locals OBJ WORD [PDB]: parameters and local variables of the functions named like WORD, types from the object's type server PDB
        obj = a[1]; _, pdbpath, _k = locals_of(obj, '\0', None); T = None
        cand = a[3] if len(a) > 3 else None
        if not cand and pdbpath:
            base = pdbpath.replace('\\', '/').split('/')[-1].lower(); root = obj
            while root and not os.path.isdir(os.path.join(root, 'darkstar')): root = os.path.dirname(root)
            for dp, dn, fn in os.walk(root or '.'):
                for f in fn:
                    if f.lower() == base and not cand: cand = os.path.join(dp, f)
        if cand: T = load(cand)[2]
        res, pdbpath, kinds = locals_of(obj, a[2], T)
        print('type server %s -> %s; symbol kinds: %s' % (pdbpath, cand, ', '.join('%#06x x%d' % kv for kv in sorted(kinds.items()))))
        for nm, ln, ty, items in res:
            print('%s   code %d B   %s' % (nm, ln, ty))
            for k, where, t2, n2 in items: print('   %-8s %-12s %s  %s' % (k, where, t2, n2))
    elif a[0] == 'sizes':
        # every class/struct of EVERY PDB under ROOT (the exporter's vc50.pdb too), every size it occurs with, against the retail 1.000 RTTI size.
        # The PDBs were compiled against different copies of the headers: one class can occur in several versions, and an older one can be retail's.
        import csv, glob
        rt = {r['name']: int(r['size']) for r in csv.DictReader(open(os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'tables', 'rtti_classes_retail.csv'), newline=''))}
        ver = collections.defaultdict(dict)
        for pdb in sorted(glob.glob(a[1] + '/darkstar/**/*.pdb', recursive=True)):
            try: hdr, st, T = load(pdb)
            except Exception as e:
                print('  not read: %s (no type stream)' % os.path.relpath(pdb, a[1])); continue
            for kind, nm, size, fl, cnt in T.udts():
                if kind in ('class', 'struct') and size and nm in rt: ver[nm].setdefault(size, os.path.relpath(pdb, a[1]))
        hit = [n for n in ver if rt[n] in ver[n]]; multi = [n for n in ver if len(ver[n]) > 1]
        print('classes of the June 1999 PDBs that have retail 1.000 RTTI: %d; some PDB has exactly retail\'s size: %d (%.1f%%); occur in more than one size: %d' % (
            len(ver), len(hit), 100.0 * len(hit) / max(len(ver), 1), len(multi)))
        if '--csv' in a:
            w = csv.writer(open(a[a.index('--csv') + 1], 'w', newline=''), lineterminator='\n'); w.writerow(['class', 'size_retail_1000', 'retail_size_in_pdb', 'all_sizes_seen'])
            for n in sorted(ver): w.writerow([n, rt[n], ver[n].get(rt[n], ''), '; '.join('%d %s' % (sz, pp) for sz, pp in sorted(ver[n].items()))])
        for n in sorted(ver):
            if len(ver[n]) > 1 or rt[n] not in ver[n]:
                print('  %-34s retail %5d | %s' % (n[:34], rt[n], '; '.join('%d in %s%s' % (sz, os.path.basename(os.path.dirname(pp)) + '/' + os.path.basename(pp), ' = RETAIL' if sz == rt[n] else '') for sz, pp in sorted(ver[n].items()))))
    elif a[0] == 'type' and len(a) >= 3:
        hdr, st, T = load(a[1]); want = a[2]; hit = 0
        for kind, nm, size, fl, cnt in T.udts():
            if nm != want and not nm.endswith('::' + want): continue
            hit += 1; f = T.fields(fl)
            print('%s %s   size %d (%#x), %d field records' % (kind, nm, size, size, cnt))
            for k, off, ty, n2, attr in f:
                if k == 'base': print('   base   +%#06x  %s' % (off, ty))
                elif k == 'vfptr': print('   vfptr')
                elif k == 'member': print('   +%#06x  %-9s %s  %s' % (off, ACC.get(attr & 3, ''), ty, n2))
                elif k == 'static': print('   static   %-9s %s  %s' % (ACC.get(attr & 3, ''), ty, n2))
                elif k == 'enumerator': print('   %s = %d' % (n2, off))
                elif k == 'nested': print('   nested type %s' % n2)
                elif k == 'method' and '--methods' in a: print('   method %s : %s' % (n2, ty[:150]))
        if not hit: print('no definition named %s' % want)
    else: sys.exit(__doc__)
