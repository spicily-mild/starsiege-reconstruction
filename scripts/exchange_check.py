#!/usr/bin/env python3
"""Check the shared exchange folder and show what is new for one project. Standard library only; runs on Windows and Linux.

Usage:  python3 -I exchange_check.py ROOT --me reconstruction|scripting|archive|lab [--mark] [--all] [--schemas]
  ROOT       the exchange folder (C:\\starsiege_exchange, from WSL /mnt/c/starsiege_exchange)
  --me       which project is asking; decides what counts as "for you" and where SEEN.csv is kept
  --mark     after reading the new files, record them in ROOT/from_<me>/SEEN.csv (the others see that you read their drop)
  --schemas  print the agreed file names and columns, then stop
Run it at the start of a session (what is new, which requests are open for you) and after writing your own drop (is it valid).
It checks, for each from_* folder: MANIFEST.csv has the columns file, for, bytes, sha256, what; every listed file exists with that
size and sha256; no unlisted files; agreed file names have their agreed columns; REQUESTS.md is a table with an id per row; no
line that looks like C/C++ source (Tribes source and the reconstruction's C++ never go here); how many lines look like a phone
number (owner's rule: none are published; the publisher's own support numbers in the official readmes are known and fine).
ERROR lines make the exit code 1. A drop is written files first, MANIFEST.csv last, so a reader never sees half a drop as valid.
"""
import sys, os, csv, hashlib, re, time
PROJECTS = ('reconstruction', 'scripting', 'archive', 'lab')     # lab: from_lab/, ids L-001.. (owner, 2026-11-21; requests L-001, S-005)
SCHEMAS = {  # (from, file name): (required columns, what it is)
 ('scripting', 'trace_names.csv'): (['addr', 'exe_version', 'name', 'confidence', 'class', 'evidence'], 'one row per function read in the exe; addr as 0x..., exe_version like 1.004 or 1.000'),
 ('scripting', 'cs_command_reference.csv'): (['name', 'registered_by', 'min_args', 'max_args'], 'the command reference (its other columns as they are)'),
 ('scripting', 'command_calls.csv'): (['command', 'file', 'line', 'argc', 'args'], 'at least one real call per command from the stock scripts; args = the argument text as written'),
 ('scripting', 'callbacks.csv'): (['name', 'file', 'line', 'args'], 'every callback function the stock scripts define'),
 ('scripting', 'ingame_results.csv'): (['statement', 'command', 'result', 'exe_version', 'date'], 'test-map results; result = confirmed, refuted or unclear'),
 ('scripting', 'mission_objects.csv'): (['class', 'field', 'value_example', 'file', 'line'], 'object classes created in the stock .mis files with every field name set on them (from mis_tree.py); one row per class and field'),
 ('scripting', 'console_vars.csv'): (['name', 'file', 'line', 'value_example', 'set_or_read'], 'every $variable the stock scripts set or read; set_or_read = set, read or both'),
 ('archive', 'build_candidates.csv'): (['local_path', 'sha256', 'bytes', 'what', 'source_url'], 'exes and installers that may be Starsiege or Tribes builds not in holdings.csv (other languages, OEM, pre-release, Tribes 1.0-1.11); the files themselves follow as picks on request'),
 ('scripting', 'docs_checked.csv'): (['document', 'sha256', 'claim', 'verdict', 'evidence'], 'community documents checked; sha256 of the document as the archive holds it'),
 ('archive', 'capture_manifest.csv'): (['date_utc', 'source_url', 'local_path', 'bytes', 'sha256'], 'the capture manifest, whole (renamed from manifest.csv, request A-001: on the Windows drive manifest.csv and MANIFEST.csv are one file)'),
 ('archive', 'manifest.csv'): (['date_utc', 'source_url', 'local_path', 'bytes', 'sha256'], 'old name of capture_manifest.csv; allowed only below the folder root, e.g. tables/manifest.csv'),
 ('archive', 'picks.csv'): (['file', 'sha256', 'bytes', 'source_url', 'request_id', 'purpose'], 'files copied into picks/ for another project; purpose = requested, identify or offered'),
 ('archive', 'catalog_scripts.csv'): (['local_path', 'sha256', 'bytes', 'kind', 'title', 'author'], 'the community script, map and document collection the scripting project reads'),
 ('reconstruction', 'holdings.csv'): (['name', 'size', 'sha256', 'kind'], 'every archive, image, build and patch file the reconstruction holds'),
 ('reconstruction', 'evidence_builds.csv'): (['path', 'size', 'sha256', 'tool', 'proto'], 'identification of exes and dlls'),
}
SRC = re.compile(r'^\s*#\s*include\b|^\s*(class|struct)\s+\w+\s*:\s*(public|private)|\b(recon|tribes)/[\w/]+\.(cpp|h|asm)\b', re.I)
PHONE = re.compile(r'(?<![\w./-])(?:\+?\d{1,2}[ .-])?\(?\d{3}\)?[ .-]\d{3}[ .-]\d{4}(?![\w-])')
OWN = ('MANIFEST.csv', 'REQUESTS.md', 'SEEN.csv', 'README.md', 'DROP.csv')
TEXT = ('.csv', '.md', '.txt', '.tsv', '.htm', '.html', '.cs')
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()
def rows(p):
    with open(p, newline='', encoding='utf-8', errors='replace') as f: return list(csv.DictReader(f))
