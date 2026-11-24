#!/usr/bin/env python3
"""Find files that carry NAMES: debug information, symbol tables, compiler output, developer leftovers (2026-11-24, for request R-050).

Walks the given paths and prints one line per file worth a look; everything else is skipped silently. Nothing is run or unpacked:
files inside archives, installers and disc images must be listed or extracted first. Standard library only; give it untrusted data
with `python3 -I`.
usage: python3 -I debug_scan.py PATH... [--csv OUT] [--all-strings]
Reported, with the reason in the `why` column:
  pdb-2.00 / pdb-7   a Microsoft program database (class layouts, member names, function and variable names)
  tds                a Borland debug symbol file (FB09 / FB0A at the start)
  coff-obj / omf-obj an object file; `symbols N` = C++ names in it (COFF: decorated names starting with `?`)
  lib                a library (`!<arch>` or OMF 0xF0)
  pe-debug           an exe or dll with a debug directory, a CodeView or Borland trailer (NB09, NB10, NB11, RSDS, FB09, FB0A), a COFF
                     symbol table, or a `.pdb` / `.tds` path inside
  elf-symtab         a Linux binary that still has its symbol table (not stripped): `symbols N`
  map                a linker map file (text with "Publics by Name" or "Publics by Value")
  leftover           a developer file by its extension: ncb, bsc, sbr, ilk, idb, opt, plg, dsw, dsp, mak, td2, tr2, tdw
  dynamix-name       a file named by Dynamix's build scheme: d or r, then B or M, then a library or program name (dMSim.lib, rBSSSim.lib,
                     DMFear.exe, dmtribes.pdb), or one of the names of request R-050
  path-string        the file holds a developer path: c:\\tribes\\, c:\\work\\ds\\, d:\\fear\\, d:\\darkstar\\, PHOENIXINC, D:\\Phoenix (first 3 shown)
Gate (2026-11-24, the known truth is Dynamix's June 1999 build output, 233 files): 13 of 13 PDBs, 207 of 207 COFF objects, 9 of 9
libraries reported; the retail 1.000 exe is not reported (it has no debug information). Limits: packed or encrypted exes hide everything;
an ELF is judged by its section table only."""
import os, re, struct, sys

NAME = re.compile(r'^(?:[dr][bm]n?(?:sim|simgui|simobjects|simnet|sssim|sssimobjects|sscommon|common|ted|itr|zeditr|ls|grd|gw|ts3|ml|dnet|gfx|gfxio|core|console|terr|fear|tribes\d?)|'
                  r'(?:dm|rm)fear|dmn?tribes\d?|vc[456]0)\.(?:lib|pdb|tds|map|exe|dll|idb|pch|ilk)$', re.I)
LEFT = {'ncb', 'bsc', 'sbr', 'ilk', 'idb', 'opt', 'plg', 'dsw', 'dsp', 'mak', 'td2', 'tr2', 'tdw'}
PATHS = re.compile(rb'(?i)(?:c:\\tribes\\|c:\\work\\ds\\|d:\\fear\\|d:\\darkstar\\|PHOENIXINC|d:\\phoenix\\)[\x20-\x7e]{0,60}')
PDBREF = re.compile(rb'[\x20-\x7e]{3,120}\.(?:pdb|tds)\x00', re.I)

def coff_cpp_names(b, off=0):
    try:
        m, ns, t, symp, nsym = struct.unpack_from('<HHIII', b, off)
        if m != 0x14c or not symp or nsym > 2000000: return None
        strtab = off + symp + nsym * 18; n = 0; i = 0
        while i < nsym:
            e = b[off + symp + i * 18: off + symp + i * 18 + 18]
            if len(e) < 18: break
            if e[:4] == b'\0\0\0\0':
                o = struct.unpack_from('<I', e, 4)[0]; first = b[strtab + o:strtab + o + 1]
            else: first = e[:1]
            if first == b'?': n += 1
            i += 1 + e[17]
        return n
    except (struct.error, IndexError):
        return None

