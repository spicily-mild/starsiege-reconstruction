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
  .venv/bin/python -I scripts/accept_run.py --post [NAME ...]   after `tools/check_state --full` passed: names_from_recon.py on the new
                                                            and changed recon .cpp files, missing_starts.py, function_starts.py
                                                            (with data_ref starts), second_tier.py, status_update.py; one line each.
                                                            ALL of that is project-wide: ONE call serves every run merged since the last
                                                            one (about 3 minutes; the 77th session ran it once per agent, five times).
                                                            With names it first prints one line per run: how many swaps lines of its
                                                            report are in the list and which are not (left out, parked, unproven).
  .venv/bin/python -I scripts/accept_run.py NAME NAME ... [--merge]   several runs in one call: the check (and merge) of each in turn, the same
                                                            as one call per name; a run that is not 100% is not merged, the others are, exit 1
  --list FILE   the swaps list to compare with and merge into (default tools/swaps.txt; a scratch copy for a replay)
  --base REV    the revision whose tools/swaps.txt the agents copied (default HEAD; with --since: that revision)
Twins and stale copies on --merge (2026-11-27):
  TWIN COVERED    an active recon/twins/ line of the list whose address lies inside the code of an added part (line address to line address
                  + the object's _TEXT size): the same function twice. --merge drops the twin line and prints it (the list is rewritten
                  whole and read back). A non-twin line inside an added part prints WARNING overlap and nothing is dropped.
  NOT RE-ADDED    a line of an agent's copy that the committed list holds and the list in use has lost since (a twin dropped by an
                  earlier merge of this wrap-up, a file the lead parked): every copy began as the committed list, so it is no addition.
