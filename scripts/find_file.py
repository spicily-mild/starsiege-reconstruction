#!/usr/bin/env python3
"""Find a file by name in every place on this machine the four projects hold files (read only), and say where it looked.

usage: python3 -I scripts/find_file.py PATTERN... [--hash]      (repo root; PATTERN is a shell glob, any case: '*ihi_hell*')
  --hash   print the first 16 hex digits of each hit's sha256 (same digits = the same file held twice)

Why (owner, 2026-11-25): "All 4 projects are on the same machine and you should have unhindered access to all files held by each
project. Again." I had written "IHI_HELL.mis itself isn't on this machine" after searching only our data/ and the exchange; it lay in
the archive project's `archive/_contributed/sspw/multiplayer/` and in the inbox. A name search is never only our own folders: this
walks all the roots below (it only reads; the other projects' folders are never written) and prints each root with its hit count,
so a "not found" names what was searched. A root that is missing is printed as MISSING, not skipped silently.
Gate (2026-11-25): '*ihi_hell*' finds the 4 files `find` finds by hand (archive project .mis/.cs, inbox .mis/.cs), the two .mis
with the same sha256.
An absence by content (is this file held under another name?) is `scripts/held_check.py`'s job, not this tool's.
"""
import fnmatch, hashlib, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..'))
ROOTS = [
    ('reconstruction', REPO),
    ('scripting', '/home/olli/claude/starsiege-scripting'),
    ('archive', '/home/olli/claude/starsiege-preservation'),
    ('lab', '/home/olli/claude/starsiege-lab'),
    ('inbox', '/mnt/c/starsiege_inbox'),
    ('exchange', '/mnt/c/starsiege_exchange'),
    ('backup', '/mnt/c/starsiege_backup'),
]
SKIP_DIRS = {'.git', '__pycache__', '.venv', 'node_modules'}


def sha16(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()[:16]


def main(argv):
    want_hash = '--hash' in argv
    pats = [a.lower() for a in argv if not a.startswith('--')]
    if not pats:
        print(__doc__); return 2
    total = 0
    summary = []
    for label, root in ROOTS:
        if not os.path.isdir(root):
            summary.append('%s MISSING (%s)' % (label, root)); continue
        n = 0
        for dp, dns, fns in os.walk(root, onerror=lambda e: print('UNREADABLE', e.filename)):
            dns[:] = [d for d in dns if d not in SKIP_DIRS]
            for fn in fns:
                if any(fnmatch.fnmatch(fn.lower(), p) for p in pats):
                    p = os.path.join(dp, fn)
                    try:
                        size = os.path.getsize(p)
                        extra = ' ' + sha16(p) if want_hash else ''
                    except OSError as e:
                        size, extra = -1, ' ERROR ' + str(e)
                    print('%-14s %10d%s  %s' % (label, size, extra, p))
                    n += 1
        total += n
        summary.append('%s %d' % (label, n))
    print('%d hits; searched: %s' % (total, ', '.join(summary)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
