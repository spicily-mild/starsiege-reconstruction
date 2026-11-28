"""try_variants.py - try several spellings of one snippet of a run's file (or of a header in include/) and run check_run.py after each:
one summary line per variant. For the Borland code-generation puzzles (which cast, temporary, declaration or statement order gives
the retail bytes), instead of editing and rebuilding by hand.

usage (from the package folder):
  python tools/try_variants.py RUN FILE VARIANTS --exe PATH [--bcc PATH] [--tribes DIR] [--keep LABEL] [--show REGEX]
  RUN       the run folder under runs/ (OR-003 ...)
  FILE      the file to edit: runs/RUN/code/X.cpp or include/X.h (a header change reaches every file that includes it)
  VARIANTS  a text file in blocks; the first block is the snippet as it is now in FILE (it must occur exactly once):
              @@ old
              <current text>
              @@ <label>
              <replacement text>
              @@ <label 2>
              ...
            More files in one variant (a declaration in a header with its definition): after the blocks for FILE, a line
            `@@@ include/X.h` starts the blocks of that file, again `@@ old` first, then the labels it takes part in.
  --keep L  leave variant L applied at the end (default: every file gets its original text back, also on an error or Ctrl+C)
  --show R  also print the check_run rows that match regex R (e.g. the function name)
Other options are passed to check_run.py. Written for the package after the project's own try_variants.py."""
import os, re, subprocess, sys
PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
opt = lambda k: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else None
keep, show = opt('--keep'), opt('--show')
WITH_VALUE = ('--keep', '--show', '--exe', '--bcc', '--tribes', '--bc5-dir')
argv = sys.argv[1:]; pos, passthru = [], []
i = 0
while i < len(argv):
    a = argv[i]
    if a in WITH_VALUE:
        if a not in ('--keep', '--show'): passthru += argv[i:i + 2]
        i += 2; continue
    if a.startswith('--'): passthru.append(a); i += 1; continue
    pos.append(a); i += 1
if len(pos) != 3: sys.exit(__doc__)
run, path, vfile = pos
path = path if os.path.isabs(path) else os.path.join(PKG, path)

files = [[path, []]]; cur = None
for line in open(vfile, encoding='latin-1').read().split('\n'):
    if line.startswith('@@@ '):
        f = line[4:].strip(); files.append([f if os.path.isabs(f) else os.path.join(PKG, f), []]); cur = None
    elif line.startswith('@@ '):
        cur = [line[3:].strip(), []]; files[-1][1].append(cur)
    elif cur is not None: cur[1].append(line)
files = [(f, [(lab, '\n'.join(b).strip('\n')) for lab, b in bl]) for f, bl in files]
labels, orig, olds = [], {}, {}
for f, bl in files:
    if not bl or bl[0][0] != 'old': sys.exit('%s: its blocks must start with "@@ old"' % f)
    orig[f] = open(f, encoding='latin-1').read(); olds[f] = bl[0][1]
    if orig[f].count(olds[f]) != 1: sys.exit('the "old" block occurs %d times in %s (must be once)' % (orig[f].count(olds[f]), f))
    labels += [lab for lab, _ in bl if lab not in labels]
if len(labels) < 2: sys.exit('VARIANTS must hold "@@ old" and at least one variant')

def apply(label):
    for f, bl in files:
        text = dict(bl).get(label) if label else None
        open(f, 'w', encoding='latin-1', newline='').write(orig[f].replace(olds[f], text) if text is not None else orig[f])

def run_one(label):
    apply(label)
    out = subprocess.run([sys.executable, os.path.join(PKG, 'tools', 'check_run.py'), run] + passthru, capture_output=True, text=True, cwd=PKG).stdout
    head = next((l for l in out.splitlines() if 'EXACT/CALLS' in l or 'COMPILE FAILED' in l), out.strip()[:120])
    m = re.search(r'(\d+) functions, (\d+) EXACT/CALLS, (\d+) to fix', head)
    goal = next((l for l in out.splitlines() if l.startswith('GOAL')), '')
    print('%-28s %s  %s' % (label[:28], ('%s/%s exact, %s to fix' % (m.group(2), m.group(1), m.group(3))) if m else head, goal[:80]))
    if show:
        for l in out.splitlines():
            if re.search(show, l) and re.search(r'\s(DIFF|UNPLACED|EXACT|CALLS)\s', l): print('    ' + l[:170])

try:
    for label in labels: run_one(label)
finally:
    final = keep if keep in labels else None
    apply(final)
    print('left %s %s' % (', '.join(os.path.relpath(f, PKG) for f, _ in files), 'with variant ' + keep if final is not None else 'as it was'))
