"""Try several spellings of one snippet in a recon file (or header) and rebuild the TU after each: one summary line per variant.
For Borland code-generation puzzles (which cast, temp or order reproduces retail), instead of editing and rebuilding by hand.

usage: .venv/bin/python scripts/try_variants.py NAME FILE VARIANTS [--keep LABEL] [--show REGEX]
  NAME      the TU to rebuild and report (as for port_file.py, e.g. ts_camera)
  FILE      the file to edit: recon/<lib>/code/X.cpp or recon/include/X.h (a header change affects every TU that includes it)
  VARIANTS  text file in blocks; the first block is the snippet as it is now in FILE (must occur exactly once):
              @@ old
              <current text>
              @@ <label>
              <replacement text>
              @@ <label 2>
              ...
  --keep L  leave variant L applied at the end (default: FILE is restored to its original text, even on error or Ctrl+C)
  --show R  also print the port_file rows whose text matches regex R (e.g. a function name)
Refuses to run while tools/check_state holds work/.check_state.lock (it recompiles recon/ and reads recon/include)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
opt = lambda k: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else None
keep, show = opt('--keep'), opt('--show')
args = [a for a in args if a not in (keep, show)]
if len(args) != 3: sys.exit(__doc__)
name, path, vfile = args
if os.path.exists(ROOT + '/work/.check_state.lock'): sys.exit('check_state is running (work/.check_state.lock): try again after it ends')
path = os.path.join(ROOT, path) if not os.path.isabs(path) else path

blocks, cur = [], None
for line in open(vfile).read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(lab, '\n'.join(b).strip('\n')) for lab, b in blocks]
if len(blocks) < 2 or blocks[0][0] != 'old': sys.exit('VARIANTS must start with "@@ old" and hold at least one variant')
old = blocks[0][1]
orig = open(path).read()
if orig.count(old) != 1: sys.exit('the "old" block occurs %d times in %s (must be once)' % (orig.count(old), path))

def run(label, text):
    open(path, 'w').write(orig.replace(old, text))
    out = subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', name], capture_output=True, text=True, cwd=ROOT).stdout
    head = next((l for l in out.splitlines() if 'EXACT/CALLS' in l or 'COMPILE FAILED' in l), out.strip()[:120])
    m = re.search(r'(\d+) functions, (\d+) EXACT/CALLS, (\d+) to fix', head)
    whole = 'WHOLE' if re.search(r'^WHOLE', out, re.M) else ''
    print('%-28s %s %s' % (label[:28], ('%s/%s exact, %s to fix' % (m.group(2), m.group(1), m.group(3))) if m else head, whole))
    if show:
        for l in out.splitlines():
            if re.search(show, l) and re.search(r'\s(DIFF|UNPLACED|EXACT|CALLS)\s', l): print('    ' + l[:170])

try:
    for label, text in blocks: run(label, text)
finally:
    final = dict(blocks).get(keep) if keep else None
    open(path, 'w').write(orig.replace(old, final) if final is not None else orig)
    subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', name], capture_output=True, cwd=ROOT)  # object = file again
    print('left %s %s' % (os.path.relpath(path, ROOT), 'with variant ' + keep if final is not None else 'as it was'))
