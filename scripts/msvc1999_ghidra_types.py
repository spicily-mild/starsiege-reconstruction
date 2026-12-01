#!/usr/bin/env python3
"""msvc1999_ghidra_types.py - the June 1999 MSVC debug build's class layouts as Ghidra data types (STATUS 1a multiplier, 2026-11-30).

usage (repo root):  python3 -I scripts/msvc1999_ghidra_types.py [--out ghidra/msvc1999_types.tsv]
then:               tools/ghidra_typed            (copy project ghidra/proj_retail_typed: create the types, type `this`, export C)

What it emits: for every class of tables/msvc1999_class_sizes.csv whose retail 1.000 RTTI size occurs in a June 1999 PDB, THAT
version (the PDB named in column retail_size_in_pdb, the definition with exactly retail's size) as a Ghidra structure with the PDB's
member offsets. Types such a class holds BY VALUE (bases, embedded structs/unions, enums) come along from the same PDB as "helper"
types: their size is pinned by the slot they fill in a class whose total size equals retail's. Pointers point to an emitted type or
are void*. Bit fields become their container member (names joined with '|'). Nothing that is unknown is guessed: gaps stay undefined.
Read with scripts/probes/msvc1999_check.py's Types (the lead's own PDB reader; its gate: every type stream parses to its exact length).

MSVC vs Borland layout checks (a class is SKIPPED, with the reason in the output's S lines, when):
  - it has a virtual base (MSVC vbptr layout differs from Borland's),
  - MSVC put the vfptr at 0 in front of a non-polymorphic base at 0 (Borland may order these differently),
  - an empty base or empty member (MSVC size 1) overlaps the next member (Borland's empty-base rule may differ),
  - a by-value type it needs is an RTTI class whose PDB size is not retail's (then that slot is left undefined, the class stays).
Output format (TSV, read by scripts/SSApplyTypes.java):  T kind name size role pdb | M offset name spec [bitinfo] | E name value |
  F addr class (functions named Class::method, `this` gets Class*) | S name reason.
  spec: c1 (char) i1 u1 i2 u2 i4 u4 i8 u8 f4 f8 b1 wc v | p:SPEC | a:COUNT:SPEC | s:NAME | x:NBYTES

Gate (2026-11-30, scripts/msvc1999_types_gate.py; details docs/HARNESS.md "msvc1999 types in Ghidra"): 238 types (205 RTTI classes,
33 helpers), 1,054 members placed, 0 failed, 0 sizes changed in Ghidra; `this` typed on 1,249 of 1,315 (66 not function starts).
(a) recon/include classes reached from swapped files: 25: 10 agree (144 members), 7 bases only,
6 not compilable alone, 1 real disagreement (TS::ShapeInstance 0x9c-0x9f: retail's extra byte, recorded in recon) and 1 tool artifact
(a reference member); unchanged Tribes headers: 113 classes, 77 agree (395 members), 0 disagree.
(b) typed-`this` functions: raw `+ 0x..)` offsets 5,496 -> 1,801, member accesses 1 -> 7,395 (881 of 1,247 gained
names). (c) 5 of 5 hand spot checks read right.
"""
import csv, os, re, struct, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'scripts', 'probes'))
import msvc1999_check as M

PDBROOT = os.path.join(ROOT, 'data', 'tribes_initial_80988cf')
PRIM = {0x00: None, 0x03: ('v', 0), 0x10: ('i1', 1), 0x11: ('i2', 2), 0x12: ('i4', 4), 0x13: ('i8', 8), 0x20: ('u1', 1), 0x21: ('u2', 2),
        0x22: ('u4', 4), 0x23: ('u8', 8), 0x30: ('b1', 1), 0x40: ('f4', 4), 0x41: ('f8', 8), 0x68: ('i1', 1), 0x69: ('u1', 1),
        0x70: ('c1', 1), 0x71: ('wc', 2), 0x72: ('i2', 2), 0x73: ('u2', 2), 0x74: ('i4', 4), 0x75: ('u4', 4), 0x76: ('i8', 8), 0x77: ('u8', 8)}