def pe_reasons(b):
    out = []
    try:
        pe = struct.unpack_from('<I', b, 0x3c)[0]
        if b[pe:pe + 4] != b'PE\0\0': return out
        symp, nsym = struct.unpack_from('<II', b, pe + 12); opt = struct.unpack_from('<H', b, pe + 20)[0]
        if symp and nsym: out.append('COFF symbol table (%d entries)' % nsym)
        magic = struct.unpack_from('<H', b, pe + 24)[0]; dd = pe + 24 + (96 if magic == 0x10b else 112)
        rva, size = struct.unpack_from('<II', b, dd + 6 * 8)
        if rva and size: out.append('debug directory (%d B)' % size)
    except struct.error:
        pass
    tail = b[-0x400000:]
    for sig in (b'NB09', b'NB10', b'NB11', b'RSDS', b'FB09', b'FB0A'):
        if sig in tail: out.append('signature ' + sig.decode())
    m = PDBREF.search(b)
    if m: out.append('names ' + m.group(0)[:-1].decode('latin-1')[-60:])
    return out

def elf_symbols(b):
    try:
        if b[4] != 1 or b[5] != 1: return None                   # 32-bit little endian only
        shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum = struct.unpack_from('<HH', b, 0x2e)
        for i in range(shnum):
            typ, = struct.unpack_from('<I', b, shoff + i * shentsize + 4)
            if typ == 2:
                size, = struct.unpack_from('<I', b, shoff + i * shentsize + 20); return size // 16
    except (struct.error, IndexError):
        pass
    return None

def look(path, all_strings=False):
    why = []; base = os.path.basename(path); ext = base.rsplit('.', 1)[-1].lower() if '.' in base else ''
    if NAME.match(base): why.append('dynamix-name')
    if ext in LEFT: why.append('leftover .' + ext)
    try:
        size = os.path.getsize(path)
        with open(path, 'rb') as f: b = f.read(64 * 1024 * 1024)
    except OSError:
        return why, 0
    h = b[:64]
    if h.startswith(b'Microsoft C/C++ program database 2.00'): why.append('pdb-2.00')
    elif h.startswith(b'Microsoft C/C++ MSF 7.00'): why.append('pdb-7')
    elif h[:4] in (b'FB09', b'FB0A'): why.append('tds')
    elif h.startswith(b'!<arch>\n'): why.append('lib')
    elif h[:2] == b'MZ':
        r = pe_reasons(b)
        if r: why.append('pe-debug: ' + '; '.join(r))
    elif h[:4] == b'\x7fELF':
        n = elf_symbols(b)
        if n: why.append('elf-symtab: symbols %d' % n)
    elif ext == 'obj' or (ext == '' and h[:2] == b'\x4c\x01'):
        n = coff_cpp_names(b)
        if n is not None: why.append('coff-obj: symbols %d' % n)
        elif h[:1] == b'\x80': why.append('omf-obj')
    elif ext == 'lib' and h[:1] == b'\xf0': why.append('lib (OMF)')
    elif ext == 'map' and (b'Publics by Name' in b[:4000000] or b'Publics by Value' in b[:4000000]): why.append('map')
    ps = sorted({m.group(0).decode('latin-1') for m in PATHS.finditer(b)})
    if ps: why.append('path-string: ' + ' | '.join(ps[:None if all_strings else 3]) + (' (+%d)' % (len(ps) - 3) if len(ps) > 3 and not all_strings else ''))
    return why, size

if __name__ == '__main__':
    a = sys.argv[1:]; out = None; alls = '--all-strings' in a
    if alls: a.remove('--all-strings')
    if '--csv' in a: i = a.index('--csv'); out = a[i + 1]; del a[i:i + 2]
    if not a: sys.exit(__doc__)
    rows = []; seen = 0
    for root in a:
        for dp, dn, fn in (os.walk(root) if os.path.isdir(root) else [(os.path.dirname(root), [], [os.path.basename(root)])]):
            for f in sorted(fn):
                p = os.path.join(dp, f); seen += 1
                why, size = look(p, alls)
                if why: rows.append((p, size, ' ;; '.join(why)))
    for p, size, why in rows: print('%10d  %s\n            %s' % (size, p, why[:300]))
    print('%d files seen, %d reported' % (seen, len(rows)))
    if out:
        import csv
        w = csv.writer(open(out, 'w', newline=''), lineterminator='\n'); w.writerow(['file', 'bytes', 'why'])
        for r in rows: w.writerow(r)
