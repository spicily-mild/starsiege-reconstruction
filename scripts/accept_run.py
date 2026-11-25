#!/usr/bin/env python3
"""Accept routine for one agent's class run, as commands instead of hand steps (skill `starsiege-only`, "Working a class with ONE
agent"). Made 2026-11-21 after the lead ran the same eleven steps by hand for seven runs in one session.

usage (repo root):
  .venv/bin/python -I scripts/accept_run.py NAME            check: what the agent's swaps copy (work/NAME/swaps.txt) adds to
                                                            tools/swaps.txt, and for every added part each public function of its
                                                            object (work/NAME/**/<stem>.obj) compared with retail at
                                                            line address + offset in the object: raw bytes, fixups masked
  .venv/bin/python -I scripts/accept_run.py NAME --merge    the check, then (only if every function is 100%) append the lines
  .venv/bin/python -I scripts/accept_run.py NAME --since REV   re-check: compare against the swaps list of git revision REV instead
                                                            (parts already merged; used for the gate and after a header change)
  .venv/bin/python -I scripts/accept_run.py NAME --all      the whole routine (P1, 2026-11-25): check; stop with exit 1 BEFORE merging on a part not 100%, a
                                                            NO OBJECT, NOT MERGED or WARNING line (--force-warnings continues past WARNING
                                                            lines only); 0 added lines: say so, exit 0; else merge, tools/check_state --full
                                                            (log work/check_full.log, last 3 lines shown); if it does not end with ALL CHECKS
                                                            PASSED: print the relink_triage hint, no --post, exit 1 (the merged lines stay:
                                                            revert or park them by hand); else --post. --all --dry stops after the check and
                                                            prints the steps it would run.
  .venv/bin/python -I scripts/accept_run.py --post          after `tools/check_state --full` passed: names_from_recon.py on the new
                                                            and changed recon .cpp files, missing_starts.py, function_starts.py
                                                            (with data_ref starts), second_tier.py, status_update.py; one line each
Since 2026-11-22 the check also runs scripts/name_conflicts.py on the agent's objects: an UNRESOLVED-AFTER-SWAP line blocks --merge,
TWO-NAMES lines that touch an added part are printed as warnings.
After the lead has renamed the callers (a stand-in class -> the real one, 2026-11-23: five runs), the agent's objects in work/NAME are
stale and --merge still refuses: add the lines to tools/swaps.txt by hand, run tools/check_state --full (it recompiles every file), and
take `name_conflicts.py` with no arguments (the fresh work/m4 objects) as the answer: 0 UNRESOLVED-AFTER-SWAP.
Why the check matters: port_file.py/parallel_wrap.py print `x2`/`x3`/`x30364` and 0/1 for a part whose bytes occur several
times in retail (Herc/Tank/Flyer twins, getClass stubs, a 1-byte ret), and a status row longer than the function (a second start
inside it) makes a plain funcdiff show a false difference (Herc::addForce 88 B in a 104-B row), as do float constants after a function
(disassembled as code: stepIfDue read 96.4%). Raw bytes at the address the swaps line gives, fixups masked, settle all three. The relink (`tools/check_state --full`) remains the proof.
Cross-check (2026-11-25): an added line that is not among the fenced swaps lines of the agent's report (recon/notes/reports/NAME_*.md),
or that another copy work/NAME/swaps_*.txt lacks, prints WARNING: the shields run's swaps.txt held a part that had failed the agent's
gate by a data shift (every function 100% here). Scored on the three runs of that day with --since: shields 1 warning (the failing p3),
aimret 0, radar "cannot be cross-checked" (its report gives the lines inline). A warning does not stop --merge: read it first.
Lines of the agent's copy that differ from tools/swaps.txt without being additions (a stale copy: parked/unparked lines) are
listed and never merged.
GATE (2026-11-21, two rounds): the 34 parts added on 2026-11-20/21 (six agent runs; all swapped, relink passing), re-checked with
`herc2 --since ed1e069`: 63 functions, 11,611 B, all 100% (round 1 used funcdiff and read 4 functions 96-98%: float constants after a
function disassembled as code; round 2 compares raw bytes). Negative test: a part at an address 16 B off reads 2%. LIMIT: a byte-identical
twin reads 100% at its twin's address too (Herc getClass/read/write/setVehicleType at Tank's 0x4369e8): only fixup targets differ, so
for twins the address is the agent's claim until the relink passes.
--all gate (2026-11-25), what was tested: `shields --since cdaf4b3 --all` stops at the WARNING about simGuiHudShields_p3 (exit 1, git diff
--stat tools/swaps.txt empty); `aimret2 --all` reports 0 added lines (exit 0, no check_state); `aimret --since 99658ea --all --dry` shows a clean
check (3 lines) and the three "would" steps. NOT tested: the merge + check_state + --post path; it is first proven on the next real run."""
import os, re, subprocess, sys, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
PY = ROOT + '/.venv/bin/python'; EXE = [None]