GATE of the 2026-11-27 changes (one round), on scratch copies of the list of 8463009 (before the 77th session's wave) with the agents'
objects in work/aiman, button, shapeview, ircban, savegame (--list SCRATCH --base 8463009 --merge):
  - exactly two lines dropped (GuiButton_4d73ac under simGuiButton_p2 0x4d72d0-0x4d7456, GuiShapeView_g_4ed474 under simGuiShapeView_p3
    0x4ed094-0x4ed8e0), 21 added; the result equals the committed list of c8ddc19 except the four lines the lead added by hand
    (missionBrief_p1, SaveGameRest_p2a/p2b/p3). Before the NOT RE-ADDED rule the same replay put both twin lines back (shapeview's
    and ircban's copies still held them).
  - five names in one call and five calls of one name leave byte-identical lists; `NAME --since 8463009` prints the same lines as the
    version before the change for all five names, plus the two TWIN COVERED lines.
  - --post: the version before the change, the new one without names and the new one with five names wrote the same files (git diff
    and sha1 of tables/*.csv, work/ms.csv, docs/STATUS.md equal after each); 175 s, 175 s, 173 s. NOT tested: --all with a twin drop
    (it uses the same merge function), a WARNING overlap case (none exists).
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

def report_lines(name):
    """-> (path of the newest report of NAME or None, the recon/ lines of its fenced blocks, blanks squeezed)"""
    reps = sorted(glob.glob('recon/notes/reports/%s_*.md' % name), key=os.path.getmtime)
    if not reps: return None, set()
    fenced = set(); inside = False
    for l in lines(reps[-1]):
        if l.lstrip().startswith('```'): inside = not inside
        elif inside and l.strip().startswith('recon/'): fenced.add(' '.join(l.split()))
    return reps[-1], fenced

def check(name):
    import calibrate as c
    mine = lines('work/%s/swaps.txt' % name); cur = lines(LIST)
    if SINCE: cur = subprocess.run(['git', 'show', SINCE + ':tools/swaps.txt'], capture_output=True, text=True, check=True).stdout.splitlines()
    curset = set(cur)
    curfiles = {l.split()[0] for l in cur if active(l)}
    # 2026-11-27: every agent's copy was made from the committed list. A line of that list which the list in use has lost since (a twin
    # dropped by an earlier --merge of the same wrap-up, a file the lead parked) is not an addition: the scratch replay of the 77th
    # session's wave put GuiButton_4d73ac back with shapeview's lines, and GuiShapeView_g_4ed474 back with ircban's.
    base = set(subprocess.run(['git', 'show', (BASE or SINCE or 'HEAD') + ':tools/swaps.txt'], capture_output=True, text=True).stdout.splitlines())
    cand = [l for l in mine if active(l) and l not in curset and l.split()[0] not in curfiles]
    added = [l for l in cand if l not in base]
    for l in cand:
        if l in base: print('NOT RE-ADDED (a line of the committed list that %s has lost since the agents copied it: a covered twin, a parked file): %s' % (LIST, l[:110]))
    other = [l for l in mine if l not in curset and l not in cand]
    for l in other: print('NOT MERGED (differs from tools/swaps.txt, not an addition; a stale copy?): %s' % l[:110])
    # 2026-11-25 (shields run): the agent's swaps.txt still held a line that had failed its gate (the passing copy was swaps_a.txt);
    # every function of it read 100% here, because the fault was a data shift only the relink sees. Cross-check with the report.
    rep_, fenced = report_lines(name)
    if rep_ and added:
        if not fenced: print('note: %s gives no swaps lines in a fenced block: the added lines cannot be cross-checked with it' % rep_)
        for l in added:
            if fenced and ' '.join(l.split()) not in fenced:
                print('WARNING not among the swaps lines of %s (a line that failed the agent\'s gate? check before --merge): %s' % (rep_, l[:100]))
    for alt in sorted(glob.glob('work/%s/swaps_*.txt' % name)):
        miss = [l for l in added if l not in set(lines(alt))]
        if miss: print('WARNING %s (another swaps copy of the agent) lacks %d of the added lines: %s' % (alt, len(miss), '; '.join(os.path.basename(m.split()[0]) for m in miss)))
    ok = True; nfun = nbytes = 0; cover = []
    for l in added:
        src, addr = l.split()[0], int(l.split()[1], 16); stem = os.path.basename(src).rsplit('.', 1)[0]
        objs = [o for o in glob.glob('work/%s/**/%s.obj' % (name, stem), recursive=True)] or glob.glob('work/m4/%s.obj' % stem)
        if not objs: print('%-34s NO OBJECT under work/%s' % (stem, name)); ok = False; continue
        obj = max(objs, key=os.path.getmtime)
        pubs, segs, fix, segn = c.parse_omf(obj)
        text = [k for k, v in segn.items() if v == '_TEXT']
        if text: cover.append((addr, addr + max(len(segs[k]) for k in text), stem))       # the code the part puts at its line address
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
    # 2026-11-27: a swapped twin (recon/twins/..., one function at its own address) inside an added part is the same code twice: the
    # lead dropped two such lines by hand (GuiButton_4d73ac under simGuiButton_p2, GuiShapeView_g_4ed474 under simGuiShapeView_p3).
    twins = []; mineset = set(mine)
    for l in cur:
        f = l.split()
        if not active(l) or len(f) < 2 or not re.fullmatch(r'[0-9a-fA-F]{6,8}', f[1]): continue
        for lo, hi, stem in cover:
            if not lo <= int(f[1], 16) < hi: continue
            if f[0].startswith('recon/twins/'):
                twins.append(l)
                print('TWIN COVERED: %s lies inside the added part %s %#x-%#x; --merge drops the twin line (the agent\'s copy %s)' % (
                    l[:90], stem, lo, hi, 'still holds it: its gate ran WITH the twin' if l in mineset else 'has dropped it too'))
            else: print('WARNING overlap: the swapped file %s lies inside the added part %s %#x-%#x (two files at one address: not a twin, nothing is dropped)' % (l[:90], stem, lo, hi))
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
    return added, ok, twins

def merge(added, twins):
    """Append the added lines to the list; drop the covered twin lines (then the list is rewritten whole and read back)."""
    if not twins:
        with open(LIST, 'a') as f:
            for l in added: f.write(l + '\n')
        return
    old = open(LIST, newline='').read(); drop = set(twins)
    kept = [l for l in old.splitlines(True) if l.rstrip('\r\n') not in drop]
    gone = len(old.splitlines(True)) - len(kept)
    new = ''.join(kept); new += '' if new.endswith('\n') or not new else '\n'
    new += ''.join(l + '\n' for l in added)
    with open(LIST + '.tmp', 'w', newline='') as f: f.write(new)
    if open(LIST + '.tmp', newline='').read() != new: sys.exit('read-back of %s.tmp differs from what was written: %s left untouched' % (LIST, LIST))
    os.replace(LIST + '.tmp', LIST)
    for l in twins: print('dropped twin line: ' + l)
    if gone != len(twins): print('WARNING %d lines dropped for %d twin lines (a twin line stood twice in %s?)' % (gone, len(twins), LIST))

def post(names=()):
    # the per-run part (2026-11-27): one line per NAME, nothing written; everything below it is project-wide and runs ONCE per call
    cur = [l for l in lines(LIST) if active(l)]; curfiles = {l.split()[0] for l in cur}
    base = set(subprocess.run(['git', 'show', (BASE or 'HEAD') + ':tools/swaps.txt'], capture_output=True, text=True).stdout.splitlines())   # what every agent's copy began as
    for name in names:
        rep_, fenced = report_lines(name)
        if not rep_: print('%-16s no report recon/notes/reports/%s_*.md' % (name, name)); continue
        paths = sorted({l.split()[0] for l in fenced})
        if not paths:
            sw = 'work/%s/swaps.txt' % name
            out = [l.split()[0] for l in lines(sw) if active(l) and l.split()[0] not in curfiles and l not in base] if os.path.exists(sw) else []
            print('%-16s %s gives no swaps lines in a fenced block; lines of its swaps copy that are in neither %s nor the committed list: %d%s' % (
                name, rep_, LIST, len(out), ' (' + ', '.join(os.path.basename(x) for x in out) + ')' if out else '')); continue
        out = [x for x in paths if x not in curfiles]
        print('%-16s %d of the %d swaps lines of %s are in %s%s' % (name, len(paths) - len(out), len(paths), os.path.basename(rep_), LIST,
              '; NOT in (left out, parked or unproven): ' + ', '.join(os.path.basename(x) for x in out) if out else ''))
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
    print('left: %s (rows from the report\'s records block), STATUS (State line; Next item S1), commit both repos, tools/backup_repos.sh' % (
        '; '.join('python3 -I scripts/record_run.py %s' % n for n in names) if names else 'python3 -I scripts/record_run.py NAME'))

def run_all(name, dry, force_warn):
    import io, contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf): added, ok, twins = check(name)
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
        print('DRY: would merge %d lines into tools/swaps.txt%s / would run tools/check_state --full > work/check_full.log / would run --post' % (
            len(added), ' and drop %d covered twin lines' % len(twins) if twins else '')); sys.exit(0)
    if LIST != 'tools/swaps.txt': sys.exit('--all checks tools/swaps.txt: not with --list')
    merge(added, twins)
    print('merged %d lines into tools/swaps.txt; running tools/check_state --full (several minutes)' % len(added), flush=True)
    with open('work/check_full.log', 'w') as lg: subprocess.run(['tools/check_state', '--full'], stdout=lg, stderr=subprocess.STDOUT)
    tail = [l for l in open('work/check_full.log').read().splitlines() if l.strip()][-3:]
    for l in tail: print('  ' + l)
    if not tail or 'ALL CHECKS PASSED' not in tail[-1]:
        print('RELINK FAILED: run python3 -I scripts/relink_triage.py ; the %d merged lines are still in tools/swaps.txt: the lead must revert or park them; --post not run' % len(added))
        sys.exit(1)
    post([name])

SINCE = sys.argv.pop(sys.argv.index('--since') + 1) if '--since' in sys.argv else None
LIST = sys.argv.pop(sys.argv.index('--list') + 1) if '--list' in sys.argv else 'tools/swaps.txt'
BASE = sys.argv.pop(sys.argv.index('--base') + 1) if '--base' in sys.argv else None
a = [x for x in sys.argv[1:] if not x.startswith('--')]
if '--post' in sys.argv: post(a)
elif a and '--all' in sys.argv:
    if len(a) != 1: sys.exit('--all takes ONE name (it runs a full check). Several runs: NAME [NAME ...] --merge, ONE tools/check_state --full, then --post NAME [NAME ...]')
    run_all(a[0], '--dry' in sys.argv, '--force-warnings' in sys.argv)
elif a:
    failed = []
    for name in a:
        if len(a) > 1: print('== %s' % name)
        added, ok, twins = check(name)
        if '--merge' not in sys.argv: continue
        if not ok:
            if len(a) == 1: sys.exit('not merged: a function is not 100% at its swaps address (or an object is missing)')
            print('%s not merged: a function is not 100%% at its swaps address (or an object is missing)' % name); failed.append(name); continue
        merge(added, twins)
        print('merged %d lines into %s; next: tools/check_state --full > work/check_full.log 2>&1 (background), then --post%s' % (
            len(added), LIST, ' ' + ' '.join(a) if len(a) > 1 else ''))
    if failed: sys.exit('not merged: ' + ', '.join(failed))
else: sys.exit(__doc__)
