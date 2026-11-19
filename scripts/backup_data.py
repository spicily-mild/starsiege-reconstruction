#!/usr/bin/env python3
"""Copy the irreplaceable git-ignored inputs to a backup folder and verify every copy by sha256. Copy only: it never deletes and
never overwrites anything, in the source or in the backup.

Usage (repo root):  python3 -I scripts/backup_data.py DEST [--only SUBSTRING] [--verify-only]
  DEST           a folder on another disk (the owner names it). Files land in DEST/reconstruction_data/<path under data/>.
  --only         copy just the files whose path contains SUBSTRING (for a test or one folder)
  --verify-only  copy nothing; re-hash what is in DEST and report
What is backed up: every file listed in data/holdings_index.csv (data/archive, iso, cd_images, builds, patches; rebuild the index
with inbox_index.py after adding files) and everything under data/inbox_picks. The git history is backed up separately by
tools/backup_repos.sh; data/extract, data/inbox_extract and work/ can be rebuilt and are not copied.
Every copy is read back from the disk (not from memory) before it counts, and tried up to three times; run the whole command a
second time on another day as well: it then re-reads every file in DEST. First check the index itself: scripts/index_verify.py.
A file that already exists in DEST with another content is NOT replaced: it is reported as DIFFERENT (then find out which side
changed before doing anything). Exit code 1 when any file is missing or different after the run.
"""
import sys, os, csv, hashlib, shutil
def sha(p):
    """sha256 of the file as it is on the disk: its pages are dropped from the page cache first (a copy checked from memory once
    passed and was wrong on disk by one bit, 2026-11-19)."""
    h = hashlib.sha256(); fd = os.open(p, os.O_RDONLY)
    try:
        try: os.fsync(fd)
        except OSError: pass
        try: os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)
        except (AttributeError, OSError): pass
        while True:
            b = os.read(fd, 1 << 20)
            if not b: break
            h.update(b)
    finally: os.close(fd)
    return h.hexdigest()
def copy_checked(p, t, s):
    """copy p to t and keep it only if the copy, read back from the disk, has sha256 s; up to three tries."""
    for _ in range(3):
        shutil.copy2(p, t + '.part')
        if sha(t + '.part') == s: os.replace(t + '.part', t); return True
        os.remove(t + '.part')
    return False
def _need(a, i, name):
    if i + 1 >= len(a) or a[i + 1].startswith('--'): sys.exit('%s needs a value (was the end of the command lost when it was pasted?)' % name)

def main():
    a = sys.argv[1:]; only = None; verify = '--verify-only' in a
    if '--only' in a: i = a.index('--only'); _need(a, i, '--only'); only = a[i + 1]; del a[i:i + 2]
    a = [x for x in a if x != '--verify-only']
    if len(a) != 1: sys.exit(__doc__)
    dest = os.path.join(a[0], 'reconstruction_data')
    here = os.path.realpath('.'); d0 = os.path.realpath(a[0])
    if d0 == here or d0.startswith(here + os.sep): sys.exit('DEST is this repo or inside it: that is not a backup')
    want = {}
    for r in csv.DictReader(open('data/holdings_index.csv', newline='', encoding='utf-8', errors='surrogateescape')): want[r['path']] = r['sha256']
    for d, _, fs in os.walk('data/inbox_picks'):
        for f in fs: want.setdefault(os.path.join(d, f), None)
    if only: want = {p: s for p, s in want.items() if only in p}
    n = dict(copied=0, present=0, missing=0, different=0, source_gone=0); nbytes = 0
    for p, s in sorted(want.items()):
        t = os.path.join(dest, os.path.relpath(p, 'data'))
        if not os.path.isfile(p): n['source_gone'] += 1; print('SOURCE GONE  %s' % p); continue
        if s is None: s = sha(p)
        if not os.path.exists(t):
            if verify: n['missing'] += 1; print('MISSING      %s' % t); continue
            os.makedirs(os.path.dirname(t), exist_ok=True)
            if not copy_checked(p, t, s): n['different'] += 1; print('COPY DIFFERS FROM THE INDEX three times (not kept)  %s' % p); continue
            n['copied'] += 1; nbytes += os.path.getsize(t); continue
        if sha(t) == s: n['present'] += 1
        else: n['different'] += 1; print('DIFFERENT    %s (the backup copy was left as it is)' % t)
    print('%d files wanted: copied %d (%.1f MB), already there and equal %d, missing %d, different %d, source gone %d -> %s' % (
        len(want), n['copied'], nbytes / 2**20, n['present'], n['missing'], n['different'], n['source_gone'], dest))
    return 1 if n['missing'] or n['different'] or n['source_gone'] else 0
sys.exit(main())
