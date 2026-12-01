#!/usr/bin/env python3
"""One commit command for a finished result (WORK_PACKAGES 4a, P4; written 2026-11-26, 70th session): the five long commands the lead ran
by hand after every result (status_update, table_lint, the STATUS size rule, both commits with the attribution lines, the backup) in one.

usage (repo root):
  python3 -I scripts/commit_both.py -m "MAIN MESSAGE" [-r "RECON MESSAGE"] [-t "TRAILER LINE"]... [--dry] [--no-gate-check]
  -m   message for this repo; -r for recon/ (default: the same as -m)
  -t   a trailer line appended to both messages after a blank line (repeat it; the session's attribution lines)
  --dry  run the checks, print what would be committed, commit nothing
  --main-only  commit this repo only (scripts, docs, tables) while an agent has recon/ half edited: no check, no recon commit; stops when
         tools/swaps.txt or swaps_batch_wip.txt has a change (gate 2026-11-30: --dry with this session's tool work listed this repo's paths only;
         a swaps change, simulated in memory, made it stop)
  --check  first run tools/check_full HERE, in the foreground (about 3 minutes: give the Bash call timeout 600000), then go on only if
         it passed. One command for "check, figures, lint, commit both, back up" (2026-11-30: the session before waited for a
         background check with a sleep loop, committed by hand and guessed the backup script's folder).

Stops before committing when:
  - work/check_full.log does not end in ALL CHECKS PASSED, or tools/swaps.txt is newer than that log (a swap added after the gate;
    --no-gate-check skips this for a docs-only commit);
  - table_lint.py reports a bad table;
  - docs/STATUS.md is 9,000 bytes or more (its own rule).
A repo with nothing to commit is skipped and said so. Prints one line per step and the context line of status_update.py.

Gate (2026-11-26): run with --dry on the 70th session's committed state (both repos clean: "nothing to commit" twice, checks pass) and
after a docs edit (STATUS over 9,000 B: stopped; trimmed: commits listed). Then used for its own commit.
2026-11-30 (129th fix, WORK_PACKAGES 4a): the STATUS size is checked FIRST, before --check, and the excess is printed ("trim N bytes");
replayed on a scratch STATUS of 9,040 B: STOP at once with "trim 41 bytes", no check run.
"""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, errors='replace', **kw)


def die(msg):
    print('STOP: ' + msg)
    sys.exit(1)