def lines(p): return [l.rstrip('\n') for l in open(p)]
def active(l): return l.strip() and not l.lstrip().startswith('#')

def check(name):
    import calibrate as c
    mine = lines('work/%s/swaps.txt' % name); cur = lines('tools/swaps.txt')
    if SINCE: cur = subprocess.run(['git', 'show', SINCE + ':tools/swaps.txt'], capture_output=True, text=True, check=True).stdout.splitlines()
    curset = set(cur)
    curfiles = {l.split()[0] for l in cur if active(l)}
    added = [l for l in mine if active(l) and l not in curset and l.split()[0] not in curfiles]
    other = [l for l in mine if l not in curset and l not in added]
    for l in other: print('NOT MERGED (differs from tools/swaps.txt, not an addition; a stale copy?): %s' % l[:110])
    # 2026-11-25 (shields run): the agent's swaps.txt still held a line that had failed its gate (the passing copy was swaps_a.txt);
    # every function of it read 100% here, because the fault was a data shift only the relink sees. Cross-check with the report.
    reps = sorted(glob.glob('recon/notes/reports/%s_*.md' % name), key=os.path.getmtime)
    if reps and added:
        fenced = set(); inside = False
        for l in lines(reps[-1]):
            if l.lstrip().startswith('```'): inside = not inside
            elif inside and l.strip().startswith('recon/'): fenced.add(' '.join(l.split()))
        if not fenced: print('note: %s gives no swaps lines in a fenced block: the added lines cannot be cross-checked with it' % reps[-1])
        for l in added:
            if fenced and ' '.join(l.split()) not in fenced:
                print('WARNING not among the swaps lines of %s (a line that failed the agent\'s gate? check before --merge): %s' % (reps[-1], l[:100]))
    for alt in sorted(glob.glob('work/%s/swaps_*.txt' % name)):
        miss = [l for l in added if l not in set(lines(alt))]
        if miss: print('WARNING %s (another swaps copy of the agent) lacks %d of the added lines: %s' % (alt, len(miss), '; '.join(os.path.basename(m.split()[0]) for m in miss)))
    ok = True; nfun = nbytes = 0
    for l in added:
        src, addr = l.split()[0], int(l.split()[1], 16); stem = os.path.basename(src).rsplit('.', 1)[0]
        objs = [o for o in glob.glob('work/%s/**/%s.obj' % (name, stem), recursive=True)] or glob.glob('work/m4/%s.obj' % stem)
        if not objs: print('%-34s NO OBJECT under work/%s' % (stem, name)); ok = False; continue
        obj = max(objs, key=os.path.getmtime)
        pubs, segs, fix, segn = c.parse_omf(obj)
        text = [k for k, v in segn.items() if v == '_TEXT']
        funs = sorted((off, nm) for nm, (si, off) in pubs.items() if si in text)
        res = []; exe = EXE[0] = EXE[0] or c.load_exe()
        for k, (off, nm) in enumerate(funs):
            si = pubs[nm][0]; end = funs[k + 1][0] if k + 1 < len(funs) else len(segs[si])     # up to the next public: the compiled extent
            ob = bytes(segs[si][off:end]); rb = c.retail_bytes(exe, addr + off, len(ob)); fx = fix[si]
            cmp_ = [i for i in range(len(ob)) if off + i not in fx]                            # fixup bytes are the linker's
            eq = sum(1 for i in cmp_ if i < len(rb) and ob[i] == rb[i]); pct = 100.0 * eq / max(1, len(cmp_))
            nfun += 1; nbytes += len(ob)
            if eq != len(cmp_): ok = False
            res.append('%s %d B %s' % (re.sub(r'\$q.*', '', nm)[:30], len(ob), '100.0%' if eq == len(cmp_) else '%.1f%% (first at +%#x)' % (
                min(pct, 99.9), next(i for i in cmp_ if i >= len(rb) or ob[i] != rb[i]))))
        flag = 'ok ' if res and all(x.endswith(' 100.0%') for x in res) else 'BAD'
        print('%s %-16s %s  %s' % (flag, stem, l.split(None, 1)[1], '; '.join(res)))
    print('accept check %s: %d added lines, %d functions, %d B compared at their swaps addresses: %s' % (
        name, len(added), nfun, nbytes, 'all 100%' if ok and added else 'NOT all 100%' if added else 'nothing to add'))
    if added:      # one name per address (name_conflicts.py, 2026-11-22): a caller that reaches an added part's function by another name
        stems = {os.path.basename(l.split()[0]).rsplit('.', 1)[0] for l in added}            # breaks the relink (unresolved external)
        o = subprocess.run([PY, '-I', 'scripts/name_conflicts.py', '--objs', 'work/' + name, '--list', 'work/%s/swaps.txt' % name],
                           capture_output=True, text=True).stdout.splitlines()
        hit = [x for x in o if x.startswith('UNRESOLVED') or (x.startswith('TWO-NAMES') and any(st in x for st in stems))]
        for x in hit: print('  names: ' + x[:200])
        if any(x.startswith('UNRESOLVED') for x in hit):
            ok = False; print('accept check %s: NOT merged: a caller uses another name for a function the parts define (fix the names first)' % name)
        print('  ' + (o[-1] if o else 'name_conflicts: no output'))
    return added, ok

