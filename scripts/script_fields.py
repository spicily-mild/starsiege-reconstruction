#!/usr/bin/env python3
"""script_fields.py - the 1999 field names of the script-filled data classes, by offset (retail 1.000).

Why (owner, 2026-11-28): the ScanX file went in with the members named text1/text2/id/tag, and the owner had to point at the
campaign .cs files for the real names. Our own code already held them: retail's FearDynamicDataPlugin::init registers every
field of the nine script-filled classes by NAME, TYPE and OFFSET (registerClassBegin / registerData), and that function is in the
relink. `sources.py` searches by name, so it could not answer "what is the member at +0x0c of ScanXEntry called". This tool can:
it is the by-offset side of "sources first". `sources.py` prints these rows for a class or field name, so a brief shows them too.

usage (repo root):
  python3 -I scripts/script_fields.py                      # the classes: dbm type, fields, .cs blocks in the extracted data, recon header
  python3 -I scripts/script_fields.py WORD [WORD ...]      # every row whose class or field is WORD (case-insensitive)
  python3 -I scripts/script_fields.py --write              # rewrite tables/script_fields_retail.csv (retail facts only: no recon names)
  .venv/bin/python -I scripts/script_fields.py --check [CLASS ...] [--all] [--rev REV]
        compile each class's recon header (scripts/class_layout.py, about 2 s a class) and compare the member at each registered
        offset with the registered name: `differs` = a member of another name (a rename lead: the script name is the 1999 name),
        `none` = no member starts at that offset, `no header` = recon/include declares no class of that name. --all prints the
        `same` rows too. --rev REV reads the headers of that recon commit instead of the working tree (used by the gate).
  .venv/bin/python -I scripts/script_fields.py --gate

Source: recon/program/code/FearDynamicDataPlugin_p1.cpp (DynamicDataPlugin::init, retail 0x54f5e7-0x5500bf). The file is an active
line of tools/swaps.txt, so its code and its literals are byte-identical with retail in the relink: the names, type ids and offsets
are retail's, not ours. The tool says so if the file ever leaves the relink. Type ids are persist.h CoreTypes (0 string,
1 case string, 2 int, 3 float, 4 bool, 5 Point3F, 6 ColorF, 7 TMat3F, 8 Box3F).
Left out, and printed: registerData lines that are not four literals; classes whose header --check cannot compile; members of
base classes and of nested structs (class_layout.py lists a class's own members only, so such a field shows as `none`).
The .cs count is the number of `CLASS name` block heads in data/extract/pick_nov13/data1_files (0 = no data file in that pick
declares one; other picks are not read).

Gate (2026-11-28, `--gate`; one round): (1) every class and field name is a NUL-terminated string of the retail exe: 139 of 139
(9 classes, 130 fields); (2) known truth, the six members renamed on 2026-11-28 (recon 1dc7721): on the headers of 1dc7721~1
--check flags exactly those six as `differs` for ScanXEntry and EncyclopediaEntry (text1, text2, id, tag; timelineText,
eventRichText), and on the current headers none: 6 of 6, 0 false."""
import csv, glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = 'recon/program/code/FearDynamicDataPlugin_p1.cpp'
TABLE = 'tables/script_fields_retail.csv'
EXE = 'data/builds/Starsiege_1000_retail.exe'
CS = 'data/extract/pick_nov13/data1_files'
TYPES = ['string', 'case string', 'int', 'float', 'bool', 'Point3F', 'ColorF', 'TMat3F', 'Box3F']
COLS = ['class', 'dbm_type', 'field', 'type_id', 'type', 'offset', 'count', 'source']
# a registered class that recon declares under another name or in a header the search would not find: class -> (header, recon class)
ALIAS = {}


def in_relink():
    for l in open(os.path.join(ROOT, 'tools/swaps.txt'), errors='replace'):
        t = l.split()
        if t and t[0] == SRC: return True
    return False


def parse():
    """-> (rows, left_out): rows in the order retail registers them"""
    rows = []; left = []; cls = None; dbm = ''
    for n, l in enumerate(open(os.path.join(ROOT, SRC), errors='replace'), 1):
        m = re.search(r'\bregisterClassBegin\(\s*"(\w+)"\s*,\s*[^,]+,\s*(\d+)\s*\)\s*;', l)
        if m: cls, dbm = m.group(1), m.group(2); continue
        if re.search(r'\bregisterClassEnd\(\s*\)\s*;', l): cls = None; continue
        if 'registerData(' not in l or '::registerData(' in l: continue
        m = re.search(r'\bregisterData\(\s*"(\w+)"\s*,\s*(\d+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*,\s*(\d+)\s*\)\s*;', l)
        if not m or cls is None: left.append('%s:%d %s' % (SRC, n, l.strip()[:90])); continue
        t = int(m.group(2))
        rows.append({'class': cls, 'dbm_type': dbm, 'field': m.group(1), 'type_id': str(t),
                     'type': TYPES[t] if t < len(TYPES) else '?', 'offset': '0x%x' % int(m.group(3), 0), 'count': m.group(4),
                     'source': 'retail 0x54f5e7-0x5500bf (FearDynamicDataPlugin::init)'})
    return rows, left


