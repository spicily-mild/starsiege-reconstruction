"""check_run.py - compile a run's file the way the project does and compare it, function by function, with your own copy of the
Starsiege 1.000 exe (relocations are wildcards). Prints EXACT / CALLS / DIFF with the first difference, disassembled from your exe.

usage (from the package folder):
  python tools/check_run.py RUN --exe PATH [--bcc PATH] [--tribes DIR] [--bc5-dir WINPATH] [--src FILE] [--problems]
  python tools/check_run.py RUN --exe PATH --diff SYMBOL [-s|-S] [-C N] [--slots]
  RUN          a folder under runs/ (OR-001 ...; EXAMPLE is a solved one: every function reads EXACT)
  --exe        your Starsiege.exe of the retail 1.000 CD (its sha256 is checked; nothing is read from it but code bytes)
  --bcc        your BCC32.EXE of Borland C++ 5.02 (default: $BCC32, else C:\\BC5\\BIN\\BCC32.EXE on Windows,
               ~/.wine-bc5/drive_c/BC5/BIN/BCC32.EXE elsewhere); a .exe runs under Wine outside Windows, any other file (a wrapper) as it is
  --tribes     your TribesRebirth clone (default: PKG/tribes), at commit 1105fd08 (checked when it is a git clone)
  --bc5-dir    the Borland folder as the compiler sees it (default: worked out from --bcc, else C:\\BC5)
  --src        compile this file instead of runs/RUN/code/*.cpp (it must sit in a folder named code/ for __FILE__)
  --problems   list only the functions that are not EXACT/CALLS
  --diff SYM   no table: the aligned compiled | retail disassembly of the function whose symbol contains SYM (an exact name wins,
               then SYM followed by `$`, so `GuiCellList@onRender` is not `onRenderCell`);
               -s ignores stack slots and the frame size, -S also which register is used, --slots prints the stack-slot table
Verdicts: EXACT = same length and bytes; CALLS = equal except call targets inside the file (layout, not code); DIFF = similarity
%; UNPLACED = compiled function with no retail address (name it in functions.json if you know it); MISSING = a retail function of
the run that your file does not produce. The run's goal (functions.json "goal") is met when every goal function is EXACT or CALLS.
REGRESSED = a function that was exact when the run was packaged (functions.json "packaged_verdict") and is not now.
Exit code 0 when the goal is met and nothing regressed, 1 otherwise, 2 on a setup or compile error.

Gate (2026-11-28, round 1; the project's rule: a tool is scored against known truth before anything relies on it): the package was
cloned to a scratch folder, its tribes/ pointed at the project's Tribes clone, and check_run was run on every run with the project's
exe (scripts/probes/outside_gate.py there). Round 1: 96 of 99 verdicts the same as the project's port_file.py / tu_report.py; the
two real misses were the last function of a file (SaveGame promotePilots, GuiHeadAnimate read), compared over the retail table's
extent, which ran past the function: functions.json now carries the extent the project's report proved. Round 2: 98 of 99 the same:
OR-003 60 of 60, OR-004 18 of 18, OR-005 14 of 14, EXAMPLE 5 of 5 against port_file.py --all, and the compiled _TEXT and _DATA
bytes equal to the project's pipeline object for all four files; OR-001 the same compile error in both; OR-002 the one difference
is by design: the project's report cannot place gridCreateMipMap (no retail name), check_run places it from functions.json and
says DIFF (the project's funcdiff.py at that address: 47.2%, not exact either). Control (scratch only): the Tribes BulletSimpleText
with its drawCircle2d_f call removed: the project's report placed only two 7-byte getters, by chance outside the run's range
(0x4eaadc); check_run placed the constructor, destructor and onRender by their guessed names inside it, all DIFF.
Not compared: a class's type descriptor and this-adjusting thunks (communals). A relocation is a wildcard, so a call to the wrong
function or a cast to the wrong class can read EXACT: the project's full relink catches it. `order` placement is a guess.
Checked again by the project's lead on a second clone: the same 98 of 99; a function broken on purpose in the EXAMPLE reads
REGRESSED with exit code 1, and `__emit__` in the file is named.
"""
import json, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sslib as s

def opt(k, default=None):
    return sys.argv[sys.argv.index(k) + 1] if k in sys.argv and sys.argv.index(k) + 1 < len(sys.argv) else default

