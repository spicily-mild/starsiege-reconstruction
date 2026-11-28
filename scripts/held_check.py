#!/usr/bin/env python3
r"""Held or new? Every file of a zip, a folder or one file against every sha256 this project has recorded.

usage: python3 -I scripts/held_check.py PATH... [--all] [--disk DIR]... [--not-table NAME]... [--csv OUT]      (repo root)
  PATH    a .zip (read in place: nothing is unpacked or run), a folder (walked) or one file
  --all   list every NEW file that is not a program too (default: the 15 largest per input, and the count of the rest)
  --disk  also compare with the files under DIR on disk (same size first, then sha256): finds a held file that is in no table
  --csv   one row per file: input, member, size, sha256, kind, held, where
  --not-table NAME  leave tables/NAME out of the known hashes (the table just written FROM this input would call it all held)
  A --disk folder never matches files under an input PATH (2026-11-28: --disk data held the input folder itself, so every
  member was HELD by itself; and the new tables/starsiege_complete_members.csv did the same through the tables). Both are
  printed as left out.

Why (2026-11-25): two wrong notes in one hour about one zip. "No game exe in it" was read from a listing cut at 12 programs;
"RemapArt.exe is new" from a look in two of the tables that hold hashes. So this tool
  (a) never cuts the list of programs: exe, dll and every file that starts with MZ, whatever its name;
  (b) reads EVERY tables/*.csv that has a sha256 column plus data/holdings_index.csv, and prints which it read;
  (c) prints what it does not show (the count behind every cut list, archives inside that it did not open) and what it cannot
      know: a file on disk that is in no table is NEW here unless --disk names its folder.
An absence claim ("no exe", "not held", "new to us") is written down only from this output (skill evidence-intake, step 0).

Gate (known truth: byte compares made by hand on 2026-11-25): SSPDEV26-29.zip has 17 programs; RemapArt.exe, Starsiege.exe,
Starsiege_4GB.exe and TexTable.exe are held, mem.dll (862,720 B) is new. Score: see the line "Measured" below.
Round 2 (2026-11-28, A-013, the owner: "You should have all the binaries"): Starsiege Complete (957 files) with --disk over all six
project roots and --not-table starsiege_complete_members.csv must give the hand count of that day (a walk of every root that skips
the extract): 893 HELD, 64 NEW, 16 of 17 programs HELD (mem.dll through inbox_extract/nested/018), Uninstall.exe NEW. Measured 2026-11-28: exactly that (893 / 64, 16 of 17, mem.dll HELD on disk, Uninstall.exe NEW).
Measured 2026-11-25, round 1: 17 of 17 programs listed, 4 of 4 held ones HELD, mem.dll NEW (6 s for 1.7 GB). It also showed three
programs the two-table look had called new (dinput.dll, dxwrapper.dll, sshashtextures.exe) as HELD through build_provenance.csv.
"""
import csv, glob, hashlib, os, sys, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROG_EXT = {'exe', 'dll', 'ovl', 'ocx', 'sys', 'vxd', 'scr', 'dlo', 'dle', 'drv', 'ax'}
ARCH_EXT = {'zip', '7z', 'rar', 'cab', 'iso', 'bin', 'cue', 'img', 'tar', 'gz', 'tgz', 'bz2', 'xz', 'z', 'lzh', 'arj'}


def known_hashes(skip=()):
    """{sha256: (table, path)} from every table with a sha256 column; the list of (table, count) read"""
    known, read = {}, []
    files = sorted(glob.glob(ROOT + '/tables/*.csv')) + [ROOT + '/data/holdings_index.csv']
    for f in files:
        if not os.path.exists(f) or os.path.basename(f) in skip:
            continue
        try:
            rd = csv.DictReader(open(f, newline='', encoding='utf-8', errors='replace'))
            cols = [c for c in (rd.fieldnames or []) if 'sha256' in c.lower()]
            if not cols:
                continue
            namecol = next((c for c in ('path', 'name', 'file', 'member', 'filename') if c in rd.fieldnames),
                           next((c for c in rd.fieldnames if 'sha' not in c.lower()), rd.fieldnames[0]))
            n = 0
            for r in rd:
                for c in cols:
                    h = (r.get(c) or '').strip().lower()
                    if len(h) == 64:
                        known.setdefault(h, (os.path.basename(f), r.get(namecol) or ''))
                        n += 1
            read.append((os.path.basename(f), n))
        except (OSError, csv.Error) as e:
            read.append((os.path.basename(f) + ' UNREADABLE ' + str(e)[:40], 0))
    return known, read


def sha_stream(fh):
    h = hashlib.sha256()
    head = b''
    while True:
        b = fh.read(1 << 20)
        if not b:
            break
        if not head:
            head = b[:2]
        h.update(b)
    return h.hexdigest(), head


