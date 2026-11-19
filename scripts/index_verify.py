#!/usr/bin/env python3
"""Re-read every file of a hash index twice from the disk and compare with the recorded sha256: finds a wrong index entry, a file
that changed, and a machine that reads the same file differently twice (memory or storage fault).

Usage:  python3 -I scripts/index_verify.py INDEX.csv [--fix] [--only SUBSTRING] [--min-mb N] [--root DIR]
  INDEX.csv  an index written by inbox_index.py (columns path, size, sha256, ...), or any CSV with a sha256 column and a path
             column named path, local_path, name or file (e.g. the archive project's data/manifest.csv)
  --root     folder the paths in the index are relative to (default: the current folder)
  --fix      rewrite the index entry when two fresh reads agree with each other and not with the index (the old line is printed)
  --min-mb   only files of at least N MB (bit errors are found in the large ones first)
Between the two reads the file's pages are dropped from the page cache (posix_fadvise DONTNEED), so the second read comes from the
disk again and not from memory. Per file: OK; INDEX WRONG (reads agree, index differs: the index was written from a bad read, or the
file changed: look at its date); UNSTABLE (the two reads differ: a third read is made and all three are printed).
Found on 2026-11-19: a 567 MB copy with one flipped bit and two index entries from bad reads (docs/THREE_PROJECTS.md §10).
Any UNSTABLE line, or INDEX WRONG on a file whose date is old, means: stop trusting copies made on this machine until the
hardware is tested. Exit code 1 if anything is not OK.
"""
import sys, os, csv, hashlib, time
def sha(p):
    h = hashlib.sha256(); fd = os.open(p, os.O_RDONLY)
    try:
        try: os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)      # read from the disk, not from the page cache
        except (AttributeError, OSError): pass
        while True:
            b = os.read(fd, 1 << 20)
            if not b: break
            h.update(b)
    finally: os.close(fd)
    return h.hexdigest()
def _need(a, i, name):
    if i + 1 >= len(a) or a[i + 1].startswith('--'): sys.exit('%s needs a value (was the end of the command lost when it was pasted?)' % name)

def main():
    a = sys.argv[1:]; fix = '--fix' in a; only = None; minmb = 0; root = ''
    if '--root' in a: i = a.index('--root'); _need(a, i, '--root'); root = a[i + 1]; del a[i:i + 2]
    if '--only' in a: i = a.index('--only'); _need(a, i, '--only'); only = a[i + 1]; del a[i:i + 2]
    if '--min-mb' in a: i = a.index('--min-mb'); _need(a, i, '--min-mb'); minmb = float(a[i + 1]); del a[i:i + 2]
    a = [x for x in a if x != '--fix']
    if len(a) != 1: sys.exit(__doc__)
    with open(a[0], newline='', encoding='utf-8', errors='surrogateescape') as fh: rows = list(csv.DictReader(fh))
    cols = list(rows[0].keys()); n = collections_counter(); nbytes = 0; t0 = time.time(); changed = False
    pc = next((c for c in ('path', 'local_path', 'name', 'file') if c in cols), None); zc = next((c for c in ('size', 'bytes') if c in cols), None)
    if not pc or 'sha256' not in cols: sys.exit('the index needs a sha256 column and one of: path, local_path, name, file')
    done = set()
    for r in rows:
        p = os.path.join(root, r[pc]) if root else r[pc]
        if p in done: continue
        done.add(p)
        if only and only not in p: continue
        if zc and (r[zc] or '0').isdigit() and int(r[zc]) < minmb * 2**20: continue
        if not os.path.isfile(p): n['gone'] += 1; print('GONE         %s' % p); continue
        h1 = sha(p); h2 = sha(p); nbytes += 2 * os.path.getsize(p)
        if h1 == h2 == r['sha256']: n['ok'] += 1; continue
        mt = time.strftime('%Y-%m-%d %H:%M', time.localtime(os.path.getmtime(p)))
        if h1 == h2:
            n['index_wrong'] += 1; print('INDEX WRONG  %s (file dated %s): index %s, two reads %s' % (p, mt, r['sha256'][:16], h1[:16]))
            if fix:
                r['sha256'] = h1; changed = True
                if 'sha1' in r: r['sha1'] = ''          # no longer known; the sha256 is what every tool compares
        else:
            h3 = sha(p); n['unstable'] += 1
            print('UNSTABLE     %s: index %s, reads %s %s %s' % (p, r['sha256'][:16], h1[:16], h2[:16], h3[:16]))
    if changed:
        with open(a[0] + '.tmp', 'w', newline='', encoding='utf-8', errors='surrogateescape') as fh:
            w = csv.DictWriter(fh, cols); w.writeheader(); w.writerows(rows)
        os.replace(a[0] + '.tmp', a[0])
    print('%s: %d files read twice (%.1f GB read, %.0f s): ok %d, index wrong %d%s, unstable %d, gone %d' % (
        a[0], n['ok'] + n['index_wrong'] + n['unstable'], nbytes / 2**30, time.time() - t0, n['ok'], n['index_wrong'], ' (fixed)' if changed else '', n['unstable'], n['gone']))
    return 1 if n['index_wrong'] or n['unstable'] or n['gone'] else 0
def collections_counter():
    import collections; return collections.Counter()
sys.exit(main())