class RawTypes(M.Types):
    """Types whose top-level name() gives the type index ('#0x1234'), so fields() keeps it."""
    raw = False
    def name(self, t, depth=0):
        if self.raw and depth == 0: return '#%x' % t
        return M.Types.name(self, t, depth)
    def methods(self, ml):
        r = M.Types.methods(self, ml)
        if ml in self.rec and self.rec[ml][0] == 0x1206:
            d = self.rec[ml][1]; o = 0
            while o + 8 <= len(d):
                attr, = struct.unpack_from('<H', d, o); o += 8
                if (attr >> 2) & 7 in (4, 6): o += 4
                if (attr >> 2) & 7 == 2: r += ' STATIC'
        return r


class Emitter:
    def __init__(self, rtti):
        self.rtti = rtti                      # name -> retail size
        self.types = collections.OrderedDict()  # name -> (kind, size, role, pdb, members|enumerators)
        self.skipped = {}
        self.pdbs = {}
        self.static_of = {}

    def load(self, pdb):
        if pdb not in self.pdbs:
            hdr, st, T = M.load(os.path.join(PDBROOT, pdb))
            T.__class__ = RawTypes
            defs = collections.defaultdict(list)
            for t, (leaf, d) in T.rec.items():
                if leaf in (0x1004, 0x1005, 0x1006, 0x1007):
                    if leaf == 0x1007:
                        cnt, prop, ut, fl = struct.unpack_from('<HHII', d, 0); nm = M.pname(d, 12)[0]; size = 4
                    elif leaf == 0x1006:
                        cnt, prop, fl = struct.unpack_from('<HHI', d, 0); size, o = M.numeric(d, 8); nm = M.pname(d, o)[0]
                    else:
                        cnt, prop, fl, dl, vs = struct.unpack_from('<HHIII', d, 0); size, o = M.numeric(d, 16); nm = M.pname(d, o)[0]
                    if not prop & 0x80: defs[nm].append((t, leaf, size, fl))
            self.pdbs[pdb] = (T, defs)
        return self.pdbs[pdb]

    def fields(self, T, fl):
        T.raw = True
        try: return T.fields(fl)
        finally: T.raw = False

    def statics(self, T, fl):
        """names of the class's static member functions (CodeView mprop 2): they get no `this`."""
        out = set()
        for k, v, ts, n, a in self.fields(T, fl):
            if k == 'method' and (('STATIC' in ts) if v != 1 else ((a >> 2) & 7 == 2)): out.add(n)
        return out

    def has_vfptr(self, T, fl):
        return any(k == 'vfptr' for k, *_ in self.fields(T, fl))

    # ---- type index -> (spec, size)
    def spec(self, T, defs, pdb, t, need):
        if t < 0x1000:
            mode = (t >> 8) & 7; p = PRIM.get(t & 0xff)
            if mode: return ('p:' + (p[0] if p else 'v'), 4)
            if not p: return ('x:4', 4)
            return p
        leaf, d = T.rec.get(t, (None, b''))
        if leaf == 0x1001: return self.spec(T, defs, pdb, struct.unpack_from('<I', d, 0)[0], need)
        if leaf == 0x1002:
            ut, attr = struct.unpack_from('<II', d, 0); mode = (attr >> 5) & 7; sz = (attr >> 13) & 0x3f or 4
            if mode in (0, 1):
                tgt, _ = self.target(T, defs, pdb, ut)
                return ('p:' + tgt, 4)
            return ('x:%d' % sz, sz)
        if leaf == 0x1003:
            et, it = struct.unpack_from('<II', d, 0); n, o = M.numeric(d, 8)
            es, esz = self.spec(T, defs, pdb, et, need)
            if esz and n % esz == 0 and n: return ('a:%d:%s' % (n // esz, es), n)
            return ('x:%d' % n, n)
        if leaf in (0x1004, 0x1005, 0x1006, 0x1007):
            nm = self.udt_name(leaf, d); sz = self.by_value(T, defs, pdb, nm, need)
            if sz is None:
                # unknown (no definition / refused): leave undefined bytes of the declared size
                size = self.decl_size(leaf, d); return ('x:%d' % size, size)
            return ('s:' + nm, sz)
        if leaf == 0x1205:
            ut, ln, pos = struct.unpack_from('<IBB', d, 0); s, sz = self.spec(T, defs, pdb, ut, need); return (s, sz, ln, pos)
        return ('x:4', 4)

    def udt_name(self, leaf, d):
        if leaf == 0x1007: return M.pname(d, 12)[0]
        if leaf == 0x1006: return M.pname(d, M.numeric(d, 8)[1])[0]
        return M.pname(d, M.numeric(d, 16)[1])[0]

    def decl_size(self, leaf, d):
        if leaf == 0x1007: return 4
        if leaf == 0x1006: return M.numeric(d, 8)[0]
        return M.numeric(d, 16)[0]

    def target(self, T, defs, pdb, ut):
        """pointer target: an emitted (or emittable without new risk) type, else void."""
        while ut >= 0x1000 and T.rec.get(ut, (0,))[0] == 0x1001: ut = struct.unpack_from('<I', T.rec[ut][1], 0)[0]
        if ut < 0x1000:
            p = PRIM.get(ut & 0xff); mode = (ut >> 8) & 7
            return (('p:' if mode else '') + (p[0] if p else 'v'), 4)
        leaf, d = T.rec.get(ut, (None, b''))
        if leaf in (0x1004, 0x1005, 0x1006):
            nm = self.udt_name(leaf, d)
            if nm in self.types or nm in self.want: return ('s:' + nm, 0)
        if leaf == 0x1002:
            return ('p:v', 4)
        return ('v', 0)

    def by_value(self, T, defs, pdb, nm, need):
        if nm in self.types: return self.types[nm][1]
        if nm in self.skipped: return None
        cand = defs.get(nm, [])
        if nm in self.rtti:
            cand = [c for c in cand if c[2] == self.rtti[nm]]
            if not cand: return None        # an RTTI class held by value in a size that is not retail's: slot stays undefined
        if not cand: return None
        if len({c[2] for c in cand}) > 1: return None
        return self.emit(T, defs, pdb, nm, cand[0], 'verified' if nm in self.rtti else 'helper', need)

    def emit(self, T, defs, pdb, nm, c, role, need):
        t, leaf, size, fl = c
        if nm in need: return size           # recursion through a by-value cycle cannot happen in C++; guard anyway
        need = need | {nm}
        if leaf == 0x1007:
            ens = [(n, v) for k, v, ts, n, a in self.fields(T, fl) if k == 'enumerator']
            self.types[nm] = ('enum', 4, role, pdb, ens); return 4
        f = self.fields(T, fl); mem = []
        self.static_of[nm] = self.statics(T, fl)
        if any(k == 'vbase' for k, *_ in f): self.skipped[nm] = 'virtual base (MSVC vbptr layout)'; return None
        bases = [x for x in f if x[0] == 'base']; vf = any(k == 'vfptr' for k, *_ in f)
        for k, off, ts, n, a in bases:
            bt = int(ts[1:], 16); bleaf, bd = T.rec[bt]; bn = self.udt_name(bleaf, bd)
            bdef = [x for x in defs.get(bn, [])]
            if vf and off == 0 and bdef and not self.has_vfptr(T, bdef[0][3]) and bdef[0][2] > 1:
                self.skipped[nm] = 'vfptr at 0 before non-polymorphic base %s (Borland order not certain)' % bn; return None
        if vf and not any(off == 0 for k, off, *_ in bases): mem.append((0, '_vptr', 'p:v', 4, None))
        for k, off, ts, n, a in f:
            if k not in ('base', 'member'): continue
            s = self.spec(T, defs, pdb, int(ts[1:], 16), need)
            if k == 'base':
                if s[1] <= 1: continue       # empty base (MSVC size 1): no bytes of its own
                n = 'base_' + (s[0][2:] if s[0].startswith('s:') else 'unknown')
            mem.append((off, n, s[0], s[1], s[2:] if len(s) > 2 else None))
        # empty member/base overlapping the next one
        offs = sorted((o, sz) for o, n, s, sz, b in mem if not b)
        if leaf != 0x1006:
            if any(o1 == o2 and s1 == 1 for (o1, s1), (o2, s2) in zip(offs, offs[1:])):
                self.skipped[nm] = 'empty base/member (size 1) shares an offset (MSVC/Borland empty-class rule)'; return None
        # bit fields: one container per offset
        out = []; bits = collections.OrderedDict()
        for o, n, s, sz, b in mem:
            if b: bits.setdefault(o, [s, sz, []])[2].append(n)
            else: out.append((o, n, s, sz))
        for o, (s, sz, names) in bits.items(): out.append((o, '|'.join(names), s, sz))
        out.sort()
        self.types[nm] = ('union' if leaf == 0x1006 else 'struct', size, role, pdb, out)
        return size


def main():
    a = sys.argv[1:]
    out = a[a.index('--out') + 1] if '--out' in a else os.path.join(ROOT, 'ghidra', 'msvc1999_types.tsv')
    rtti = {r['name']: int(r['size']) for r in csv.DictReader(open(os.path.join(ROOT, 'tables', 'rtti_classes_retail.csv'), newline=''))}
    rows = [r for r in csv.DictReader(open(os.path.join(ROOT, 'tables', 'msvc1999_class_sizes.csv'), newline='')) if r['retail_size_in_pdb']]
    E = Emitter(rtti); E.want = {r['class'] for r in rows}
    for r in rows:
        nm = r['class']; pdb = r['retail_size_in_pdb']
        if nm in E.types or nm in E.skipped: continue
        T, defs = E.load(pdb)
        cand = [c for c in defs.get(nm, []) if c[2] == rtti[nm]]
        if not cand: E.skipped[nm] = 'no definition of retail size in %s' % pdb; continue
        E.emit(T, defs, pdb, nm, cand[0], 'verified', frozenset())
    # pointers to a wanted class that was skipped: void
    ok = set(E.types)
    def fix(s):
        if s.startswith('p:'): return 'p:' + fix(s[2:])
        if s.startswith('a:'): n, r = s[2:].split(':', 1); return 'a:%s:%s' % (n, fix(r))
        if s.startswith('s:') and s[2:] not in ok: return 'v'
        return s
    w = open(out, 'w', newline='')
    w.write('# June 1999 MSVC PDB types for Ghidra (scripts/msvc1999_ghidra_types.py); reconstruction evidence, not source\n')
    for nm, (kind, size, role, pdb, body) in E.types.items():
        w.write('T\t%s\t%s\t%d\t%s\t%s\n' % (kind, nm, size, role, pdb))
        for x in body:
            if kind == 'enum': w.write('E\t%s\t%d\n' % x)
            else: w.write('M\t%d\t%s\t%s\n' % (x[0], x[1], fix(x[2])))
    for nm, why in sorted(E.skipped.items()): w.write('S\t%s\t%s\n' % (nm, why))
    verified = {n for n, v in E.types.items() if v[2] == 'verified' and n in rtti}
    nf = ns = 0
    for r in csv.DictReader(open(os.path.join(ROOT, 'tables', 'function_names_retail.csv'), newline='')):
        b = r['best_name']
        if '::' in b and b.rsplit('::', 1)[0] in verified:
            if b.rsplit('::', 1)[1] in E.static_of.get(b.rsplit('::', 1)[0], ()): ns += 1; continue
            w.write('F\t%s\t%s\n' % (r['addr'], b.rsplit('::', 1)[0])); nf += 1
    w.close()
    roles = collections.Counter(v[2] for v in E.types.values())
    print('types: %d (%s); RTTI classes with a retail-size PDB version: %d, emitted %d, skipped %d; functions to type `this`: %d (static in the PDB, left alone: %d) -> %s' % (
        len(E.types), dict(roles), len(rows), len(verified), len([n for n in E.skipped if n in E.want]), nf, ns, os.path.relpath(out, ROOT)))
    for nm, why in sorted(E.skipped.items()): print('  skipped %-30s %s%s' % (nm, why, '' if nm in E.want else '  (helper)'))

if __name__ == '__main__':
    main()
