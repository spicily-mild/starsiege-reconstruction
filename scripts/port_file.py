"""One command for the back-port inner loop (HANDOFF_MATCHING.md §6): build a recon file, report it function by function, check
that its code and data occur whole in retail, and say what to add to tools/swaps.txt.

usage: .venv/bin/python scripts/port_file.py NAME [--init] [--all] [--disp|--disp-all]
  NAME        file name without .cpp (e.g. simTreeView), or a path under recon/
  --init      if recon/<library>/code/NAME.cpp does not exist, copy it from tribes/darkstar/<Library>/code/ first
  --all       list every function (default: only the ones not EXACT/CALLS, plus a tally)
  --disp      pass through to tu_report.py (offset table compiled vs retail)
Output: compile errors (first 15) or the function table, the find_whole line, and the swaps.txt line when the object is whole.
Next step after that: tools/check_state --m4 while iterating, tools/check_state --full before a commit."""
import glob, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = ROOT + '/.venv/bin/python'
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
name = os.path.basename(args[0]).rsplit('.', 1)[0] if args[0].endswith('.cpp') else args[0]

def find(tree):
    """<lib>/code/NAME.cpp under tree, case-insensitive (Tribes uses Code/ and code/); skips Tools/ and Unused/ copies."""
    out = []
    for p in glob.glob(ROOT + '/' + tree + '/**/*.cpp', recursive=True):
        parts = [x.lower() for x in os.path.relpath(p, ROOT + '/' + tree).split(os.sep)]
        if parts[-1][:-4] == name.lower() and len(parts) >= 3 and parts[-2] == 'code' and 'tools' not in parts and 'unused' not in parts:
            out.append(p)
    return out

src = find('recon')
if not src and '--init' in sys.argv:
    t = find('tribes/darkstar')
    if len(t) != 1: sys.exit('tribes copy of %s: %s' % (name, t or 'not found'))
    lib = os.path.relpath(t[0], ROOT + '/tribes/darkstar').split(os.sep)[0].lower()
    lib = {'dgfx': 'gfx'}.get(lib, lib)                               # recon/ names Dgfx as gfx (g_pal, g_bitmap, ...)
    dst = '%s/recon/%s/code/%s' % (ROOT, lib, os.path.basename(t[0]))
    os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy2(t[0], dst); src = [dst]
    print('copied', os.path.relpath(t[0], ROOT), '->', os.path.relpath(dst, ROOT))
if len(src) != 1: sys.exit('recon copy of %s: %s (use --init to copy it from tribes/)' % (name, src or 'not found'))
src = src[0]; rel = os.path.relpath(src, ROOT); name = os.path.basename(src)[:-4]

r = subprocess.run([PY, ROOT + '/scripts/recon_build.py', src], capture_output=True, text=True)
if r.returncode:
    log = ROOT + '/work/m4/%s.log' % name
    lines = open(log, errors='replace').read().splitlines() if os.path.exists(log) else []
    err = [l for l in lines if re.search(r'\b(Error|Fatal)\b', l)]
    print('COMPILE FAILED: %s (%d errors; log %s)' % (rel, len(err), os.path.relpath(log, ROOT)))
    print('\n'.join(l.strip()[:200] for l in err[:15])); sys.exit(1)

cmd = [PY, ROOT + '/scripts/tu_report.py', ROOT + '/work/m4', '--file', name] + [a for a in sys.argv if a in ('--disp', '--disp-all')]
out = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
rows = [l for l in out[1:] if re.search(r'\s(EXACT|CALLS|DIFF|UNPLACED)\s', l)]
rest = [l for l in out[1:] if l not in rows]
bad = [l for l in rows if not re.search(r'\s(EXACT|CALLS)\s', l)]
print('%s: %d functions, %d EXACT/CALLS, %d to fix' % (rel, len(rows), len(rows) - len(bad), len(bad)))
if out and (bad or '--all' in sys.argv):
    print(out[0]); print('\n'.join(rows if '--all' in sys.argv else bad))
if any(l.strip() for l in rest): print('\n'.join(rest))

fw = subprocess.run([PY, ROOT + '/scripts/find_whole.py', ROOT + '/work/m4', name], capture_output=True, text=True).stdout.strip()
print(fw)
m = re.match(r'WHOLE\s+\S+\s+_TEXT (\S+)\s+_DATA (\S+)', fw)
listed = any(l.split()[:1] == [rel] for l in open(ROOT + '/tools/swaps.txt') if not l.startswith('#'))
if listed: print('already in tools/swaps.txt')
elif m and not bad: print('add to tools/swaps.txt:  %-32s %s %s' % (rel, m.group(1), '' if m.group(2) == '-' else m.group(2)))
