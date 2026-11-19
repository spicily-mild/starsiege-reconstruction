#!/usr/bin/env python3
"""Index an unpacked inbox tree (untrusted data): path, size, sha1, sha256, kind.

Usage (from the repo root, python3 -I):
  python3 -I scripts/inbox_index.py OUT.csv ROOT [ROOT...] [--known tables/evidence_builds.csv] [--summary tables/inbox_summary.csv]

The full index holds file paths taken from web mirrors, which can include forum and member-list dumps: write OUT.csv under
git-ignored data/ (CLAUDE.md, personal data rule). --summary writes a committed-safe table: per top folder and kind, the count and bytes only.
Prints: totals per root, per kind, PE files (distinct sha256) known / not known in the --known table, nested archives.
Kind is from magic bytes first, then the extension. .git and __pycache__ folders are counted, not indexed.
Future uses: any later inbox snapshot (compare two OUT.csv by sha1 to see what an agent added), the old PCs' archives.
"""
import sys, os, csv, hashlib, collections

MAGIC = [(b'MZ', 'pe'), (b'PK\x03\x04', 'zip'), (b'7z\xbc\xaf\x27\x1c', '7z'), (b'Rar!', 'rar'), (b'MSCF', 'mscab'),
         (b'ISc(', 'ishield'), (b'\x1f\x8b', 'gzip'), (b'%PDF', 'pdf'), (b'PVOL', 'vol'), (b'VOL ', 'vol'), (b'VOLN', 'vol'),
         (b'\x89PNG', 'image'), (b'\xff\xd8\xff', 'image'), (b'GIF8', 'image'), (b'BM', 'image?'), (b'RIFF', 'riff'),
         (b'WARC/', 'warc'), (b'SQLite format 3', 'sqlite'), (b'\x7fELF', 'elf'), (b'ID3', 'audio'), (b'OggS', 'audio')]
EXT = {'cs': 'cs-script', 'mis': 'mission', 'vol': 'vol', 'zip': 'zip', 'exe': 'pe?', 'dll': 'pe?', 'htm': 'html', 'html': 'html',
       'txt': 'text', 'md': 'markdown', 'py': 'python', 'json': 'json', 'csv': 'csv', 'tsv': 'csv', 'jsonl': 'json', 'log': 'log',
       'iso': 'disc', 'bin': 'disc?', 'cue': 'disc', 'img': 'disc?', 'mdf': 'disc?', 'nrg': 'disc?', 'rec': 'recording',
       'map': 'map?', 'tds': 'debug?', 'pdb': 'debug?', 'sym': 'debug?', 'lib': 'lib', 'obj': 'obj', 'h': 'c-source', 'cpp': 'c-source',
       'c': 'c-source', 'asm': 'c-source', 'rs': 'source', 'js': 'web', 'css': 'web', 'php': 'web', 'jpg': 'image', 'jpeg': 'image',
       'gif': 'image', 'png': 'image', 'bmp': 'image', 'wav': 'audio', 'mp3': 'audio', 'doc': 'doc', 'rtf': 'doc', 'pdf': 'pdf',
       'warc': 'warc', 'gz': 'gzip', 'rar': 'rar', '7z': '7z', 'cab': 'mscab', 'dml': 'game-data', 'dts': 'game-data',
       'dtb': 'game-data', 'dig': 'game-data', 'bwm': 'game-data', 'pba': 'game-data', 'pft': 'game-data', 'gui': 'game-data',
       'veh': 'vehicle', 'fvh': 'vehicle', 'sfx': 'audio', 'ted': 'terrain', 'dtf': 'terrain', 'dsc': 'text', 'ini': 'text',
       'cfg': 'text', 'gdb': 'ghidra', 'gpr': 'ghidra', 'rep': 'ghidra', 'skill': 'zip'}

def kind_of(path, head):
    for m, k in MAGIC:
        if head.startswith(m):
            if k == 'image?' and not path.lower().endswith('.bmp'):
                continue
            return k
    e = path.rsplit('.', 1)[-1].lower() if '.' in os.path.basename(path) else ''
    return EXT.get(e, 'other:' + e if e else 'other')