def main(argv):
    main_msg = recon_msg = None
    trailers, dry, gate, check, main_only = [], False, True, False, False
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in ('-m', '-r', '-t') and i + 1 < len(argv):
            v = argv[i + 1]
            if a == '-m': main_msg = v
            elif a == '-r': recon_msg = v
            else: trailers.append(v)
            i += 2; continue
        if a == '--dry': dry = True
        elif a == '--no-gate-check': gate = False
        elif a == '--check': check = True
        elif a == '--main-only': main_only = True
        else: sys.exit(__doc__)
        i += 1
    if not main_msg:
        sys.exit(__doc__)
    recon_msg = recon_msg or main_msg
    tail = ('\n\n' + '\n'.join(trailers)) if trailers else ''

    # STATUS size FIRST (2026-11-30, 129th: six commits stopped on it only after the 3-minute check and the figures run)
    n0 = os.path.getsize(os.path.join(ROOT, 'docs/STATUS.md'))
    if n0 >= 9000:
        die('docs/STATUS.md is %d bytes: trim %d bytes (rule: under 9,000; checked before anything else, nothing run)'
            % (n0, n0 - 8999))
    if n0 > 8900:
        print('STATUS       %d bytes, %d under the limit: the figures rewrite may push it over; trim now to be safe' % (n0, 8999 - n0))

    if main_only:     # 2026-11-30 (130th): tool and doc work waited uncommitted while an agent had recon/ half edited
        if check: die('--main-only and --check exclude each other: the check would build the half-edited recon/')
        sw = run(['git', 'status', '--porcelain', '--', 'tools/swaps.txt', 'tools/swaps_batch_wip.txt']).stdout.strip()
        if sw: die('--main-only: a swaps list changed (%s); that needs the full check and both commits' % sw.replace('\n', '; '))
        gate = False
        print('main-only    recon/ is not committed and not checked; no swaps list changed')
    if check:
        print('check        tools/check_full in the foreground ...', flush=True)
        c = run(['tools/check_full'], timeout=2400)
        for l in (c.stdout + c.stderr).strip().splitlines()[-5:]:
            print('check        ' + l[:200])
        if c.returncode:
            die('the full check failed (nothing committed): python3 -I scripts/relink_triage.py')
    log = os.path.join(ROOT, 'work/check_full.log')
    if gate:
        if not os.path.exists(log):
            die('no work/check_full.log: run tools/check_full first')
        last = open(log, errors='replace').read().strip().splitlines()[-1:] or ['']
        if 'ALL CHECKS PASSED' not in last[0]:
            die('last gate did not pass: ' + last[0][:120])
        if os.path.getmtime(os.path.join(ROOT, 'tools/swaps.txt')) > os.path.getmtime(log):
            die('tools/swaps.txt changed after the last gate: run tools/check_full again')
        print('gate         last check_full: ALL CHECKS PASSED, newer than tools/swaps.txt')

    p = run([sys.executable, '-I', 'scripts/status_update.py'])
    ctx = [l for l in p.stdout.splitlines() if l.startswith('context now')]
    print('figures      status_update.py rc=%d%s' % (p.returncode, ('; ' + ctx[0]) if ctx else ''))
    if p.returncode:
        die('status_update.py failed:\n' + (p.stdout + p.stderr)[-800:])

    p = run([sys.executable, '-I', 'scripts/table_lint.py', '--fix'])
    out = (p.stdout + p.stderr).strip().splitlines()
    print('table lint   ' + (out[-1] if out else 'no output'))
    if p.returncode or (out and ' 0 bad' not in out[-1]):
        die('table_lint found a problem:\n' + '\n'.join(out[-10:]))

    n = os.path.getsize(os.path.join(ROOT, 'docs/STATUS.md'))
    if n >= 9000:
        die('docs/STATUS.md is %d bytes after the figures rewrite (was %d): trim %d bytes (rule: under 9,000)' % (n, n0, n - 8999))
    print('STATUS       %d bytes' % n)

    done = []
    for repo, msg in ((() if main_only else (('recon', recon_msg),)) + (('.', main_msg),)):
        st = run(['git', '-C', repo, 'status', '--porcelain']).stdout.splitlines()
        if not st:
            print('commit %-6s nothing to commit' % repo); continue
        if dry:
            print('commit %-6s would commit %d paths: %s' % (repo, len(st), ', '.join(l[3:] for l in st[:6]) + (' ...' if len(st) > 6 else '')))
            continue
        a = run(['git', '-C', repo, 'add', '-A'])
        c = run(['git', '-C', repo, 'commit', '-q', '-F', '-'], input=msg + tail)
        if a.returncode or c.returncode:
            die('git commit in %s failed:\n%s' % (repo, (a.stderr + c.stdout + c.stderr)[-800:]))
        h = run(['git', '-C', repo, 'log', '--oneline', '-1']).stdout.strip()
        print('commit %-6s %s' % (repo, h[:110])); done.append(repo)

    if dry:
        print('dry run: nothing committed, no backup'); return
    if not done:
        print('backup       skipped (nothing committed)'); return
    b = run(['bash', 'tools/backup_repos.sh'], timeout=600)
    for l in (b.stdout + b.stderr).strip().splitlines()[-2:]:
        print('backup       ' + l[:150])
    if b.returncode:
        die('backup_repos.sh rc=%d' % b.returncode)


if __name__ == '__main__':
    main(sys.argv[1:])
