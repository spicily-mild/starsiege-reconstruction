#!/usr/bin/env python3
"""Classify the rows of tables/function_names_retail.csv that the Ghidra retail export lacks (WORK_PACKAGES A3).

usage (from the project root, python3 -I):
  scripts/export_gaps.py            classify against data/ghidra_export_retail/index.tsv, print counts, write tables/export_gaps.csv
  scripts/export_gaps.py --starts   print the class (b) addresses of the WHOLE table (independent of the index), one 0xADDR<TAB>evidence per
                                    line; tools/ghidra_export adds them to its names file as function starts

classes:
  a  type-descriptor record in .text (work/out1000/classes.csv column tpid): not code
  b  certainly reached as code: target of a direct call (work/out1000/calls.csv) or of a relocated pointer stored in .data
     (base-relocation sites of the retail exe inside .data whose value is the address)
  c  the rest (not touched)
The exe is read as data only.
"""
import csv, struct, sys, collections

EXE = 'data/builds/Starsiege_1000_retail.exe'
TABLE = 'tables/function_names_retail.csv'
INDEX = 'data/ghidra_export_retail/index.tsv'


def pe_sections(d):
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    opt = pe + 24
    base = struct.unpack_from('<I', d, opt + 28)[0]
    relrva, relsz = struct.unpack_from('<II', d, opt + 96 + 5 * 8)
    so = opt + struct.unpack_from('<H', d, pe + 20)[0]
    secs = []
    for i in range(nsec):
        name = d[so + 40 * i: so + 40 * i + 8].rstrip(b'\0').decode('latin1')
        vsz, rva, rsz, raw = struct.unpack_from('<IIII', d, so + 40 * i + 8)
        secs.append((name, base + rva, vsz, raw, rsz))
    return base, secs, relrva, relsz


def data_pointers(d):
    """address in .text -> number of relocated dwords in .data holding it"""
    base, secs, relrva, relsz = pe_sections(d)
    sec = {s[0]: s for s in secs}
    def off(va):
        for name, sva, vsz, raw, rsz in secs:
            if sva <= va < sva + rsz: return raw + va - sva
        return None
    _, tva, tvsz, _, trsz = sec['.text']
    _, dva, dvsz, _, drsz = sec['.data']
    out = collections.Counter()
    p = off(base + relrva); end = p + relsz
    while p < end:
        page, size = struct.unpack_from('<II', d, p)
        if size < 8: break
        for i in range((size - 8) // 2):
            e = struct.unpack_from('<H', d, p + 8 + 2 * i)[0]
            if e >> 12 != 3: continue
            va = base + page + (e & 0xfff)
            if not (dva <= va < dva + drsz): continue
            v = struct.unpack_from('<I', d, off(va))[0]
            if tva <= v < tva + trsz: out[v] += 1
        p += size
    return out


def main():
    d = open(EXE, 'rb').read()
    rows = list(csv.DictReader(open(TABLE)))
    desc = {int(r['tpid'], 16) for r in csv.DictReader(open('work/out1000/classes.csv')) if r['tpid'].startswith('0x')}
    called = collections.Counter(int(r['callee'], 16) for r in csv.DictReader(open('work/out1000/calls.csv')))
    ptrs = data_pointers(d)

    def cls(a):
        if a in desc: return 'a', 'type descriptor'
        ev = []
        if called[a]: ev.append('call x%d' % called[a])
        if ptrs[a]: ev.append('.data pointer x%d' % ptrs[a])
        return ('b', '; '.join(ev)) if ev else ('c', '')

    if '--starts' in sys.argv:
        for r in rows:
            a = int(r['addr'], 16); k, ev = cls(a)
            if k == 'b': print('0x%X\t%s' % (a, ev))
        return
    idx = set()
    for l in open(INDEX):
        p = l.split('\t')
        if p[0].startswith('0x'): idx.add(int(p[0], 16))
    miss = [r for r in rows if int(r['addr'], 16) not in idx]
    n = collections.Counter(); first = collections.defaultdict(list); byev = collections.Counter()
    with open('tables/export_gaps.csv', 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['addr', 'size', 'class', 'evidence'])
        for r in miss:
            a = int(r['addr'], 16); k, ev = cls(a)
            n[k] += 1; w.writerow(['0x%x' % a, r['size'], k, ev])
            if len(first[k]) < 10: first[k].append('0x%x' % a)
            if k == 'b': byev[('call' if called[a] else '') + ('+' if called[a] and ptrs[a] else '') + ('ptr' if ptrs[a] else '')] += 1
    print('table rows %d, in export %d, missing %d' % (len(rows), len(rows) - len(miss), len(miss)))
    print('  (a) descriptor records %d   (b) call or .data-pointer targets %d %s   (c) rest %d' % (n['a'], n['b'], dict(byev), n['c']))
    for k in 'abc': print('  first (%s): %s' % (k, ' '.join(first[k])))
    print('coverage: %d of %d table rows = %.2f%%' % (len(rows) - len(miss), len(rows), 100.0 * (len(rows) - len(miss)) / len(rows)))


main()
