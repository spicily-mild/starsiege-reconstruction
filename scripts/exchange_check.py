#!/usr/bin/env python3
"""Check the shared exchange folder and show what is new for one project. Standard library only; runs on Windows and Linux.

Usage:  python3 -I exchange_check.py ROOT --me reconstruction|scripting|archive|lab [--mark] [--all] [--quick|--full] [--schemas]
        python3 -I exchange_check.py ROOT --find WORD     (look before you ask or build: every drop file and request naming WORD)
  ROOT       the exchange folder (C:\\starsiege_exchange, from WSL /mnt/c/starsiege_exchange)
  --me       which project is asking; decides what counts as "for you" and where SEEN.csv is kept
  --mark     after reading the new files, record them in ROOT/from_<me>/SEEN.csv (the others see that you read their drop)
  --full     hash every file again (run it after a publish, or when a copy is in doubt). Without it (L-015, 2026-11-25), a file
             whose size and modification time (ns) are those of the last run is taken from a hash cache on this machine
             (%LOCALAPPDATA% or ~/.cache: starsiege_exchange_check/hashes_<me>.csv, never in the exchange) with its sha256 and its
             counts of source-like and phone-like lines; a changed or new file is hashed and scanned as before.
  --quick    (L-015) also trust each drop whose MANIFEST.csv has the size and time of the last run that found no problem there:
             its files are not even looked at one by one (a stat on /mnt/c costs about 3 ms), only listed against one walk of the
             folder. A drop is written files first, MANIFEST.csv last, so a publish always changes the manifest; what --quick
             cannot see is a file changed or damaged afterwards without a new manifest: that is what --full is for.
             The line "your drop, not yet marked read" names, per project, your files for it whose current sha256 is not in its
             SEEN.csv (2026-11-25): who has fallen behind on what you sent; a note to them, or a line in your next note, helps.
  --schemas  print the agreed file names and columns, then stop
  --find W   list the files (MANIFEST.csv: file, what), the text files of every drop that hold W inside (.md, .txt, .csv: one
             line per file with the count and the first line) and the requests (any project's REQUESTS.md) that name W, then stop;
             run it before asking for something or building a tool: it may already be in the exchange (2026-11-21: the lab asked
             for a .veh writer on the day it had been dropped for the scripting project)
(2026-11-28) An include line counts as source only with < or " after it: Starsiege keymap scripts have comments "# include generic game actions" (110 lines in the
unpacked installers); a C/C++ include always has one of the two.
(2026-11-28, the archive's answer of 06:40 UTC and the scripting project's note (5)) The cache keeps the scan rules' tag (a hash of SRC,
PHONE and TEXT) on each row: counts made under other rules are made again from the file (its sha256 is kept), so a rule change no
longer leaves an old count behind until --full. Scored: the 110 stale include lines of the unpacked drop (see the test in the log).
(2026-11-28, WAIT) A file that differs from its manifest, is NEWER than that MANIFEST.csv and was written less than 15 minutes ago is a
publish caught half way (files first, the manifest last: the reader sees the new file beside the old manifest), not damage: it is
printed as a WAIT line, RESULT says WAIT and the exit code is 2 (nothing is imported; run the check again in a minute). The same file
older than 15 minutes, or not newer than its manifest (damage, a flipped bit), is an ERROR as before. Every ERROR and WAIT line is also
appended, with the time, to problems_<me>.log beside the hash cache, so a caller that shows only the last line loses nothing.
Why: on 2026-11-28 23:53:10 UTC a check printed `RESULT: 4 ERRORS` and the next one, 48 s later, `OK`; only the last line had been
kept. The lab's run had ended 23:52:34 and its commit is of 23:53:44: its four run tables were rewritten, its manifest not yet.
Gate (scripts/probes/exchange_check_race.py, a scratch exchange folder): see the score line there.
Run it at the start of a session (what is new, which requests are open for you) and after writing your own drop (is it valid).
It checks, for each from_* folder: MANIFEST.csv has the columns file, for, bytes, sha256, what; every listed file exists with that
size and sha256; no unlisted files; agreed file names have their agreed columns; REQUESTS.md is a table with an id per row; no
line that looks like C/C++ source (Tribes source and the reconstruction's C++ never go here); how many lines look like a phone
number (owner's rule: none are published; the publisher's own support numbers in the official readmes are known and fine).
(2026-11-29, RE-READ; the archive's idea of 2026-11-25, this PC flips bits) A file whose hash or size differs from its manifest is read
from disk twice more before WAIT or ERROR: both fresh hashes equal to the manifest = a NOTE and the cache row is rewritten; two reads
that disagree = an ERROR 'unstable read'. Scored on a test exchange (one file): a planted wrong cache row gave the NOTE, no ERROR, and
a clean next run; a changed file still gave the ERROR. Cost: two extra hashes only for a differing file.
ERROR lines make the exit code 1. A drop is written files first, MANIFEST.csv last, so a reader never sees half a drop as valid.
Against doubled work (2026-11-22; never an ERROR, the owner decides): a TWICE line names a .csv that two projects publish under one
name with at least half of the smaller copy's lines the same (one table, two writers: a reader imports one of them and the copies
drift apart). Owner, 2026-11-22: "One writer per run table": the tables made by game runs (RUN_TABLES) are published by the lab
only (README rule 12); a NOTE line names a run table that another project still publishes alone. Requests to you that you answered in your own REQUESTS.md (a line starting "Answered:" or "Noted:" with the id in
**bold**) are counted apart from the open ones until the asker closes them; a row whose status starts with answered or note is not
open. "your open requests" lists what you still wait for, by addressee.
Checked 2026-11-22 against the live folder: TWICE found the one known doubled table (ingame_results.csv, lab and scripting, 403
lines the same) and none of the 2 same-named tables that differ (picks.csv); the 3 requests listed as open for the reconstruction
(A-002, L-001, L-004) were all answered ones; --find veh named the builder that request L-002 had asked for again.
--find reads inside the dropped text files since 2026-11-22 (twenty-fifth session; before, only names and the manifest's "what"
were searched, so an answer or a tool named inside a document was not found): checked on three words that stand only inside a
file (SWHID: the archive's answers.md; MIS_BUILD: no file, the request L-007 only; taskkill: the lab's FINDINGS.md and RUNS.md).
Round 2, the same day: those three words were all in other projects' drops; a word inside a file of the reconstruction's own
drop was not found, because its files lie under <for>/ (the manifest says docs/X.md, the file is both/docs/X.md). Fixed and
checked on parse_mission (the exported TOOL_INDEX.md) and "frozen copies" (EXCHANGE_NOTES.md); the lines print the real path.
L-015 (2026-11-25, the hash cache, one stat per file, --quick): scored on the live folder (5,821 files, --me lab, from WSL): the
default, --quick and --full print the same lines; 109 s before, 18 s default, 8-10 s --quick, 81 s --full (first cached run about
120 s: it fills the cache). A planted change in a test folder: a new time is caught by the default and by --quick; size and time
kept: --full only (the stated limit).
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
 ('lab', 'ingame_results.csv'): (['statement', 'command', 'result', 'exe_version', 'date'], 'one row per statement seen in the game; result = confirmed, refuted or unclear'),
 ('lab', 'engine_facts.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'category'], 'the findings about the engine, by category'),
 ('lab', 'callback_order.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'step', 'callback', 'args', 'order'], 'the order of script callbacks in a run'),
 ('lab', 'command_sweep.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'name', 'answer', 'console_text', 'mode'], 'every command called once with no arguments; answer = unknown, usage, ran, crash, hung or not called'),
 ('lab', 'ted_bare_names.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'name', 'answer', 'console_text', 'mode'], 'as command_sweep.csv, for the bare Ted names'),
 ('lab', 'var_defaults.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'name', 'value', 'when'], 'start-up values of the script variables on a dedicated server'),
 ('lab', 'var_defaults_client.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'name', 'value', 'when'], 'the same on a client'),
 ('lab', 'message_checks.csv'): (['statement', 'command', 'result', 'exe_version', 'date', 'case', 'console_text'], 'console messages that tie a function to behaviour'),
 ('archive', 'wanted.csv'): (['id', 'name', 'name_regex', 'content_regex', 'status', 'notes', 'asked_by'], 'the one wanted list of the four projects (request A-004): lost files; status = lost, partly recovered or recovered; asked_by = the request id an item stands for'),
 ('archive', 'groups.csv'): (['id', 'name', 'kind', 'aliases', 'tags', 'era', 'sites', 'leads', 'status', 'source'], 'the register of people, squads and groups (request A-004); cite an entry by its id'),
 ('reconstruction', 'holdings.csv'): (['name', 'size', 'sha256', 'kind'], 'every archive, image, build and patch file the reconstruction holds'),
 ('reconstruction', 'evidence_builds.csv'): (['path', 'size', 'sha256', 'tool', 'proto'], 'identification of exes and dlls'),
}
SRC = re.compile(r'^\s*#\s*include\s*[<"]|^\s*(class|struct)\s+\w+\s*:\s*(public|private)|\b(recon|tribes)/[\w/]+\.(cpp|h|asm)\b', re.I)
PHONE = re.compile(r'(?<![\w./-])(?:\+?\d{1,2}[ .-])?\(?\d{3}\)?[ .-]\d{3}[ .-]\d{4}(?![\w-])')
OWN = ('MANIFEST.csv', 'REQUESTS.md', 'SEEN.csv', 'README.md', 'DROP.csv')
RUN_TABLES = ('ingame_results.csv', 'engine_facts.csv', 'callback_order.csv', 'command_sweep.csv', 'ted_bare_names.csv', 'var_defaults.csv',
              'var_defaults_client.csv', 'message_checks.csv')   # made by game runs: published by the lab only (owner, 2026-11-22; README rule 12)
TEXT = ('.csv', '.md', '.txt', '.tsv', '.htm', '.html', '.cs')
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()
def cache_path(me):                 # L-015: kept on this machine, never in the exchange (it is no drop file)
    base = os.environ.get('LOCALAPPDATA') if os.name == 'nt' else (os.environ.get('XDG_CACHE_HOME') or os.path.join(os.path.expanduser('~'), '.cache'))
    return os.path.join(base or os.path.expanduser('~'), 'starsiege_exchange_check', 'hashes_%s.csv' % me)
def rule_tag():                      # 2026-11-28: the scan rules the cached src/phones counts were made under (A-answer 06:40, scripting (5))
    return hashlib.sha256(('%s\n%s\n%s' % (SRC.pattern, PHONE.pattern, TEXT)).encode()).hexdigest()[:16]
def load_cache(p):
    """{path: (bytes, mtime_ns, sha256, src, phones)}; counts made under other scan rules come back as None (file rescanned, not rehashed)."""
    c = {}
    try:
        for r in rows(p):
            ok = r.get('rules') == rule_tag()
            c[r['path']] = (int(r['bytes']), int(r['mtime_ns']), r['sha256'], int(r['src']) if ok else None, int(r['phones']) if ok else None)
    except (OSError, KeyError, ValueError): return {}
    return c
def scan(p):
    fsrc = fph = 0
    if p.lower().endswith(TEXT):
        with open(p, encoding='utf-8', errors='replace') as fh:
            for l in fh:
                if SRC.search(l): fsrc += 1
                if PHONE.search(l): fph += 1
    return fsrc, fph
def save_cache(p, c):
    try:
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p + '.tmp', 'w', newline='', encoding='utf-8') as fh:
            w = csv.writer(fh, lineterminator='\n'); w.writerow(['path', 'bytes', 'mtime_ns', 'sha256', 'src', 'phones', 'rules']); t = rule_tag()
            for k, v in sorted(c.items()): w.writerow([k] + list(v) + [t])
        os.replace(p + '.tmp', p)
    except OSError as e: print('NOTE  hash cache not written (%s): the next run hashes everything again' % e)
def rows(p):
    with open(p, newline='', encoding='utf-8', errors='replace') as f: return list(csv.DictReader(f))
def header(p):
    with open(p, newline='', encoding='utf-8', errors='replace') as f: return next(csv.reader(f), [])
FRESH = 900      # seconds: a differing file newer than its manifest and younger than this is a publish in progress (WAIT), older is an ERROR
class Keep:      # passes everything through and keeps the ERROR and WAIT lines for problems_<me>.log
    def __init__(self, out): self.out = out; self.part = ''; self.lines = []
    def write(self, t):
        self.out.write(t); self.part += t
        while '\n' in self.part:
            l, self.part = self.part.split('\n', 1)
            if 'ERROR' in l or l.startswith('WAIT'): self.lines.append(l)
    def flush(self): self.out.flush()
def main():
    keep = Keep(sys.stdout); sys.stdout = keep
    try: return check(keep)
    finally: sys.stdout = keep.out
def check(keep):
    a = sys.argv[1:]
    if '--schemas' in a:
        for (who, f), (cols, what) in sorted(SCHEMAS.items()): print('from_%s/**/%s\n    columns: %s\n    %s' % (who, f, ', '.join(cols), what))
        return 0
    if '--find' in a and len(a) >= 3: return find([x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] not in ('--me', '--find'))][0], a[a.index('--find') + 1])
    if '--me' not in a or len(a) < 3: sys.exit(__doc__)
    me = a[a.index('--me') + 1]; mark = '--mark' in a; root = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] != '--me')][0]
    if me not in PROJECTS: sys.exit('--me must be one of %s' % (PROJECTS,))
    err = 0; new = []; reqs = []; pub = {}; wait = []; now = time.time()
    full = '--full' in a; quick = '--quick' in a and not full; cache_p = cache_path(me); cache = {} if full else load_cache(cache_p); hashed = cached = rescanned = 0; used = set(); mine_files = []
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
        have = set()                                # one walk, no stat per name: a stat on /mnt/c costs about 3 ms (L-015)
        for dd, _, fs in os.walk(d):
            for f in fs: have.add(os.path.relpath(os.path.join(dd, f), d).replace('\\', '/'))
        mst = os.stat(mp); mk = 'MANIFEST/from_' + who; used.add(mk); mc = cache.get(mk)
        trust = quick and mc is not None and mc[0] == mst.st_size and mc[1] == mst.st_mtime_ns and mc[3] == 0   # mc[3] None (other rules): not trusted
        for r in m:
            f = r['file'].replace('\\', '/'); listed.add(f); p = None
            for rel in (f, r['for'].strip() + '/' + f):      # the reconstruction's drop sorts files under <for>/
                if rel in have: p = os.path.join(d, rel); break
            if not p: print('ERROR from_%s: listed but missing: %s' % (who, f)); bad += 1; continue
            ck = os.path.relpath(p, root).replace('\\', '/'); c = cache.get(ck); used.add(ck)
            if c and (trust or (not full and (lambda st: (st.st_size, st.st_mtime_ns))(os.stat(p)) == c[:2])):
                s, fsrc, fph = c[2], c[3], c[4]; cached += 1; size = c[0]
                if fsrc is None: fsrc, fph = scan(p); rescanned += 1; cache[ck] = c[:3] + (fsrc, fph)   # rules changed since: counts again, sha kept
            else:
                st = os.stat(p); size = st.st_size
                s = sha(p); fsrc, fph = scan(p); hashed += 1
                cache[ck] = (st.st_size, st.st_mtime_ns, s, fsrc, fph)
            src += fsrc; phones += fph
            if s != r['sha256'].lower() or str(size) != r['bytes'].strip():
                # 2026-11-29 (cheap item, the archive's idea of 2026-11-25; this PC flips bits): read the file again from disk, twice,
                # before any WAIT or ERROR. Both fresh hashes equal to the manifest = the cached or first hash was wrong: rewrite the row.
                st2 = os.stat(p); s1 = sha(p); s2 = sha(p); hashed += 2
                if s1 == s2 == r['sha256'].lower() and str(st2.st_size) == r['bytes'].strip():
                    print('NOTE  from_%s: %s hash (%s) differed from the manifest; two fresh reads agree with it: cache row rewritten (a bad cache row or a read error)' % (who, 'the cached' if c and s == c[2] else 'the first', f))
                    s, size = s1, st2.st_size; cache[ck] = (st2.st_size, st2.st_mtime_ns, s1, fsrc, fph)
                elif s1 != s2:
                    print('ERROR from_%s: two reads of %s gave two hashes (unstable read: a flipped bit? read again)' % (who, f)); bad += 1; continue
                else:
                    s, size = s1, st2.st_size; cache[ck] = (st2.st_size, st2.st_mtime_ns, s1, fsrc, fph)
            if s != r['sha256'].lower() or str(size) != r['bytes'].strip():
                fm = os.stat(p).st_mtime_ns
                if fm > mst.st_mtime_ns and now - fm / 1e9 < FRESH:      # written after the manifest, minutes ago: the publish is not finished
                    print('WAIT  from_%s: newer than its MANIFEST.csv, written %d s ago (a publish in progress): %s' % (who, max(0, now - fm / 1e9), f)); wait.append(who); continue
                print('ERROR from_%s: size or sha256 differs from the manifest: %s%s' % (who, f, ' (newer than the manifest by %d s: changed after the publish)' % ((fm - mst.st_mtime_ns) / 1e9) if fm > mst.st_mtime_ns else '')); bad += 1; continue
            if f.lower().endswith('.csv'): pub.setdefault(os.path.basename(f).lower(), []).append((who, p))
            sc = SCHEMAS.get((who, os.path.basename(f)))
            if sc:
                miss = [c for c in sc[0] if c not in header(p)]
                if miss: print('ERROR from_%s/%s: agreed columns missing: %s' % (who, f, miss)); bad += 1
            if who != me and r['for'].strip().lower() in (me, 'both', 'all') and seen.get((who, f)) != s:
                new.append((who, f, s, 'CHANGED' if (who, f) in seen else 'NEW', r['what'], os.path.relpath(p, root).replace('\\', '/')))
            if who == me: mine_files.append((r['for'].strip().lower(), f, s))
        low = {}                                    # the exchange folder is on the Windows drive: names that differ only in case are ONE file
        for r in m:
            f = r['file'].replace('\\', '/'); k = f.lower()
            if k in low and low[k] != f: print('ERROR from_%s: %s and %s differ only in case: on the Windows drive they are one file' % (who, low[k], f)); bad += 1
            low[k] = f
            if '/' not in f and f.lower() in {o.lower() for o in OWN}: print('ERROR from_%s: %s has the name of a protocol file (ignoring case): it would be overwritten' % (who, f)); bad += 1
        unl = sorted(rel for rel in have if not ('/' not in rel and rel in OWN) and rel not in listed and rel.split('/', 1)[-1] not in listed)
        if src: print('ERROR from_%s: %d lines look like C/C++ source or a private path' % (who, src)); bad += 1
        print('from_%-15s %4d files listed, %d problems, %d unlisted%s, %d phone-like lines' % (who, len(m), bad, len(unl), (' (' + ', '.join(unl[:3]) + ')') if unl else '', phones))
        err += bad; cache[mk] = (mst.st_size, mst.st_mtime_ns, '', bad + len(unl) + wait.count(who), 0)
        rp = os.path.join(d, 'REQUESTS.md')
        if os.path.exists(rp):
            for l in open(rp, encoding='utf-8', errors='replace'):
                c = [x.strip() for x in l.strip().strip('|').split('|')]
                if len(c) >= 5 and re.match(r'^[A-Z]-\d+$', c[0]): reqs.append((who, c))
    print('--- new or changed for %s: %d' % (me, len(new)))
    if len(new) > 12 and '--all' not in a:        # 2026-11-23: by folder, smallest first: 140 run files hid six documents and pushed a request off the screen
        g = {}
        for who, f, s, k, what, rel in new: g.setdefault('/'.join(rel.split('/')[:-1][:3]), []).append((k, rel.split('/')[-1]))
        for d, fs in sorted(g.items(), key=lambda x: (len(x[1]), x[0])):
            nn = sum(1 for k, _ in fs if k == 'NEW')
            print('  %-34s %3d new %3d changed: %s' % (d + '/', nn, len(fs) - nn, ', '.join(n for _, n in fs[:4]) + (', ...' if len(fs) > 4 else '')))
        print('  (--all lists every file with its description)')
    else:
        for who, f, s, k, what, rel in new: print('  %-7s %s  (%s)' % (k, rel, what[:60]))
    for name, ws in sorted(pub.items()):          # one table, two writers (doubled work): same name, mostly the same lines
        for i in range(len(ws)):
            for j in range(i + 1, len(ws)):
                if ws[i][0] == ws[j][0]: continue
                la, lb = (set(open(q, encoding='utf-8', errors='replace').read().splitlines()[1:]) for q in (ws[i][1], ws[j][1]))
                if min(len(la), len(lb)) >= 2 and 2 * len(la & lb) >= min(len(la), len(lb)):
                    print('TWICE %s: from_%s (%d lines) and from_%s (%d lines), %d lines the same: one table, two writers%s' % (name, ws[i][0], len(la), ws[j][0], len(lb), len(la & lb),
                          '' if name not in RUN_TABLES else '; a run table is the lab\'s (README rule 12): the other copy is to go'))
    for name, ws in sorted(pub.items()):          # a run table that the lab does not publish yet (owner, 2026-11-22: one writer per run table)
        if name in RUN_TABLES and not any(w == 'lab' for w, _ in ws): print('NOTE  %s: a run table, published by from_%s only; README rule 12 makes it the lab\'s' % (name, ', from_'.join(sorted({w for w, _ in ws}))))
    CLOSED = ('done', 'closed', 'withdrawn', 'answered', 'note')
    ans = set(); own = os.path.join(root, 'from_' + me, 'REQUESTS.md')
    if os.path.exists(own):
        for l in open(own, encoding='utf-8', errors='replace'):
            if re.match(r'\s*(Answered|Noted)\b', l): ans.update(re.findall(r'\*\*([A-Z]-\d+)\*\*', l))
    forme = [(w, c) for w, c in reqs if w != me and c[2].lower() in (me, 'both', 'all') and not c[4].lower().startswith(CLOSED)]
    mine = [(w, c) for w, c in forme if c[0] not in ans]; waits = [c[0] for w, c in forme if c[0] in ans]
    print('--- open requests to %s: %d' % (me, len(mine)))
    for w, c in mine: print('  %s (%s, from %s): %s' % (c[0], c[1], w, c[3][:110]))
    if waits: print('--- answered by you, not yet closed by the asker: %d (%s)' % (len(waits), ', '.join(waits)))
    out = {}
    for w, c in reqs:
        if w == me and not c[4].lower().startswith(CLOSED): out.setdefault(c[2].lower(), []).append(c[0] + (' (standing)' if 'standing' in c[4].lower() else ' (partly)' if c[4].lower().startswith('partly') else ''))
    print('--- your open requests: %d%s' % (sum(map(len, out.values())), ''.join(' | to %s: %s' % (k, ', '.join(v)) for k, v in sorted(out.items()))))
    behind = []                                   # owner, 2026-11-25: "pass that information so the other projects don't fall behind"
    for o in PROJECTS:
        if o == me: continue
        sp = os.path.join(root, 'from_' + o, 'SEEN.csv')
        theirs = {(r['from'], r['file']): r['sha256'] for r in rows(sp)} if os.path.exists(sp) else {}
        un = [f for fr, f, s in mine_files if fr in (o, 'both', 'all') and theirs.get((me, f)) != s]
        if un: behind.append('%s %d (%s%s)' % (o, len(un), ', '.join(os.path.basename(f) for f in un[:3]), ', ...' if len(un) > 3 else ''))
    print('--- your drop, not yet marked read: %s' % ('; '.join(behind) if behind else 'none (every project has read all you sent it)'))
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
    save_cache(cache_p, {k: v for k, v in cache.items() if k in used})
    print('hashed %d files, %d taken from the cache (%s)%s%s' % (hashed, cached, cache_p, ', %d of them scanned again: the scan rules changed' % rescanned if rescanned else '', '' if full else '; --full hashes every byte again' + ('; --quick trusted the unchanged manifests' if quick else '')))
    log = os.path.join(os.path.dirname(cache_p), 'problems_%s.log' % me)
    if keep.lines:
        try:
            with open(log, 'a', encoding='utf-8') as fh: fh.write('== %s UTC  %s\n%s\n' % (time.strftime('%Y-%m-%d %H:%M:%S', time.gmtime(now)), ' '.join(a), '\n'.join(keep.lines)))
        except OSError as e: log = 'NOT kept: %s' % e
    kept = ' (the lines: %s)' % log if keep.lines else ''
    if err: print('RESULT: %d ERRORS%s%s' % (err, ', and %d files of a publish in progress' % len(wait) if wait else '', kept))
    elif wait: print('RESULT: WAIT: %d files newer than their manifest in %s (a publish in progress; run the check again in a minute, nothing is imported meanwhile)%s' % (len(wait), ', '.join('from_' + w for w in sorted(set(wait))), kept))
    else: print('RESULT: OK')
    return 1 if err else 2 if wait else 0
TEXT_EXT = ('.md', '.txt', '.csv'); FIND_MAX = 8 << 20
def find(root, word):
    w = word.lower(); n = 0
    for who in PROJECTS:
        d = os.path.join(root, 'from_' + who); mp = os.path.join(d, 'MANIFEST.csv')
        if os.path.exists(mp):
            for r in rows(mp):
                f = r.get('file', ''); named = w in (f + ' ' + r.get('what', '')).lower()
                fp = next((c for c in (os.path.join(d, f), os.path.join(d, r.get('for', ''), f)) if os.path.isfile(c)), '')   # the reconstruction's drop sorts files under <for>/
                shown = os.path.relpath(fp, root).replace(os.sep, '/') if fp else 'from_%s/%s' % (who, f)
                if named: n += 1; print('file     %s (for %s): %s' % (shown, r.get('for', ''), r.get('what', '')[:120]))
                # also inside the text files of a drop: one line per file (how many lines, the first one)
                if named or not fp or not f.lower().endswith(TEXT_EXT) or os.path.getsize(fp) > FIND_MAX: continue
                hits = [(i + 1, l.strip()) for i, l in enumerate(open(fp, encoding='utf-8', errors='replace')) if w in l.lower()]
                if hits: n += 1; print('inside   %s: %d line%s, first at line %d: %s' % (shown, len(hits), '' if len(hits) == 1 else 's', hits[0][0], hits[0][1][:110]))
        rp = os.path.join(d, 'REQUESTS.md')
        if os.path.exists(rp):
            for l in open(rp, encoding='utf-8', errors='replace'):
                c = [x.strip() for x in l.strip().strip('|').split('|')]
                if len(c) >= 5 and re.match(r'^[A-Z]-\d+$', c[0]) and w in l.lower(): n += 1; print('request  %s (%s, %s -> %s, %s): %s' % (c[0], c[1], who, c[2], c[4][:20], c[3][:120]))
    print('%d lines name "%s"%s' % (n, word, '' if n else ': not in the exchange; ask its owner (COLLABORATION.md section 1) before building it'))
    return 0
sys.exit(main())
