#!/usr/bin/env python3
"""Write your project's MANIFEST.csv for the exchange folder the right way, then check the drop. Standard library only.

Usage:  python3 -I exchange_manifest.py ROOT --me scripting|archive|reconstruction|lab
        python3 -I exchange_manifest.py ROOT --me scripting --add FILE --for reconstruction --what "one line saying what it is"
  ROOT   the exchange folder (C:\\starsiege_exchange, from WSL /mnt/c/starsiege_exchange)
You keep one small list, ROOT/from_<me>/DROP.csv, with the columns file, for, what (file relative to your folder, with /;
for = reconstruction, scripting, archive, lab or both). --add puts a row into it (or replaces the row of that file).
Without --add the tool reads DROP.csv, hashes every listed file from the disk, and writes MANIFEST.csv in one step (file, for,
bytes, sha256, what, changed), so nobody ever sees half a drop. Then it runs exchange_check.py (beside this file) for you: the
last line must be RESULT: OK. It writes only inside ROOT/from_<me>. A file in your folder that is not in DROP.csv is reported
and left out; a row whose file is missing stops the run.
"""
import sys, os, csv, hashlib, subprocess, time
OWN = ('MANIFEST.csv', 'REQUESTS.md', 'SEEN.csv', 'DROP.csv', 'README.md')
def sha(p):
    h = hashlib.sha256(); fd = os.open(p, os.O_RDONLY | getattr(os, 'O_BINARY', 0))
    try:
        try: os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)        # from the disk, not from memory (not available on Windows)
        except (AttributeError, OSError): pass
        while True:
            b = os.read(fd, 1 << 20)
            if not b: break
            h.update(b)
    finally: os.close(fd)
    return h.hexdigest()
def opt(a, name):
    if name in a: i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return v
def main():
    a = sys.argv[1:]; me = opt(a, '--me'); add = opt(a, '--add'); who = opt(a, '--for'); what = opt(a, '--what')
    if not me or len(a) != 1 or me not in ('reconstruction', 'scripting', 'archive', 'lab'): sys.exit(__doc__)
    d = os.path.join(a[0], 'from_' + me); dp = os.path.join(d, 'DROP.csv')
    if not os.path.isdir(d): sys.exit('no such folder: %s' % d)
    rows = []
    if os.path.exists(dp):
        with open(dp, newline='', encoding='utf-8') as fh: rows = [r for r in csv.DictReader(fh) if r.get('file')]
    if add:
        f = os.path.relpath(os.path.abspath(add), os.path.abspath(d)).replace('\\', '/') if os.path.isabs(add) or os.path.exists(add) else add.replace('\\', '/')
        if f.startswith('..'): sys.exit('%s is not inside %s' % (add, d))
        if not who or who not in ('reconstruction', 'scripting', 'archive', 'lab', 'both'): sys.exit('--add needs --for reconstruction|scripting|archive|lab|both and --what TEXT')
        if '/' not in f and f.lower() in {o.lower() for o in OWN}:
            sys.exit('REFUSED: %s has the name of a protocol file ignoring case (%s); the exchange folder is on the Windows drive, where case does not count' % (f, ', '.join(OWN)))
        clash = [r['file'] for r in rows if r['file'].lower() == f.lower() and r['file'] != f]
        if clash: sys.exit('REFUSED: %s differs from %s only in case: on the Windows drive they are one file' % (f, clash[0]))
        rows = [r for r in rows if r['file'] != f] + [{'file': f, 'for': who, 'what': what or ''}]
        with open(dp + '.tmp', 'w', newline='', encoding='utf-8') as fh:
            w = csv.DictWriter(fh, ['file', 'for', 'what'], lineterminator='\n', extrasaction='ignore'); w.writeheader(); w.writerows(rows)
        os.replace(dp + '.tmp', dp); print('DROP.csv: %d files listed' % len(rows)); return 0
    if not rows: sys.exit('nothing listed in %s (use --add)' % dp)
    seen_l = {}
    for r in rows:
        k = r['file'].lower()
        if ('/' not in k and k in {o.lower() for o in OWN}) or (k in seen_l and seen_l[k] != r['file']):
            sys.exit('REFUSED: %s clashes with %s ignoring case (the exchange folder is on the Windows drive); nothing written' % (r['file'], seen_l.get(k, 'a protocol file')))
        seen_l[k] = r['file']
    out = []
    for r in rows:
        p = os.path.join(d, r['file'])
        if not os.path.isfile(p): sys.exit('listed in DROP.csv but missing: %s (nothing written)' % r['file'])
        out.append([r['file'], r['for'], os.path.getsize(p), sha(p), r.get('what', ''), time.strftime('%Y-%m-%d', time.gmtime(os.path.getmtime(p)))])
    listed = {r['file'] for r in rows}
    for dd, _, fs in os.walk(d):
        for f in fs:
            rel = os.path.relpath(os.path.join(dd, f), d).replace('\\', '/')
            if rel not in listed and not (dd == d and f in OWN) and not f.endswith('.tmp'): print('not in DROP.csv, left out of the manifest: %s' % rel)
    mp = os.path.join(d, 'MANIFEST.csv')
    with open(mp + '.tmp', 'w', newline='', encoding='utf-8') as fh:
        w = csv.writer(fh, lineterminator='\n'); w.writerow(['file', 'for', 'bytes', 'sha256', 'what', 'changed']); w.writerows(out)
    os.replace(mp + '.tmp', mp); print('MANIFEST.csv: %d files' % len(out))
    chk = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'exchange_check.py')
    return subprocess.run([sys.executable, '-I', chk, a[0], '--me', me]).returncode if os.path.exists(chk) else 0
sys.exit(main())
