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
            A variant can change more files (a declaration in a header together with its definition): after the blocks
            for FILE, a line `@@@ recon/include/X.h` starts the blocks for that file, again `@@ old` first and then the
            labels it takes part in. Blocks with the same label are applied together; a file without a block for a label
            keeps its old text for that variant.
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

files = [[path, []]]                                                  # [[file, [(label, text)]]]: the FILE argument, then each `@@@ FILE`
cur = None
for line in open(vfile, encoding='latin-1').read().split('\n'):
    if line.startswith('@@@ '):
        f = line[4:].strip(); files.append([os.path.join(ROOT, f) if not os.path.isabs(f) else f, []]); cur = None
    elif line.startswith('@@ '):
        cur = [line[3:].strip(), []]; files[-1][1].append(cur)
    elif cur is not None: cur[1].append(line)
files = [(f, [(lab, '\n'.join(b).strip('\n')) for lab, b in bl]) for f, bl in files]
labels = []
orig, olds = {}, {}
for f, bl in files:
    if len(bl) < 1 or bl[0][0] != 'old': sys.exit('%s: its blocks must start with "@@ old"' % os.path.relpath(f, ROOT))
    orig[f] = open(f, encoding='latin-1').read(); olds[f] = bl[0][1]
    if orig[f].count(olds[f]) != 1: sys.exit('the "old" block occurs %d times in %s (must be once)' % (orig[f].count(olds[f]), f))
    labels += [lab for lab, _ in bl if lab not in labels]
if len(labels) < 2: sys.exit('VARIANTS must hold "@@ old" and at least one variant')

def apply(label):
    """write every file with its text for this variant (a file without a block of that label keeps its old text)"""
    for f, bl in files:
        text = dict(bl).get(label) if label else None
        open(f, 'w', encoding='latin-1').write(orig[f].replace(olds[f], text) if text is not None else orig[f])

def run(label):
    apply(label)
    out = subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', name], capture_output=True, text=True, cwd=ROOT).stdout
    head = next((l for l in out.splitlines() if 'EXACT/CALLS' in l or 'COMPILE FAILED' in l), out.strip()[:120])
    m = re.search(r'(\d+) functions, (\d+) EXACT/CALLS, (\d+) to fix', head)
    whole = 'WHOLE' if re.search(r'^WHOLE', out, re.M) else ''
    print('%-28s %s %s' % (label[:28], ('%s/%s exact, %s to fix' % (m.group(2), m.group(1), m.group(3))) if m else head, whole))
    if show:
        for l in out.splitlines():
            if re.search(show, l) and re.search(r'\s(DIFF|UNPLACED|EXACT|CALLS)\s', l): print('    ' + l[:170])

try:
    for label in labels: run(label)
finally:
    final = keep if keep in labels else None
    apply(final)
    subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', name], capture_output=True, cwd=ROOT)  # object = file again
    print('left %s %s' % (', '.join(os.path.relpath(f, ROOT) for f, _ in files), 'with variant ' + keep if final is not None else 'as it was'))