def members(path):
    """yield (member name, size, sha256, first two bytes) for a zip, a folder or a file"""
    if os.path.isdir(path):
        for d, _, fs in sorted(os.walk(path)):
            for f in sorted(fs):
                p = os.path.join(d, f)
                if os.path.isfile(p) and not os.path.islink(p):
                    with open(p, 'rb') as fh:
                        s, head = sha_stream(fh)
                    yield os.path.relpath(p, path), os.path.getsize(p), s, head
    elif zipfile.is_zipfile(path):
        z = zipfile.ZipFile(path)
        for i in z.infolist():
            if i.is_dir():
                continue
            with z.open(i) as fh:
                s, head = sha_stream(fh)
            yield i.filename, i.file_size, s, head
    else:
        with open(path, 'rb') as fh:
            s, head = sha_stream(fh)
        yield os.path.basename(path), os.path.getsize(path), s, head


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return 1
    show_all = '--all' in argv
    disks, paths, out_csv, i, skip = [], [], None, 0, []
    while i < len(argv):
        a = argv[i]
        if a == '--disk':
            disks.append(argv[i + 1]); i += 1
        elif a == '--not-table':
            skip.append(argv[i + 1]); i += 1
        elif a == '--csv':
            out_csv = argv[i + 1]; i += 1
        elif a != '--all':
            paths.append(a)
        i += 1
    known, read = known_hashes(skip)
    if skip:
        print('tables left out (--not-table): ' + ', '.join(skip))
    inputs = [os.path.abspath(x) for x in paths]
    print('hashes known: %d from %d tables: %s' % (len(known), len(read), ', '.join('%s %d' % t for t in read)))
    by_size = {}
    for d in disks:
        n = 0
        for dd, ds, fs in os.walk(d):
            if any(os.path.abspath(dd) == x or os.path.abspath(dd).startswith(x + os.sep) for x in inputs):
                print('disk: %s: left out (an input): %s' % (d, dd)); ds[:] = []; continue
            for f in fs:
                p = os.path.join(dd, f)
                if os.path.isfile(p) and not os.path.islink(p):
                    by_size.setdefault(os.path.getsize(p), []).append(p); n += 1
        print('disk: %s, %d files (hashed only when a size matches)' % (d, n))
    if not disks:
        print('disk: not compared (a held file that is in no table shows as NEW; --disk DIR to compare)')
    disk_sha = {}

    def on_disk(size, sha):
        for p in by_size.get(size, ()):
            if p not in disk_sha:
                with open(p, 'rb') as fh:
                    disk_sha[p] = sha_stream(fh)[0]
            if disk_sha[p] == sha:
                return p
        return None

    rows = []
    for path in paths:
        files = []
        for name, size, sha, head in members(path):
            ext = name.rsplit('.', 1)[-1].lower() if '.' in name.rsplit('/', 1)[-1] else '-'
            kind = 'program' if (head == b'MZ' or ext in PROG_EXT) else ext
            where = known.get(sha)
            if where:
                held, w = 'HELD', '%s (%s)' % (where[1], where[0])
            else:
                p = on_disk(size, sha)
                held, w = ('HELD', p + ' (on disk, in no table)') if p else ('NEW', '')
            files.append((name, size, sha, kind, held, w))
            rows.append((path,) + files[-1])
        progs = [f for f in files if f[3] == 'program']
        other = [f for f in files if f[3] != 'program']
        print('== %s: %d files, %d B' % (path, len(files), sum(f[1] for f in files)))
        print('   programs: %d (held %d, new %d), ALL listed:' % (len(progs), sum(f[4] == 'HELD' for f in progs), sum(f[4] == 'NEW' for f in progs)))
        for name, size, sha, kind, held, w in sorted(progs, key=lambda f: f[0].lower()):
            print('   %-4s %10d  %s  %s%s' % (held, size, sha[:16], name, ('   = ' + w[-90:]) if w else ''))
        new = [f for f in other if f[4] == 'NEW']
        print('   other files: %d (held %d, new %d, %d B new)' % (len(other), len(other) - len(new), len(new), sum(f[1] for f in new)))
        ext = {}
        for f in new:
            e = ext.setdefault(f[3], [0, 0]); e[0] += 1; e[1] += f[1]
        if ext:
            print('   new by kind (all kinds): ' + ', '.join('%s %d/%d B' % (k, v[0], v[1]) for k, v in sorted(ext.items(), key=lambda kv: -kv[1][1])))
        shown = sorted(new, key=lambda f: -f[1])
        cut = shown if show_all else shown[:15]
        for name, size, sha, kind, held, w in cut:
            print('   NEW  %10d  %s  %s' % (size, sha[:16], name))
        if len(shown) > len(cut):
            print('   ... and %d more new files not shown (%d B; --all lists them)' % (len(shown) - len(cut), sum(f[1] for f in shown[len(cut):])))
        arch = [f for f in files if f[3] in ARCH_EXT]
        if arch:
            print('   archives inside, NOT opened: %d (%s%s): run this tool on each after a verified unpack' % (
                len(arch), ', '.join(f[0][-40:] for f in arch[:8]), ', ...' if len(arch) > 8 else ''))
    if out_csv:
        with open(out_csv, 'w', newline='') as f:
            w = csv.writer(f, lineterminator='\n')
            w.writerow(['input', 'member', 'size', 'sha256', 'kind', 'held', 'where'])
            w.writerows(rows)
        print('csv: %s, %d rows' % (out_csv, len(rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