def header(p):
    with open(p, newline='', encoding='utf-8', errors='replace') as f: return next(csv.reader(f), [])
def main():
    a = sys.argv[1:]
    if '--schemas' in a:
        for (who, f), (cols, what) in sorted(SCHEMAS.items()): print('from_%s/**/%s\n    columns: %s\n    %s' % (who, f, ', '.join(cols), what))
        return 0
    if '--me' not in a or len(a) < 3: sys.exit(__doc__)
    me = a[a.index('--me') + 1]; mark = '--mark' in a; root = [x for i, x in enumerate(a) if not x.startswith('--') and a[i - 1] != '--me'][0]
    if me not in PROJECTS: sys.exit('--me must be one of %s' % (PROJECTS,))
    err = 0; new = []; reqs = []
    seen_p = os.path.join(root, 'from_' + me, 'SEEN.csv'); seen = {}
    if os.path.exists(seen_p): seen = {(r['from'], r['file']): r['sha256'] for r in rows(seen_p)}
    for who in PROJECTS:
        d = os.path.join(root, 'from_' + who); mp = os.path.join(d, 'MANIFEST.csv')
        if not os.path.isdir(d): print('ERROR from_%s: folder missing' % who); err += 1; continue
        if not os.path.exists(mp):
            n = sum(len(f) for _, _, f in os.walk(d)); print('from_%-15s no drop yet%s' % (who, '' if not n else ' (ERROR: %d files but no MANIFEST.csv)' % n)); err += bool(n); continue
        need = ['file', 'for', 'bytes', 'sha256', 'what']; h = header(mp)
        if [c for c in need if c not in h]: print('ERROR from_%s/MANIFEST.csv: columns missing: %s' % (who, [c for c in need if c not in h])); err += 1; continue
        m = rows(mp); listed = set(); bad = 0; phones = 0; src = 0
        for r in m:
            f = r['file'].replace('\\', '/'); listed.add(f); p = None
            for cand in (os.path.join(d, f), os.path.join(d, r['for'], f)):      # the reconstruction's drop sorts files under <for>/
                if os.path.isfile(cand): p = cand; break
            if not p: print('ERROR from_%s: listed but missing: %s' % (who, f)); bad += 1; continue
            s = sha(p)
            if s != r['sha256'].lower() or str(os.path.getsize(p)) != r['bytes'].strip():
                print('ERROR from_%s: size or sha256 differs from the manifest: %s' % (who, f)); bad += 1; continue
            sc = SCHEMAS.get((who, os.path.basename(f)))
            if sc:
                miss = [c for c in sc[0] if c not in header(p)]
                if miss: print('ERROR from_%s/%s: agreed columns missing: %s' % (who, f, miss)); bad += 1
            if p.lower().endswith(TEXT):
                with open(p, encoding='utf-8', errors='replace') as fh:
                    for l in fh:
                        if SRC.search(l): src += 1
                        if PHONE.search(l): phones += 1
            if who != me and r['for'].strip().lower() in (me, 'both', 'all') and seen.get((who, f)) != s:
                new.append((who, f, s, 'CHANGED' if (who, f) in seen else 'NEW', r['what'], os.path.relpath(p, root).replace('\\', '/')))
        low = {}                                    # the exchange folder is on the Windows drive: names that differ only in case are ONE file
        for r in m:
            f = r['file'].replace('\\', '/'); k = f.lower()
            if k in low and low[k] != f: print('ERROR from_%s: %s and %s differ only in case: on the Windows drive they are one file' % (who, low[k], f)); bad += 1
            low[k] = f
            if '/' not in f and f.lower() in {o.lower() for o in OWN}: print('ERROR from_%s: %s has the name of a protocol file (ignoring case): it would be overwritten' % (who, f)); bad += 1
        unl = []
        for dd, _, fs in os.walk(d):
            for f in fs:
                rel = os.path.relpath(os.path.join(dd, f), d).replace('\\', '/')
                if f in OWN and dd == d: continue
                if rel not in listed and rel.split('/', 1)[-1] not in listed: unl.append(rel)
        if src: print('ERROR from_%s: %d lines look like C/C++ source or a private path' % (who, src)); bad += 1
        print('from_%-15s %4d files listed, %d problems, %d unlisted%s, %d phone-like lines' % (who, len(m), bad, len(unl), (' (' + ', '.join(unl[:3]) + ')') if unl else '', phones))
        err += bad
        rp = os.path.join(d, 'REQUESTS.md')
        if os.path.exists(rp):
            for l in open(rp, encoding='utf-8', errors='replace'):
                c = [x.strip() for x in l.strip().strip('|').split('|')]
                if len(c) >= 5 and re.match(r'^[A-Z]-\d+$', c[0]): reqs.append((who, c))
    print('--- new or changed for %s: %d' % (me, len(new)))
    cap = len(new) if '--all' in a else 12
    for who, f, s, k, what, rel in new[:cap]: print('  %-7s %s  (%s)' % (k, rel, what[:60]))
    if len(new) > cap: print('  ... %d more (--all shows them; they are listed in the MANIFEST.csv files)' % (len(new) - cap))
    mine = [(w, c) for w, c in reqs if c[2].lower() in (me, 'both', 'all') and not c[4].lower().startswith(('done', 'closed', 'withdrawn'))]
    print('--- open requests to %s: %d' % (me, len(mine)))
    for w, c in mine: print('  %s (%s, from %s): %s' % (c[0], c[1], w, c[3][:110]))
    if mark and new:
        os.makedirs(os.path.dirname(seen_p), exist_ok=True)
        for who, f, s, k, what, rel in new: seen[(who, f)] = s
        old = {(r['from'], r['file']): r.get('date_read', '') for r in rows(seen_p)} if os.path.exists(seen_p) else {}
        today = time.strftime('%Y-%m-%d', time.gmtime()); changed = {(w, f) for w, f, *_ in new}
        with open(seen_p + '.tmp', 'w', newline='', encoding='utf-8') as fh:
            w = csv.writer(fh, lineterminator='\n'); w.writerow(['from', 'file', 'sha256', 'date_read'])
            for (who, f), s in sorted(seen.items()): w.writerow([who, f, s, today if (who, f) in changed else old.get((who, f), today)])
        os.replace(seen_p + '.tmp', seen_p)
        print('marked %d files as read in %s' % (len(new), seen_p))
    print('RESULT: %s' % ('OK' if not err else '%d ERRORS' % err))
    return 1 if err else 0
sys.exit(main())
