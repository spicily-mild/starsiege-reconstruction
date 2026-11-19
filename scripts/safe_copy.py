#!/usr/bin/env python3
"""Copy a file or a folder so that nothing can be lost: never overwrites, never deletes, and every copy is read back from the disk
and compared by sha256 before it counts. Standard library only; Windows and Linux.

Usage:  python3 -I safe_copy.py SRC DEST [--exclude NAME]... [--verify-only]
  SRC            a file or a folder (a folder is copied as DEST/<its name>/...)
  DEST           an existing or new folder
  --exclude      a file or folder name to skip anywhere in the tree (e.g. .venv, __pycache__); may be given several times
  --verify-only  copy nothing: hash both sides again and report (run this on another day, or after a restart)
Why: on 2026-11-19 this machine wrote a 567 MB copy with one flipped bit, and the check made right after writing passed because it
read the data back from memory. This tool drops the file from the page cache before reading (Linux; on Windows that is not
possible, so there the --verify-only run after a restart is the real check). A source file is hashed twice; if the two reads
differ the file is reported as UNSTABLE and not copied. Up to three tries per file.
Reports per run: copied, already there and equal, DIFFERENT (a file of that name exists in DEST with other content: it is left
alone; find out which side is right before doing anything), UNSTABLE, MISSING (verify-only). Exit code 1 unless all is well.
Symbolic links are skipped and counted.
"""
import sys, os, hashlib, shutil
def sha(p):
    h = hashlib.sha256(); fd = os.open(p, os.O_RDONLY | getattr(os, 'O_BINARY', 0))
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
def _need(a, i, name):
    if i + 1 >= len(a) or a[i + 1].startswith('--'): sys.exit('%s needs a value (was the end of the command lost when it was pasted?)' % name)

def main():
    a = sys.argv[1:]; ex = set(); verify = '--verify-only' in a
    while '--exclude' in a: i = a.index('--exclude'); _need(a, i, '--exclude'); ex.add(a[i + 1]); del a[i:i + 2]
    a = [x for x in a if x != '--verify-only']
    if len(a) != 2: sys.exit(__doc__)
    src, dest = os.path.abspath(a[0]), os.path.abspath(a[1])
    if not os.path.exists(src): sys.exit('no such source: %s' % src)
    if os.path.isdir(src) and (dest == src or dest.startswith(src + os.sep)): sys.exit('DEST is inside SRC')
    pairs = []; links = 0
    if os.path.isfile(src): pairs.append((src, os.path.join(dest, os.path.basename(src))))
    else:
        base = os.path.join(dest, os.path.basename(src.rstrip(os.sep)))
        for d, ds, fs in os.walk(src):
            ds[:] = sorted(x for x in ds if x not in ex)
            for f in sorted(fs):
                if f in ex: continue
                p = os.path.join(d, f)
                if os.path.islink(p): links += 1; continue
                pairs.append((p, os.path.join(base, os.path.relpath(p, src))))
    n = dict(copied=0, equal=0, different=0, unstable=0, missing=0); nb = 0
    for p, t in pairs:
        s = sha(p)
        if sha(p) != s: n['unstable'] += 1; print('UNSTABLE   %s (two reads of the source differ: hardware; not copied)' % p); continue
        if os.path.exists(t):
            if sha(t) == s: n['equal'] += 1
            else: n['different'] += 1; print('DIFFERENT  %s (left as it is)' % t)
            continue
        if verify: n['missing'] += 1; print('MISSING    %s' % t); continue
        os.makedirs(os.path.dirname(t), exist_ok=True); ok = False
        for _ in range(3):
            shutil.copy2(p, t + '.part')
            if sha(t + '.part') == s: os.replace(t + '.part', t); ok = True; break
            os.chmod(t + '.part', 0o600); os.remove(t + '.part')
        if ok: n['copied'] += 1; nb += os.path.getsize(t)
        else: n['different'] += 1; print('COPY WRONG THREE TIMES, not kept: %s' % p)
    print('%d files: copied %d (%.1f MB), already there and equal %d, different %d, unstable %d, missing %d, links skipped %d -> %s' % (
        len(pairs), n['copied'], nb / 2**20, n['equal'], n['different'], n['unstable'], n['missing'], links, dest))
    return 1 if n['different'] or n['unstable'] or n['missing'] else 0
sys.exit(main())