def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
    run = sys.argv[1].rstrip('/\\'); rdir = os.path.join(s.PKG, 'runs', os.path.basename(run))
    if not os.path.isdir(rdir): print('no run folder %s' % rdir); sys.exit(2)
    meta = json.load(open(os.path.join(rdir, 'functions.json')))
    exe_p = opt('--exe')
    if not exe_p: print('--exe PATH is required (your own Starsiege 1.000 exe)'); sys.exit(2)
    exe = s.Exe(exe_p)
    if exe.sha != s.EXE_SHA256:
        print('exe %s has sha256 %s; this project matches the retail 1.000 CD exe %s only' % (exe_p, exe.sha, s.EXE_SHA256)); sys.exit(2)
    bcc = opt('--bcc') or os.environ.get('BCC32') or ('C:\\BC5\\BIN\\BCC32.EXE' if os.name == 'nt'
                                                       else os.path.expanduser('~/.wine-bc5/drive_c/BC5/BIN/BCC32.EXE'))
    if not os.path.exists(bcc): print('compiler not found: %s (--bcc)' % bcc); sys.exit(2)
    if bcc.lower().endswith('.exe') and s.sha256(bcc) != s.BCC_SHA256:
        print('note: %s is not the stock 5.02 BCC32.EXE (sha256 %s); results may differ' % (bcc, s.sha256(bcc)[:16]))
    tribes = opt('--tribes') or os.path.join(s.PKG, 'tribes')
    if not os.path.isdir(os.path.join(tribes, 'darkstar')): print('Tribes clone not found at %s (SETUP.md)' % tribes); sys.exit(2)
    try:
        head = subprocess.run(['git', '-C', tribes, 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip()
    except OSError: head = ''
    if head and head != s.TRIBES_COMMIT: print('note: Tribes clone at %s, the project uses %s' % (head[:8], s.TRIBES_COMMIT[:8]))
    src = opt('--src')
    if not src:
        cands = sorted(os.path.join(rdir, 'code', f) for f in os.listdir(os.path.join(rdir, 'code'))
                       if f.lower().endswith('.cpp')) if os.path.isdir(os.path.join(rdir, 'code')) else []
        if len(cands) != 1:
            print('runs/%s/code/ must hold exactly one .cpp (found %d); %s' % (os.path.basename(rdir), len(cands), meta.get('start', ''))); sys.exit(2)
        src = cands[0]
    if os.path.basename(os.path.dirname(os.path.abspath(src))).lower() != 'code':
        print('%s: the file must sit in a folder named code/ (it is compiled as code\\NAME.cpp)' % src); sys.exit(2)
    objdir = os.path.join(s.PKG, 'build', 'obj', os.path.basename(rdir))
    obj, log = s.compile_cpp(src, objdir, bcc, tribes, opt('--bc5-dir'))
    if not obj:
        err = [l.strip() for l in log.splitlines() if re.search(r'\b(Error|Fatal)\b', l)]
        print('COMPILE FAILED: %s (%d errors; log %s)' % (os.path.basename(src), len(err), obj or os.path.join(objdir, os.path.basename(src)[:-4] + '.log')))
        print('\n'.join(l[:200] for l in err[:15])); sys.exit(2)
    lo, hi = (int(x, 16) for x in meta['range'].split('-'))
    entries = meta['functions']
    fs = s.place_and_judge(s.functions(obj), entries, exe, lo, hi)

    if '--diff' in sys.argv:
        sym = opt('--diff')                                           # an exact name, else a whole name part (SYM$), else a substring
        cand = [f for f in fs if f['sym'] == sym] or [f for f in fs if sym + '$' in f['sym']] or [f for f in fs if sym in f['sym']]
        if len(cand) != 1: sys.exit('symbol %r: %s' % (sym, [f['sym'] for f in cand][:20] or 'not found'))
        f = cand[0]
        if 'addr' not in f: sys.exit('%s has no retail address yet (UNPLACED): name it in functions.json' % f['sym'])
        st = 2 if '-S' in sys.argv else 1 if ('-s' in sys.argv or '--slots' in sys.argv) else 0
        s.aligned_diff(f, exe, st, int(opt('-C', '2')), '--slots' in sys.argv); return 0

    name = os.path.basename(src)
    ok = [f for f in fs if f['verdict'] in ('EXACT', 'CALLS')]
    print('%s: %d functions, %d EXACT/CALLS, %d to fix' % (name, len(fs), len(ok), len(fs) - len(ok)))
    print('%-60s %-9s %-6s %5s %5s  %-8s %6s  %s' % ('function', 'retail', 'how', 'size', 'ret', 'verdict', 'sim%', 'first difference'))
    for f in fs:
        if '--problems' in sys.argv and f['verdict'] in ('EXACT', 'CALLS'): continue
        fd = s.first_diff(f['cb'], f['mask'], s.strip_pad(exe.read(f['addr'], f['n']))) if f['verdict'] == 'DIFF' else ''
        print('%-60s %-9s %-6s %5d %5d  %-8s %6.1f  %s' % (f['sym'][:60], '%x' % f['addr'] if 'addr' in f else '-', f.get('how', ''),
                                                         len(f['cb']), f['rsize'], f['verdict'], f['pct'], fd[:110]))
    placed = {f['addr'] for f in fs if 'addr' in f}
    for e in entries:
        a = int(e['addr'], 16)
        if a in placed: continue
        kind = e.get('kind', 'function')
        what = 'MISSING' if kind == 'function' else 'not compared (%s: made by the compiler; the project\'s relink checks it)' % kind
        print('%-60s %-9x %-6s %5s %5s  %s' % ((e.get('name') or '?')[:60], a, 'json', '-', e.get('size', '-'), what))
    goal = meta.get('goal', [])
    byaddr = {f['addr']: f for f in fs if 'addr' in f}
    miss = [g for g in goal if byaddr.get(int(g, 16), {}).get('verdict') not in ('EXACT', 'CALLS')]
    was = {int(e['addr'], 16) for e in entries if e.get('packaged_verdict') in ('EXACT', 'CALLS')}
    lost = sorted(x for x in was if byaddr.get(x, {}).get('verdict') not in ('EXACT', 'CALLS'))    # exact when the run was packaged, not now
    if goal:
        print('GOAL %s: %s' % ('MET' if not miss else 'NOT MET', ', '.join('%s %s' % (g, byaddr.get(int(g, 16), {}).get('verdict', 'MISSING')) for g in goal)))
    if lost:
        print('REGRESSED: %d function(s) that were exact when the run was packaged are not exact now (a header or shared change broke them): %s'
              % (len(lost), ', '.join('%#x %s' % (x, byaddr.get(x, {}).get('verdict', 'MISSING')) for x in lost[:8])))
    forced = sorted(set(re.findall(r'__emit__|\b(?:__asm|_asm|asm)\b(?=\s*[{\w])|#\s*pragma\s+(?:option|inline|codeseg)\b', open(src, encoding='latin-1').read())))
    if forced: print('note: the file uses %s: bytes forced this way are not accepted as a reconstruction (README rule 5)' % ', '.join(forced))
    return 0 if goal and not miss and not lost else 1

if __name__ == '__main__':
    sys.exit(main())
