#!/usr/bin/env python3
"""Evidence triage: one line per Win32 executable (exe/dll) found under the given paths. Says, without running anything, what each
file is and whether it can tell us something about the 1999 source: toolchain, relocations (delinkable), debug information,
source-path and assert strings, Borland RTTI classes and how they overlap retail 1.000, embedded archives (installers).

usage: python3 -I scripts/pe_triage.py PATH... [--csv tables/evidence_builds.csv] [--all] [--min-classes N]
  PATH        files or directories (walked); only files that start with 'MZ' are read (downloaded/extracted files are untrusted data)
  --csv FILE  also write every column (stdout shows a compact table)
  --all       list byte-identical duplicates too (default: only the first copy, with a count)
Retail class names come from work/out1000/classes.csv when it exists. RTTI is read by scripts/extract_rtti.py into work/triage/<sha>/.
Columns: lnk = linker version; tool = borland | msvc | ? (RTL banner, imports); rel = has base relocations; dbg = debug directory types
and trailing Borland (FB09/FB0A) or CodeView (NB0x/RSDS) signatures; src = distinct source-file path strings; asrt = strings containing
'assert'; cls = RTTI classes total/shared with retail/not in retail; ovl = bytes after the last section and what they start with."""
import sys, os, re, struct, hashlib, csv, subprocess, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIG = 96 << 20                                   # larger files (installers): header and overlay only
MAGIC = [(b'PK\x03\x04', 'zip'), (b'MSCF', 'mscab'), (b'ISc(', 'ishield'), (b'Rar!', 'rar'), (b"7z\xbc\xaf", '7z'), (b'FB09', 'tds'), (b'FB0A', 'tds'),
         (b'NB0', 'codeview'), (b'RSDS', 'codeview'), (b'MZ', 'exe')]
DBGTYPE = {1: 'coff', 2: 'codeview', 3: 'fpo', 4: 'misc', 9: 'borland'}
DARKSTAR = [b'GFXBitmap', b'Persistent', b'SimObject', b'ResourceManager', b'StreamIO', b'GWWindow', b'SimManager', b'ITRInstance',
            b'GFXSurface', b'TSShape', b'ResourceObject', b'SimConsole']
SRC = re.compile(rb'[A-Za-z0-9_][A-Za-z0-9_\\/:.\-]{1,90}\.(?:cpp|cc|hpp|asm|inc|[ch])(?![A-Za-z0-9_.])', re.I)
DATE = re.compile(rb'(?:Jan|Feb|Mar|Apr|May|Jun|Jul|Aug|Sep|Oct|Nov|Dec) [ \d]\d (?:199\d|200\d)')

def retail_names():
    p = ROOT + '/work/out1000/classes.csv'
    return {r['name'] for r in csv.DictReader(open(p))} if os.path.exists(p) else None