def find_header(cls, rev=None):
    """-> (header path relative to the repo root, recon class) or None"""
    if cls in ALIAS: return ALIAS[cls]
    pat = re.compile(r'\b(class|struct)\s+%s\b(?:[^;{/]|/(?!/)|//[^\n]*)*\{' % re.escape(cls))
    if rev:
        names = subprocess.run(['git', '-C', os.path.join(ROOT, 'recon'), 'ls-tree', '--name-only', rev, 'include/'],
                               capture_output=True, text=True).stdout.split()
        for h in sorted(names):
            if not h.endswith('.h'): continue
            t = subprocess.run(['git', '-C', os.path.join(ROOT, 'recon'), 'show', '%s:%s' % (rev, h)], capture_output=True,
                               text=True, errors='replace').stdout
            if pat.search(t): return ('recon/' + h, cls)
        return None
    for h in sorted(glob.glob(os.path.join(ROOT, 'recon/include/*.h'))):
        if pat.search(open(h, errors='replace').read()): return (os.path.relpath(h, ROOT), cls)
    return None


def layout(header, cls, rev=None):
    """-> ({offset: member}, size) or an error string"""
    path = os.path.join(ROOT, header)
    if rev:
        d = os.path.join(ROOT, 'work/script_fields', re.sub(r'\W', '_', rev)); os.makedirs(d, exist_ok=True)
        path = os.path.join(d, os.path.basename(header))
        t = subprocess.run(['git', '-C', os.path.join(ROOT, 'recon'), 'show', '%s:%s' % (rev, header[len('recon/'):])],
                           capture_output=True).stdout
        open(path, 'wb').write(t)
    py = os.path.join(ROOT, '.venv/bin/python')
    r = subprocess.run([py if os.path.exists(py) else sys.executable, '-I', os.path.join(ROOT, 'scripts/class_layout.py'), path, cls],
                       capture_output=True, text=True, errors='replace', cwd=ROOT)
    offs = {}; size = None
    for l in r.stdout.splitlines():
        m = re.match(r'\s*0x([0-9a-f]+)\s+sizeof\(', l)
        if m: size = int(m.group(1), 16); continue
        m = re.match(r'\s*0x([0-9a-f]+)\s+(\w+)\s*$', l)
        if m: offs.setdefault(int(m.group(1), 16), m.group(2))
    if size is None:
        e = [l for l in (r.stdout + r.stderr).splitlines() if l.strip()]
        return 'layout failed: ' + (e[-1][:110] if e else 'no output')
    return offs, size


def check(rows, classes, rev=None, show_all=False):
    """-> list of (class, field, offset, verdict, member) for every row of the chosen classes; prints the table"""
    out = []; order = []
    for r in rows:
        if r['class'] not in order: order.append(r['class'])
    for cls in order:
        if classes and cls.lower() not in classes: continue
        mine = [r for r in rows if r['class'] == cls]
        h = find_header(cls, rev)
        if not h:
            print('%-22s %3d fields  NO HEADER: recon/include declares no class or struct of this name (a lead: the class is not'
                  ' written yet, or it has another name: add it to ALIAS)' % (cls, len(mine)))
            out += [(cls, r['field'], r['offset'], 'no header', '') for r in mine]; continue
        lay = layout(h[0], h[1], rev)
        if isinstance(lay, str):
            print('%-22s %3d fields  %s  (%s)' % (cls, len(mine), lay, h[0]))
            out += [(cls, r['field'], r['offset'], 'layout failed', '') for r in mine]; continue
        offs, size = lay; res = []
        for r in mine:
            o = int(r['offset'], 16); m = offs.get(o)
            if m is None:
                below = [x for x in offs if x < o]
                inside = '' if not below else 'inside or after %s (+0x%x)' % (offs[max(below)], max(below))
                res.append((cls, r['field'], r['offset'], 'none', inside))
            else:
                res.append((cls, r['field'], r['offset'], 'same' if m == r['field'] else 'differs', m))
        n = {v: sum(1 for x in res if x[3] == v) for v in ('same', 'differs', 'none')}
        print('%-22s %3d fields  same %d, differs %d, none %d   (%s, 0x%x B)' % (cls, len(mine), n['same'], n['differs'], n['none'], h[0], size))
        for c, f, o, v, m in res:
            if v != 'same' or show_all:
                print('   %-6s %-8s script name %-24s %s' % (o, v, f, ('recon member ' + m) if v != 'none' else m))
        out += res
    return out


