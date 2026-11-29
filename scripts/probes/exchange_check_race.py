#!/usr/bin/env python3
"""Gate of exchange_check.py's WAIT case: a publish caught half way is not an ERROR, damage still is. Standard library only.

usage: python3 -I scripts/probes/exchange_check_race.py [--keep]        (repo root; about 2 s; writes only a temporary folder, removed
       at the end unless --keep)
Builds a small exchange folder (four drops, a manifest each) in a temporary folder, with its own cache folder (XDG_CACHE_HOME), and
runs scripts/exchange_check.py on seven states of it. Case 7 also runs the checker as committed BEFORE the change
(`git show a7618f3:scripts/exchange_check.py`) on the same state, to show that this state is what printed `RESULT: 4 ERRORS` on
2026-11-28 23:53:10 UTC (the lab's four run tables rewritten, its MANIFEST.csv not yet; 48 s later the check said OK).
Score (2026-11-28): round 1, 2 of 9: the scratch folder was faulty (two test files had the names of tables with agreed columns, so
every state had two ERRORS of its own); round 2, with neutral names, 9 of 9 expectations met (the line this tool prints last).
Use again: after any change to the checker's error rules, and as the model for a scratch exchange folder in another test.
"""
import csv, hashlib, os, shutil, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CHECK = os.path.join(HERE, 'scripts', 'exchange_check.py')
WHO = ('reconstruction', 'scripting', 'archive', 'lab')
LAB = ('FINDINGS.md', 'RUNS.md', 'run_table_a.txt', 'run_table_b.txt')      # four files for the four tables the lab rewrites after every run
                                                                            # (not the real .csv names: those have agreed columns, round 1 of this test)


def sha(b): return hashlib.sha256(b).hexdigest()


def build(root, manifest_age=3600):
    """four valid drops; every file and manifest is `manifest_age` seconds old (files a second older than their manifest)"""
    t = time.time() - manifest_age
    for w in WHO:
        d = os.path.join(root, 'from_' + w); os.makedirs(d)
        names = LAB if w == 'lab' else ('note_%s.md' % w,)
        out = []
        for n in names:
            b = ('first text of %s\n' % n).encode()
            with open(os.path.join(d, n), 'wb') as fh: fh.write(b)
            os.utime(os.path.join(d, n), (t - 1, t - 1))
            out.append([n, 'both', len(b), sha(b), 'a test file'])
        mp = os.path.join(d, 'MANIFEST.csv')
        with open(mp, 'w', newline='', encoding='utf-8') as fh:
            w_ = csv.writer(fh, lineterminator='\n'); w_.writerow(['file', 'for', 'bytes', 'sha256', 'what']); w_.writerows(out)
        os.utime(mp, (t, t))


def rewrite(root, who, name, age, text=b'second text, after a run\n'):
    p = os.path.join(root, 'from_' + who, name)
    with open(p, 'wb') as fh: fh.write(text)
    t = time.time() - age; os.utime(p, (t, t))


def republish(root, who):
    """the manifest written last, as a publish does"""
    d = os.path.join(root, 'from_' + who); out = []
    for n in sorted(os.listdir(d)):
        if n == 'MANIFEST.csv': continue
        b = open(os.path.join(d, n), 'rb').read(); out.append([n, 'both', len(b), sha(b), 'a test file'])
    with open(os.path.join(d, 'MANIFEST.csv'), 'w', newline='', encoding='utf-8') as fh:
        w_ = csv.writer(fh, lineterminator='\n'); w_.writerow(['file', 'for', 'bytes', 'sha256', 'what']); w_.writerows(out)


def run(root, cache, script=CHECK):
    env = dict(os.environ, XDG_CACHE_HOME=cache)
    r = subprocess.run([sys.executable, '-I', script, root, '--me', 'reconstruction'], capture_output=True, text=True, env=env)
    last = [l for l in r.stdout.splitlines() if l.startswith('RESULT')][-1:]
    return r.returncode, (last[0] if last else '(no RESULT line) ' + r.stderr[-200:]), r.stdout


def main():
    top = tempfile.mkdtemp(prefix='xcheck_race_'); ok = n = 0
    def case(name, want_code, want_words, got, also=True):
        nonlocal ok, n
        n += 1; good = got[0] == want_code and all(w in got[1] for w in want_words) and also; ok += good
        print('%-4s %-62s exit %d  %s' % ('ok' if good else 'FAIL', name, got[0], got[1][:150]))
    def fresh(i):
        root = os.path.join(top, 'x%d' % i); cache = os.path.join(top, 'cache%d' % i); os.makedirs(root); build(root); return root, cache
    def log(cache):
        p = os.path.join(cache, 'starsiege_exchange_check', 'problems_reconstruction.log')
        return open(p, encoding='utf-8').read() if os.path.exists(p) else ''

    root, cache = fresh(1)
    case('1 four valid drops', 0, ['RESULT: OK'], run(root, cache), also=log(cache) == '')
    root, cache = fresh(2); rewrite(root, 'lab', 'RUNS.md', 5)
    g = run(root, cache)
    case('2 one lab file rewritten 5 s ago, manifest old', 2, ['RESULT: WAIT: 1 files', 'from_lab'], g, also='WAIT  from_lab' in g[2] and 'RUNS.md' in log(cache))
    republish(root, 'lab')
    case('3 the same folder after the manifest is written', 0, ['RESULT: OK'], run(root, cache))
    root, cache = fresh(4); rewrite(root, 'lab', 'RUNS.md', 1200)
    g = run(root, cache)
    case('4 rewritten 20 min ago, manifest still old: no publish', 1, ['RESULT: 1 ERRORS'], g, also='changed after the publish' in g[2])
    root, cache = fresh(5); rewrite(root, 'archive', 'note_archive.md', 7200)
    g = run(root, cache)
    case('5 content differs, file OLDER than its manifest: damage', 1, ['RESULT: 1 ERRORS'], g, also='WAIT' not in g[2] and 'note_archive.md' in log(cache))
    root, cache = fresh(6); rewrite(root, 'lab', 'RUNS.md', 5); rewrite(root, 'archive', 'note_archive.md', 7200)
    case('6 a publish in progress AND damage elsewhere', 1, ['RESULT: 1 ERRORS, and 1 files of a publish in progress'], run(root, cache))
    root, cache = fresh(7)
    for nm in LAB: rewrite(root, 'lab', nm, 30)
    case('7 the 23:53:10 state: four lab tables new, manifest old', 2, ['RESULT: WAIT: 4 files'], run(root, cache))
    old = os.path.join(top, 'exchange_check_before.py')
    src = subprocess.run(['git', '-C', HERE, 'show', 'a7618f3:scripts/exchange_check.py'], capture_output=True, text=True).stdout
    with open(old, 'w', encoding='utf-8') as fh: fh.write(src)
    case('7b the same state, the checker as it was that evening', 1, ['RESULT: 4 ERRORS'], run(root, os.path.join(top, 'cache7b'), old))
    republish(root, 'lab')
    case('7c the same folder once the lab wrote its manifest', 0, ['RESULT: OK'], run(root, cache))
    if '--keep' not in sys.argv: shutil.rmtree(top, ignore_errors=True)
    print('score: %d of %d expectations met%s' % (ok, n, ' (scratch folder kept: %s)' % top if '--keep' in sys.argv else ''))
    return 0 if ok == n else 1


sys.exit(main())
