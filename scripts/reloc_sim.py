"""Learn ILINK32's .reloc order rule: predict the order from the input objects and compare it with the linked exe, page by page.

usage: .venv/bin/python scripts/reloc_sim.py DIR [EXE]     DIR holds the objects and the response file (*.rsp) of a link
Prediction: objects in response-file order, records in file order, each FIXUPP fixup with M=1 (segment-relative) and a 32-bit
offset location becomes one .reloc entry at seg_base + record offset + data offset. Segment bases come from `anc_<addr>` publics
(delinked objects) or, where an object has none, from the exe's map is not available: such objects are reported as unplaced.
Prints: entries predicted/placed, pages whose order matches exactly, and the first mismatching pages."""
import sys, os, re, struct, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import omf, delink

def objects(d):
    rsp = [f for f in os.listdir(d) if f.endswith('.rsp')][0]
    txt = open(os.path.join(d, rsp), errors='replace').read().replace('+', '\n').split()
    return [t for t in txt if t.lower().endswith('.obj') and os.path.exists(os.path.join(d, t))]

def idx(b, i):
    return ((b[i] & 0x7f) << 8 | b[i + 1], i + 2) if b[i] & 0x80 else (b[i], i + 1)

def walk(path):
    """-> list of (segidx, offset) per absolute fixup in file order, and {segidx: base} from anc_ publics, and {segidx: name}."""
    lnames = ['']; segn = 0; segname = {}; base = {}; out = []; last = None
    for t, body, _ in omf.records(open(path, 'rb').read()):
        tt = t & 0xFE; big = t & 1
        if tt == 0x96:
            i = 0
            while i < len(body): l = body[i]; lnames.append(body[i + 1:i + 1 + l].decode('latin1')); i += 1 + l
        elif tt == 0x98:
            attr = body[0]; i = 1 + (3 if attr >> 5 == 0 else 0) + (4 if big else 2)
            segn += 1; segname[segn] = lnames[idx(body, i)[0]]
        elif tt == 0x90:
            i = 0; _, i = idx(body, i); si, i = idx(body, i)
            if si == 0: i += 2
            while i < len(body):
                l = body[i]; nm = body[i + 1:i + 1 + l].decode('latin1'); i += 1 + l
                off = struct.unpack_from('<I' if big else '<H', body, i)[0]; i += 4 if big else 2
                _, i = idx(body, i)
                m = re.match(r'anc_([0-9a-fA-F]+)$', nm)
                if m and si not in base: base[si] = int(m.group(1), 16) - off
        elif tt == 0xA0:
            si, i = idx(body, 0); off = struct.unpack_from('<I' if big else '<H', body, i)[0]; last = (si, off)
        elif tt in (0xC2, 0xA2):
            last = None                                                   # COMDAT / LIDATA: not handled (counted below)
        elif tt == 0x9C:
            for kind, it in omf.fixupp_items(body, bool(big)):
                if kind != 'fix': continue
                m, lt, dofs = it[0], it[1], it[2]
                if m == 1 and lt in (9, 13):
                    out.append((last[0], last[1] + dofs) if last else None)
    return out, base, segname

def main():
    d = sys.argv[1]; exe = sys.argv[2] if len(sys.argv) > 2 else [os.path.join(d, f) for f in os.listdir(d) if f.endswith('.exe')][0]
    pred = []; unplaced = collections.Counter()
    for o in objects(d):
        fx, base, segname = walk(os.path.join(d, o))
        for f in fx:
            if f is None or f[0] not in base: unplaced[o] += 1; continue
            pred.append(base[f[0]] + f[1])
    pe = delink.PE(exe); actual = sorted(pe.reloc_order, key=pe.reloc_order.get)
    P = collections.defaultdict(list); A = collections.defaultdict(list)
    for a in pred: P[a & ~0xfff].append(a)
    for a in actual: A[a & ~0xfff].append(a)
    aset = set(actual)
    print('predicted %d placed entries (%d in the exe), %d unplaced; exe has %d' % (len(pred), sum(a in aset for a in pred), sum(unplaced.values()), len(actual)))
    full = [p for p in A if sorted(P.get(p, [])) == sorted(A[p])]
    ok = [p for p in full if P[p] == A[p]]
    print('pages: %d in exe, %d fully predicted (same entry set), %d of those in the same order' % (len(A), len(full), len(ok)))
    bad = [p for p in full if P[p] != A[p]]
    for p in bad[:int(os.environ.get('SHOW', 3))]:
        print(hex(p), 'pred  :', ' '.join('%03x' % (a & 0xfff) for a in P[p][:36]))
        print(' ' * len(hex(p)), 'actual:', ' '.join('%03x' % (a & 0xfff) for a in A[p][:36]))
    if unplaced: print('unplaced by object (first 8):', unplaced.most_common(8))
    return P, A, full

if __name__ == '__main__': main()