def gate():
    rows, left = parse()
    exe = open(os.path.join(ROOT, EXE), 'rb').read()
    names = sorted({r['class'] for r in rows}) + sorted({(r['class'], r['field']) for r in rows})
    words = [n if isinstance(n, str) else n[1] for n in names]
    ok = sum(1 for w in words if (b'\0' + w.encode() + b'\0') in exe)
    print('gate 1: names that are a NUL-terminated string of the retail exe: %d of %d (%d classes, %d fields)%s'
          % (ok, len(words), len({r['class'] for r in rows}), len(rows),
             '' if ok == len(words) else '  MISSING: ' + ', '.join(w for w in words if (b'\0' + w.encode() + b'\0') not in exe)[:200]))
    truth = {('ScanXEntry', 'shortTxt', 'text1'), ('ScanXEntry', 'longTxt', 'text2'), ('ScanXEntry', 'date', 'id'),
             ('ScanXEntry', 'type', 'tag'), ('EncyclopediaEntry', 'timeLineTxt', 'timelineText'),
             ('EncyclopediaEntry', 'eventRichTxt', 'eventRichText')}
    two = {'scanxentry', 'encyclopediaentry'}
    print('-- headers of recon 1dc7721~1 (before the renames):')
    old = {(c, f, m) for c, f, o, v, m in check(rows, two, rev='1dc7721~1') if v == 'differs'}
    print('-- current headers:')
    now = {(c, f, m) for c, f, o, v, m in check(rows, two) if v == 'differs'}
    print('gate 2: the six renames of 2026-11-28 flagged on the old headers: %d of 6, other flags there: %d; flagged on the current'
          ' headers: %d' % (len(old & truth), len(old - truth), len(now)))
    good = ok == len(words) and old == truth and not now and not left
    print('GATE %s' % ('PASSED' if good else 'FAILED'))
    return 0 if good else 1


def cs_blocks(classes):
    """block heads `CLASS name` per class in the extracted data files (a count; the files are untrusted data and only read)"""
    n = dict.fromkeys(classes, 0); pat = re.compile(r'^\s*(%s)\s+\w+\s*$' % '|'.join(map(re.escape, classes)))
    for d, _, fs in os.walk(os.path.join(ROOT, CS)):
        for f in fs:
            if not f.lower().endswith('.cs'): continue
            try:
                for l in open(os.path.join(d, f), errors='replace'):
                    m = pat.match(l)
                    if m: n[m.group(1)] += 1
            except OSError: pass
    return n


def lookup(words, rows=None, loose=False):
    """rows whose class or field is one of the words (case-insensitive); loose (sources.py): a word of four letters or more
    that is part of a class name counts too (ScanX finds ScanXEntry)"""
    if rows is None: rows = parse()[0]
    w = {x.lower() for x in words}
    part = lambda c: loose and any(len(x) >= 4 and x in c for x in w)
    return [r for r in rows if r['class'].lower() in w or r['field'].lower() in w or part(r['class'].lower())]


def main():
    a = sys.argv[1:]
    if '--gate' in a: sys.exit(gate())
    rows, left = parse()
    if not in_relink():
        print('WARNING: %s is not an active line of tools/swaps.txt: these rows are our file, not confirmed equal to retail' % SRC)
    for l in left: print('LEFT OUT (not four literals, or outside a class): ' + l)
    if '--write' in a:
        with open(os.path.join(ROOT, TABLE), 'w', newline='') as f:
            w = csv.DictWriter(f, COLS, lineterminator='\n'); w.writeheader(); w.writerows(rows)
        print('%s: %d rows, %d classes' % (TABLE, len(rows), len({r['class'] for r in rows}))); return
    if '--check' in a:
        rev = a[a.index('--rev') + 1] if '--rev' in a else None
        cl = {x.lower() for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] != '--rev')}
        res = check(rows, cl, rev, '--all' in a)
        n = {v: sum(1 for x in res if x[3] == v) for v in ('same', 'differs', 'none', 'no header', 'layout failed')}
        print('total %d fields: ' % len(res) + ', '.join('%s %d' % kv for kv in n.items()))
        return
    words = [x for x in a if not x.startswith('--')]
    if words:
        hit = lookup(words, rows)
        for r in hit: print('%-22s +%-6s %-24s %-11s x%s  dbm type %s' % (r['class'], r['offset'], r['field'], r['type'], r['count'], r['dbm_type']))
        print('%d rows for %s (of %d; retail registerData, %s)' % (len(hit), ' '.join(words), len(rows), SRC)); return
    order = []
    for r in rows:
        if r['class'] not in order: order.append(r['class'])
    cs = cs_blocks(order)
    print('class                  dbm fields .cs blocks  recon header')
    for c in order:
        h = find_header(c)
        print('%-22s %3s %6d %10d  %s' % (c, [r['dbm_type'] for r in rows if r['class'] == c][0], sum(1 for r in rows if r['class'] == c),
                                         cs[c], h[0] if h else '-- none: no class or struct of this name in recon/include'))
    print('%d fields in %d classes (retail registerData, %s; .cs blocks counted in %s)' % (len(rows), len(order), SRC, CS))


if __name__ == '__main__':
    main()
