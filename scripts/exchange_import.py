#!/usr/bin/env python3
"""Take the other projects' drops (scripting, archive, lab) from the exchange folder into this repo's tables (skill `inbox-intake`, step 6).

Usage (repo root):  python3 -I scripts/exchange_import.py [ROOT] [--dry]
  ROOT   the exchange folder, default /mnt/c/starsiege_exchange          --dry   say what would be done, change nothing
It first runs scripts/exchange_check.py; a drop with errors is not imported. Then, by agreed file name (exchange_check.py --schemas):
  from_scripting  trace_names.csv          rows read in 1.004 whose address is new are appended to tables/code_analysis_names.csv as
                                           guesses, then scripts/retail_tables.py is rerun; the whole file is kept as
                                           tables/from_scripting_trace_names.csv
                  cs_command_reference.csv scripts/cs_reference_join.py -> tables/cs_command_reference_retail.csv
                  command_calls.csv, callbacks.csv, docs_checked.csv, mission_objects.csv, console_vars.csv -> tables/from_scripting_<name>
  from_lab        ingame_results.csv, callback_order.csv, engine_facts.csv -> tables/from_lab_<name> (FINDINGS.md, LAB_REPORT_*.md, RUNS.md: read in place)
  ONE SOURCE PER TABLE (2026-11-22): a table made by game runs (RUN_TABLES) is taken from the lab, which makes the runs, whenever the
  lab publishes that name; the scripting project's copy of the same name is then not imported (it said "skipped"). Until the lab
  publishes a name (command_sweep.csv, var_defaults*.csv, message_checks.csv, ted_bare_names.csv on 2026-11-22) the scripting copy
  is taken; when the lab's copy arrives, the old tables/from_scripting_<name> moves to tables/superseded/ (readers of a run table
  (make_brief.py, cs_reference_join.py) take the lab's copy if there is one). Owner, 2026-11-22: "One writer per run table" (README rule 12). Reason: ingame_results.csv arrived from both with 403 of 404 rows equal, and the two copies had drifted (request R-023).
  from_archive    manifest.csv             tables/build_provenance.csv (our identified builds and holdings found in it by sha256)
                  picks.csv + picks/       files copied to data/inbox_picks/from_archive/ (from_lab: .../from_lab/) after a sha256 check (never run);
                                           identify them with pe_triage.py (skill `evidence-intake`)
Everything taken in is evidence with a confidence, not truth. Afterwards: exchange_check.py --me reconstruction --mark, answer the
open requests, rerun export_for_agents.py.
"""
import sys, os, csv, hashlib, shutil, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__))
def rd(p): return list(csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')))
def ragged(p):
    """line numbers of rows whose field count differs from the header's (table_lint.py would fail on the copy, and with it check_state)"""
    r = list(csv.reader(open(p, newline='', encoding='utf-8', errors='replace')))
    return [i + 1 for i, row in enumerate(r[1:], 1) if row and len(row) != len(r[0])] if r else []
def take(p, dst, did, dry):
    """copy one agreed table, unless it has ragged rows: then report it (ask the owner of the drop to fix it) and keep the old copy"""
    bad = ragged(p)
    if bad:
        did.append('NOT IMPORTED %s: %d rows with a field count other than the header\'s (lines %s); old copy kept, ask its owner to fix it'
                   % ('/'.join(p.replace(os.sep, '/').split('/')[-2:]), len(bad), ', '.join(map(str, bad[:6])))); return
    did.append('%s: %d rows -> %s' % (os.path.basename(p), len(rd(p)), dst))
    if not dry: open(dst, 'wb').write(open(p, 'rb').read().replace(b'\r\n', b'\n'))
def find(d, name):
    for dd, _, fs in os.walk(d):
        if name in fs: return os.path.join(dd, name)
def sha(p):
    h = hashlib.sha256(); fd = os.open(p, os.O_RDONLY)          # from the disk, not the page cache (this PC flips bits)
    try:
        try: os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)
        except (AttributeError, OSError): pass
        for b in iter(lambda: os.read(fd, 1 << 20), b''): h.update(b)
    finally: os.close(fd)
    return h.hexdigest()