def _safe_out(out, header):
    """Refuse to overwrite anything that is not an earlier output of this tool (a wrong first argument once wrote a file named --help)."""
    if out.startswith('-'): sys.exit('the first argument is the output file, not an option: %s' % out)
    if os.path.isdir(out): sys.exit('the output path is a folder: %s' % out)
    if os.path.exists(out) and os.path.getsize(out):
        with open(out, encoding='utf-8', errors='replace') as fh: first = fh.readline().strip()
        if first != header: sys.exit('REFUSED: %s exists and is not an output of this tool' % out)

def main():
    a = sys.argv[1:]
    known = summ = None
    if '--known' in a:
        i = a.index('--known'); known = a[i + 1]; del a[i:i + 2]
    if '--summary' in a:
        i = a.index('--summary'); summ = a[i + 1]; del a[i:i + 2]
    out, roots = a[0], a[1:]
    _safe_out(out, 'path,size,sha1,sha256,kind')
    kn = {}
    if known:
        for r in csv.DictReader(open(known, newline='', encoding='utf-8', errors='replace')):
            kn[r['sha256']] = r['path']
    rows = []; skipped = collections.Counter()
    for root in roots:
        for d, dirs, files in os.walk(root):
            for s in ('.git', '__pycache__'):
                if s in dirs:
                    dirs.remove(s)
                    skipped[s] += sum(len(f) for _, _, f in os.walk(os.path.join(d, s)))
            for f in files:
                p = os.path.join(d, f)
                if os.path.islink(p) or not os.path.isfile(p):
                    skipped['link/special'] += 1; continue
                h1 = hashlib.sha1(); h2 = hashlib.sha256(); head = b''
                with open(p, 'rb') as fh:
                    while True:
                        b = fh.read(1 << 20)
                        if not b: break
                        if not head: head = b[:16]
                        h1.update(b); h2.update(b)
                rows.append((p, os.path.getsize(p), h1.hexdigest(), h2.hexdigest(), kind_of(p, head)))
    rows.sort()
    with open(out, 'w', newline='', encoding='utf-8', errors='surrogateescape') as fh:
        w = csv.writer(fh); w.writerow(['path', 'size', 'sha1', 'sha256', 'kind']); w.writerows(rows)
    def top(p):
        for root in roots:
            if p.startswith(root):
                rel = os.path.relpath(p, root).split(os.sep)
                return os.path.basename(root.rstrip('/')) + '/' + '/'.join(rel[:3] if len(rel) > 3 else rel[:-1])
        return '?'
    per = collections.defaultdict(lambda: [0, 0]); kinds = collections.defaultdict(lambda: [0, 0, set()])
    for p, sz, s1, s2, k in rows:
        t = per[(top(p), 'other' if k.startswith('other') else k)]; t[0] += 1; t[1] += sz   # extensions can hold query strings
        t = kinds[k]; t[0] += 1; t[1] += sz; t[2].add(s2)
    if summ:
        with open(summ, 'w', newline='') as fh:
            w = csv.writer(fh); w.writerow(['folder', 'kind', 'files', 'bytes'])
            for (t, k), (n, b) in sorted(per.items()): w.writerow([t, k, n, b])
    print('%d files, %d B indexed -> %s; not indexed: %s' % (len(rows), sum(r[1] for r in rows), out, dict(skipped)))
    print('kind                files  distinct        bytes')
    for k, (n, b, s) in sorted(kinds.items(), key=lambda x: -x[1][1]):
        if n >= 3 or b > 1 << 20 or not k.startswith('other'):
            print('%-18s %6d %9d %12d' % (k, n, len(s), b))
    pes = {}
    for p, sz, s1, s2, k in rows:
        if k == 'pe': pes.setdefault(s2, (p, sz))
    kn_hit = [s for s in pes if s in kn]
    print('PE files: %d distinct; %d already in %s; %d not known' % (len(pes), len(kn_hit), known, len(pes) - len(kn_hit)))
    dup = collections.Counter(r[3] for r in rows)
    print('duplicate content: %d files are copies of another indexed file (%d B)' % (
        sum(c - 1 for c in dup.values()), sum(r[1] for r in rows) - sum({r[3]: r[1] for r in rows}.values())))

main()
