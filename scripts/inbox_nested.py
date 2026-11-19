#!/usr/bin/env python3
"""List the members of every archive named in an inbox index without unpacking (7z l -slt; nothing is executed).

Usage: python3 -I scripts/inbox_nested.py data/inbox_index.csv data/inbox_nested.csv
Reads the index of scripts/inbox_index.py, lists kinds zip/7z/rar/mscab/gzip(.tar.gz only) and PE files (self-extractors),
writes archive,member,size,crc and prints: archives listed/failed, members per extension class, and the members that matter to the
reconstruction (binaries, debug/map files, C/C++ source, makefiles, libs, objects, docs).
Paths can come from forum and member-list dumps: OUT stays under git-ignored data/.
Future uses: any archive tree (data/archive, a later inbox snapshot); grep the OUT csv for a file name before unpacking anything.
"""
import sys, csv, subprocess, collections, os
DEV = {'exe', 'dll', 'map', 'tds', 'pdb', 'sym', 'dbg', 'lib', 'obj', 'cpp', 'h', 'c', 'asm', 'mak', 'def', 'rc', 'ide', 'hpp', 'inc',
       'doc', 'pdf', 'hlp', 'chm', 'rtf', 'vxd', 'ocx', 'bpr', 'dsp', 'dsw'}
def _safe_out(out, header):
    """Refuse to overwrite anything that is not an earlier output of this tool (a wrong first argument once wrote a file named --help)."""
    if out.startswith('-'): sys.exit('the first argument is the output file, not an option: %s' % out)
    if os.path.isdir(out): sys.exit('the output path is a folder: %s' % out)
    if os.path.exists(out) and os.path.getsize(out):
        with open(out, encoding='utf-8', errors='replace') as fh: first = fh.readline().strip()
        if first != header: sys.exit('REFUSED: %s exists and is not an output of this tool' % out)

def main():
    idx, out = sys.argv[1], sys.argv[2]
    _safe_out(out, 'archive,member,size,crc')
    rows = list(csv.DictReader(open(idx, newline='', encoding='utf-8', errors='surrogateescape')))
    seen = set(); n_ok = n_fail = 0; ext = collections.Counter(); extb = collections.Counter(); fails = []
    w = csv.writer(open(out, 'w', newline='', encoding='utf-8', errors='surrogateescape'))
    w.writerow(['archive', 'member', 'size', 'crc'])
    for r in rows:
        k = r['kind']; p = r['path']
        if k not in ('zip', '7z', 'rar', 'mscab', 'pe') and not p.lower().endswith(('.tar.gz', '.tgz', '.tar')):
            continue
        if r['sha256'] in seen: continue
        seen.add(r['sha256'])
        try:
            o = subprocess.run(['7z', 'l', '-slt', '-ba', '-p', '-t*' if False else '-y', p], capture_output=True, timeout=300).stdout.decode('utf-8', 'replace')
        except Exception as e:
            n_fail += 1; fails.append(p); continue
        cur = {}; got = 0
        def flush():
            nonlocal got
            if cur.get('Path') and cur.get('Attributes', '')[:1] != 'D' and cur.get('Folder', '-') != '+':
                m = cur['Path']
                if k == 'pe' and (m.startswith('.') and m[1:] in ('text', 'data', 'rsrc', 'reloc', 'rdata', 'idata', 'edata', 'tls', 'bss') or m.startswith('.rsrc') or m in ('CODE', 'DATA', 'BSS')):
                    return
                w.writerow([p, m, cur.get('Size', ''), cur.get('CRC', '')]); got += 1
                e = m.rsplit('.', 1)[-1].lower() if '.' in m.rsplit('/', 1)[-1] else ''
                ext[e] += 1; extb[e] += int(cur.get('Size') or 0)
        for line in o.splitlines():
            if not line.strip():
                flush(); cur = {}
            elif ' = ' in line:
                a, b = line.split(' = ', 1); cur[a] = b
        flush()
        if got: n_ok += 1
        elif k != 'pe': n_fail += 1; fails.append(p)
    print('archives with members: %d; not listable: %d' % (n_ok, n_fail))
    for f in fails[:15]: print('  not listed:', f[-110:])
    print('members by extension (top 40):')
    for e, n in ext.most_common(40): print('  %-8s %6d %12d B %s' % (e or '(none)', n, extb[e], '*' if e in DEV else ''))
main()