def copy_checked(src, dst, want):
    for _ in range(3):
        shutil.copy2(src, dst + '.part')
        if sha(dst + '.part') == want: os.replace(dst + '.part', dst); os.chmod(dst, 0o444); return True
        os.chmod(dst + '.part', 0o600); os.remove(dst + '.part')
    return False
def main():
    a = [x for x in sys.argv[1:] if x != '--dry']; dry = '--dry' in sys.argv
    root = a[0] if a else '/mnt/c/starsiege_exchange'
    r = subprocess.run([sys.executable, '-I', HERE + '/exchange_check.py', root, '--me', 'reconstruction'], capture_output=True, text=True)
    print(r.stdout.rstrip())
    if r.returncode: sys.exit('a drop is being published (WAIT): nothing imported, run it again in a minute' if r.returncode == 2 else 'the exchange folder has errors: nothing imported')
    S, A = os.path.join(root, 'from_scripting'), os.path.join(root, 'from_archive'); did = []
    L = os.path.join(root, 'from_lab')     # the test lab (owner, 2026-11-21; request L-001)
    g = subprocess.run(['git', 'status', '--porcelain', '--', 'tables'], capture_output=True, text=True).stdout.strip()
    if g and not dry: sys.exit('tables/ has uncommitted changes; commit or stash them first, the import rewrites tables:\n' + g)
    p = find(S, 'trace_names.csv')
    if p:
        t = rd(p); have = {x['addr'].lower() for x in rd('tables/code_analysis_names.csv')}
        new = [x for x in t if x['exe_version'].strip().startswith('1.004') and x['addr'].lower() not in have]
        did.append('trace_names.csv: %d rows, %d new 1.004 names' % (len(t), len(new)))
        if not dry:
            shutil.copy2(p, 'tables/from_scripting_trace_names.csv')
            if new:
                raw = open('tables/code_analysis_names.csv', 'rb').read(); eol = '\r\n' if b'\r\n' in raw[:2000] else '\n'
                with open('tables/code_analysis_names.csv', 'a', newline='', encoding='utf-8') as fh:
                    w = csv.writer(fh, lineterminator=eol)
                    for x in new: w.writerow([x['addr'], x['name'], x['confidence'], x['class'], x['evidence'] + ' [from the scripting project via the exchange folder; a guess, 1.004 address]'])
                subprocess.run([sys.executable, '-I', HERE + '/retail_tables.py'], stdout=subprocess.DEVNULL)
    p = find(S, 'cs_command_reference.csv')
    if p:
        did.append('cs_command_reference.csv: joined to retail')
        if not dry: subprocess.run([sys.executable, '-I', HERE + '/cs_reference_join.py', p], stdout=subprocess.DEVNULL)
    RUN_TABLES = ('ingame_results.csv', 'command_sweep.csv', 'var_defaults.csv', 'var_defaults_client.csv', 'message_checks.csv',
                  'ted_bare_names.csv', 'callback_order.csv', 'engine_facts.csv')   # made by game runs: the lab's (R-016..R-022; lab since 2026-11-21)
    lab_has = {n for n in RUN_TABLES if os.path.isdir(L) and find(L, n)}
    for n in ('command_calls.csv', 'callbacks.csv', 'docs_checked.csv', 'mission_objects.csv', 'console_vars.csv') + RUN_TABLES:
        p = find(S, n)
        if p and n in lab_has: did.append('%s from the scripting project: skipped, the lab publishes it (one source per table)' % n)
        elif p: take(p, 'tables/from_scripting_' + n, did, dry)
    for n in RUN_TABLES:                                               # the lab's .md reports are read in place
        p = find(L, n) if n in lab_has else None
        if p: take(p, 'tables/from_lab_' + n, did, dry)
        old = 'tables/from_scripting_' + n                             # owner, 2026-11-22: one writer per run table (README rule 12)
        if p and os.path.exists(old):
            did.append('%s: superseded by the lab\'s copy -> tables/superseded/' % old)
            if not dry: os.makedirs('tables/superseded', exist_ok=True); os.replace(old, 'tables/superseded/' + os.path.basename(old))
    p = find(A, 'capture_manifest.csv') or find(A, 'manifest.csv')     # find() compares names exactly, so the root MANIFEST.csv is never taken
    if p:
        ms = collections.defaultdict(list)
        for x in rd(p): ms[x['sha256']].append(x)
        out = set()
        for tb, pc in (('tables/evidence_builds.csv', 'path'), ('tables/evidence_inbox.csv', 'path'), ('tables/holdings.csv', 'name')):
            if not os.path.exists(tb): continue
            for x in rd(tb):
                for m in ms.get(x['sha256'], []):
                    u = m['source_url']; out.add((x['sha256'], x[pc], x['size'], u.split('/')[2] if '://' in u else 'owner-contributed', m['date_utc'][:10]))
        did.append('manifest.csv: %d entries, %d of our files found in it -> tables/build_provenance.csv' % (sum(len(v) for v in ms.values()), len({o[0] for o in out})))
        if not dry:
            with open('tables/build_provenance.csv', 'w', newline='') as fh:
                w = csv.writer(fh, lineterminator='\n'); w.writerow(['sha256', 'our_path', 'size', 'source_host', 'date_fetched_utc']); w.writerows(sorted(out))
    p = find(A, 'build_candidates.csv')
    if p:
        hs = {x['sha256'] for x in rd('tables/holdings.csv')} | {x['sha256'] for x in rd('tables/evidence_builds.csv')}
        rows = rd(p); new = [x for x in rows if x['sha256'] not in hs]
        did.append('build_candidates.csv: %d rows, %d not held here -> tables/from_archive_build_candidates.csv (ask for those as picks)' % (len(rows), len(new)))
        if not dry: open('tables/from_archive_build_candidates.csv', 'wb').write(open(p, 'rb').read().replace(b'\r\n', b'\n'))
    for SRC, who in ((A, 'from_archive'), (L, 'from_lab')):     # picks from the archive, and from the lab (R-024, 2026-11-21)
     p = find(SRC, 'picks.csv') if os.path.isdir(SRC) else None
     if p:
         dst = 'data/inbox_picks/' + who; n = bad = 0; badl = []
         for x in rd(p):
             f = os.path.join(os.path.dirname(p), x['file'].replace('\\', '/'))
             if not os.path.isfile(f): f = os.path.join(SRC, 'picks', os.path.basename(x['file']))
             if not os.path.isfile(f) or sha(f) != x['sha256'].lower(): bad += 1; badl.append(x['file'] + (' (wrong sha256)' if os.path.isfile(f) else ' (missing)')); continue
             n += 1; t = os.path.join(dst, os.path.basename(f))
             if os.path.exists(t):                      # never overwrite a pick: same content = already here, other content = keep both
                 if sha(t) == x['sha256'].lower(): continue
                 b, e = os.path.splitext(t); t = '%s.%s%s' % (b, x['sha256'][:8].lower(), e)
             if not dry and not os.path.exists(t):
                 os.makedirs(dst, exist_ok=True)
                 if not copy_checked(f, t, x['sha256'].lower()): n -= 1; bad += 1; print('COPY WRONG THREE TIMES, not kept: %s' % f)
         did.append(who + ' picks.csv: %d files -> %s, %d missing or with a wrong sha256 (not copied)' % (n, dst, bad))
         did.extend('    not copied: ' + b for b in badl)
    print('--- import%s: %s' % (' (dry run)' if dry else '', 'nothing to import' if not did else ''))
    for d in did: print('  ' + d)
main()