def pe_info(path, d):
    r = dict(kind='', ts='', lnk='', tool='?', rel='', dbg='', src=0, src_ex='', asrt=0, cls='', cls_new='', dark=0, proto='', built='', ovl='', sects='', imports='')
    if len(d) < 0x40: r['kind'] = 'short'; return r
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    if pe + 0x100 > len(d) or d[pe:pe + 4] != b'PE\0\0':
        r['kind'] = 'NE (16-bit)' if d[pe:pe + 2] == b'NE' else 'DOS/other'; return r
    nsec, ts = struct.unpack_from('<HI', d, pe + 6); optsz, chars = struct.unpack_from('<HH', d, pe + 20); opt = pe + 24
    if struct.unpack_from('<H', d, opt)[0] != 0x10b: r['kind'] = 'PE (not 32-bit)'; return r
    base = struct.unpack_from('<I', d, opt + 28)[0]
    r['kind'] = 'dll' if chars & 0x2000 else 'exe'
    r['ts'] = time.strftime('%Y-%m-%d', time.gmtime(ts)) if 0 < ts < 0x7fffffff else str(ts)
    r['lnk'] = '%d.%02d' % (d[opt + 2], d[opt + 3])
    dirs = [struct.unpack_from('<II', d, opt + 96 + 8 * i) for i in range(min(16, struct.unpack_from('<I', d, opt + 92)[0]))]
    secs = []; end = 0
    for i in range(nsec):
        o = opt + optsz + i * 40
        if o + 40 > len(d): break
        vsz, va, rsz, roff = struct.unpack_from('<IIII', d, o + 8)
        secs.append((d[o:o + 8].rstrip(b'\0').decode('latin-1'), va, max(vsz, rsz), rsz, roff)); end = max(end, roff + rsz)
    r['sects'] = ' '.join(s[0] for s in secs)
    def off(rva):
        for n, va, sz, rsz, ro in secs:
            if va <= rva < va + sz and rva - va < rsz: return ro + rva - va
    r['rel'] = 'y' if len(dirs) > 5 and dirs[5][1] else 'n'
    dbg = []
    if len(dirs) > 6 and dirs[6][1]:
        o = off(dirs[6][0])
        for k in range(dirs[6][1] // 28 if o is not None else 0):
            t, sz = struct.unpack_from('<II', d, o + 28 * k + 12); dbg.append(DBGTYPE.get(t, 'type%d' % t) if sz else '')
    imps = []
    if len(dirs) > 1 and dirs[1][1]:
        o = off(dirs[1][0])
        while o is not None and o + 20 <= len(d):
            nm = struct.unpack_from('<I', d, o + 12)[0]
            if not nm: break
            q = off(nm)
            if q is not None: imps.append(d[q:d.find(b'\0', q, q + 64)].decode('latin-1').lower())
            o += 20
    r['imports'] = ' '.join(imps)
    if len(d) > end:
        head = d[end:end + 4]; r['ovl'] = '%d %s' % (len(d) - end, next((n for m, n in MAGIC if head.startswith(m)), head.hex()))
        if d[end:end + 4] in (b'FB09', b'FB0A'): dbg.append('tds')
    for sig in (b'FB09', b'FB0A', b'NB09', b'NB10', b'NB11', b'RSDS'):
        if d[-8:-4] == sig: dbg.append('trailer:' + sig.decode())
    r['dbg'] = ','.join(sorted(set(x for x in dbg if x))) or '-'
    if len(d) > BIG: r['kind'] += ' (large: header only)'; return r
    bor = re.search(rb'Borland C\+\+ - Copyright (\d{4}) Borland', d)
    if bor or any(i.startswith(('cw32', 'bds', 'owl', 'bids')) for i in imps): r['tool'] = 'borland' + (' ' + bor.group(1).decode() if bor else ' (rtl dll)')
    elif b'Microsoft Visual C++' in d or any(i.startswith(('msvc', 'mfc')) for i in imps): r['tool'] = 'msvc' + (' debug-rtl' if any(re.match(r'(msvc\w*d|mfc\w*d)\.dll', i) for i in imps) else '')
    elif b'WATCOM' in d: r['tool'] = 'watcom'
    src = sorted({m.group(0).decode('latin-1') for m in SRC.finditer(d)})
    src = [s for s in src if len(s) > 4 and not s.lower().endswith(('.inc',)) or '\\' in s]
    r['src'] = len(src); r['src_ex'] = ' | '.join(src[:6])
    r['asrt'] = len(set(re.findall(rb'[\x20-\x7e]{0,60}[Aa]ssert[\x20-\x7e]{0,60}', d)))
    r['dark'] = sum(1 for m in DARKSTAR if m in d)
    m = re.search(rb'V \d{3}\.\d{3}r', d); r['proto'] = m.group(0).decode() if m else ''
    r['built'] = ' | '.join(sorted({x.decode() for x in DATE.findall(d)})[:3])
    return r

def rtti(path, sha, retail):
    out = '%s/work/triage/%s' % (ROOT, sha[:16]); os.makedirs(out, exist_ok=True)
    if not os.path.exists(out + '/classes.csv'):
        try: subprocess.run([sys.executable, '-I', ROOT + '/scripts/extract_rtti.py', path, out], capture_output=True, timeout=300)
        except Exception: return '', ''
    if not os.path.exists(out + '/classes.csv'): return '', ''
    names = {r['name'] for r in csv.DictReader(open(out + '/classes.csv'))}
    if not names: return '0', ''
    if retail is None: return str(len(names)), ''
    new = sorted(names - retail)
    return '%d/%d/%d' % (len(names), len(names & retail), len(new)), ' '.join(new[:12])

def main():
    args = sys.argv[1:]; out = None; show_all = '--all' in args
    if '--csv' in args: i = args.index('--csv'); out = args[i + 1]; del args[i:i + 2]
    paths = [a for a in args if not a.startswith('--')]
    files = []
    for p in paths:
        if os.path.isdir(p):
            for dp, dn, fn in os.walk(p):
                dn.sort(); files += [os.path.join(dp, f) for f in sorted(fn)]
        else: files.append(p)
    retail = retail_names(); seen = {}; rows = []
    for f in files:
        try:
            with open(f, 'rb') as fh:
                if fh.read(2) != b'MZ': continue
                fh.seek(0); d = fh.read()
        except OSError: continue
        sha = hashlib.sha256(d).hexdigest()
        if sha in seen: seen[sha]['copies'] += 1; seen[sha]['dup_paths'].append(f); continue
        r = pe_info(f, d); r.update(path=f, size=len(d), sha256=sha, copies=1, dup_paths=[])
        if r['tool'].startswith('borland') and r['rel'] == 'y' and 'large' not in r['kind']: r['cls'], r['cls_new'] = rtti(f, sha, retail)
        seen[sha] = r; rows.append(r)
    cut = os.path.commonpath([os.path.abspath(p) for p in paths]) if paths else ''
    def rel(p): q = os.path.relpath(os.path.abspath(p), cut) if os.path.isdir(cut) else p; return q if len(q) <= 58 else '…' + q[-57:]
    print('%-58s %9s %-10s %-5s %-14s %-3s %-12s %4s %4s %-13s %-10s %s' % ('file', 'size', 'pe date', 'lnk', 'tool', 'rel', 'dbg', 'src', 'asrt', 'cls t/sh/new', 'proto', 'overlay'))
    for r in rows:
        print('%-58s %9d %-10s %-5s %-14s %-3s %-12s %4s %4s %-13s %-10s %s%s' % (rel(r['path']), r['size'], r['ts'] or r['kind'], r['lnk'], r['tool'][:14], r['rel'], r['dbg'][:12],
              r['src'] or '', r['asrt'] or '', r['cls'], r['proto'], r['ovl'], '  x%d' % r['copies'] if r['copies'] > 1 else ''))
    print('%d executables (%d distinct) under %s' % (sum(r['copies'] for r in rows), len(rows), ' '.join(paths)))
    if out:
        cols = ['path', 'size', 'sha256', 'kind', 'ts', 'lnk', 'tool', 'rel', 'dbg', 'src', 'asrt', 'cls', 'dark', 'proto', 'built', 'ovl', 'sects', 'imports', 'copies', 'src_ex', 'cls_new']
        with open(out, 'w', newline='') as fh:
            w = csv.writer(fh, lineterminator='\n'); w.writerow(cols)
            for r in rows: w.writerow([r[c] for c in cols])
        print('wrote', out)
if __name__ == '__main__': main()