def post():
    def run(label, cmd):
        o = subprocess.run(cmd, capture_output=True, text=True); t = (o.stdout + o.stderr).strip().splitlines()
        print('%-16s %s' % (label, t[-1][:200] if t else '(no output)'))
        return o.stdout
    st = subprocess.run(['git', '-C', 'recon', 'status', '--short'], capture_output=True, text=True).stdout
    files = ['recon/' + l[3:].strip() for l in st.splitlines() if l[3:].strip().endswith('.cpp') and '/code/' in l and 'dnet/code/NullNet' not in l]
    if files: run('names', [PY, '-I', 'scripts/names_from_recon.py'] + files)
    else: print('%-16s no new or changed recon .cpp (git -C recon status)' % 'names')
    out = run('missing starts', [PY, '-I', 'scripts/missing_starts.py', '--csv', 'work/ms.csv'])
    for l in out.splitlines():
        if 'inside row' in l: print('    ' + l.strip()[:150])
    run('function starts', [PY, '-I', 'scripts/function_starts.py', 'work/ms.csv'])
    run('names sizes', ['python3', '-I', 'scripts/names_sizes_sync.py'])      # 2026-11-22: sizes clipped at the next known start
    run('second tier', [PY, '-I', 'scripts/second_tier.py'])
    run('table lint', ['python3', '-I', 'scripts/table_lint.py'])
    subprocess.run(['python3', '-I', 'scripts/status_update.py'], capture_output=True)
    for l in open('docs/STATUS.md'):
        if l.startswith('- status table: BYTES') or l.startswith('- last relink'): print('%-16s %s' % ('figures', l[2:].strip()[:170]))
    print('left: python3 -I scripts/record_run.py NAME (rows from the report\'s records block), STATUS item 1, commit both repos, tools/backup_repos.sh')

def run_all(name, dry, force_warn):
    import io, contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf): added, ok = check(name)
    out = buf.getvalue().splitlines()
    for l in out: print(l)
    why = []
    if any(l.startswith('BAD') for l in out) or not ok: why.append('a part is not 100% (or names unresolved)')
    if any('NO OBJECT' in l for l in out): why.append('NO OBJECT')
    if any(l.startswith('NOT MERGED') for l in out): why.append('NOT MERGED line (stale copy)')
    if any(l.startswith('WARNING') for l in out) and not force_warn: why.append('WARNING line (read it; --force-warnings to continue)')
    if why: print('STOP before merge: ' + '; '.join(why)); sys.exit(1)
    if not added: print('nothing to add: 0 lines added, done'); sys.exit(0)
    if dry:
        print('DRY: would merge %d lines into tools/swaps.txt / would run tools/check_state --full > work/check_full.log / would run --post' % len(added)); sys.exit(0)
    with open('tools/swaps.txt', 'a') as f:
        for l in added: f.write(l + '\n')
    print('merged %d lines into tools/swaps.txt; running tools/check_state --full (several minutes)' % len(added), flush=True)
    with open('work/check_full.log', 'w') as lg: subprocess.run(['tools/check_state', '--full'], stdout=lg, stderr=subprocess.STDOUT)
    tail = [l for l in open('work/check_full.log').read().splitlines() if l.strip()][-3:]
    for l in tail: print('  ' + l)
    if not tail or 'ALL CHECKS PASSED' not in tail[-1]:
        print('RELINK FAILED: run python3 -I scripts/relink_triage.py ; the %d merged lines are still in tools/swaps.txt: the lead must revert or park them; --post not run' % len(added))
        sys.exit(1)
    post()

SINCE = sys.argv.pop(sys.argv.index('--since') + 1) if '--since' in sys.argv else None
a = [x for x in sys.argv[1:] if not x.startswith('--')]
if '--post' in sys.argv: post()
elif len(a) == 1 and '--all' in sys.argv: run_all(a[0], '--dry' in sys.argv, '--force-warnings' in sys.argv)
elif len(a) == 1:
    added, ok = check(a[0])
    if '--merge' in sys.argv:
        if not ok: sys.exit('not merged: a function is not 100% at its swaps address (or an object is missing)')
        with open('tools/swaps.txt', 'a') as f:
            for l in added: f.write(l + '\n')
        print('merged %d lines into tools/swaps.txt; next: tools/check_state --full > work/check_full.log 2>&1 (background), then --post' % len(added))
else: sys.exit(__doc__)
