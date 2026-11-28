#!/usr/bin/env python3
"""Rewrite the figures block of docs/STATUS.md from the tools' own output, so no number is retyped.

usage (repo root): python3 -I scripts/status_update.py [--check]
  The block is the text between `<!-- figures:begin -->` and `<!-- figures:end -->` (created on the first run from the
  old `Figures (...)` bullet list). It holds, verbatim: every line of scripts/status_figures.py except the two git lines
  (they change with the commit that records them), and the `fully inside` line of scripts/reloc_pages.py.
  --check: do not write; exit 1 if the block in STATUS differs from what the tools print now (for the handoff routine).
  Run it after a passing `tools/check_state --full` (the figures describe the last relink) and before committing."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def run(*a):
    r = subprocess.run(a, capture_output=True, text=True, cwd=ROOT); return (r.stdout or r.stderr).strip()
fig = [re.sub(r' \| swaps\.txt (equals|differs from) the last commit.*', '', l)        # that clause flips with every commit
       for l in run('python3', '-I', 'scripts/status_figures.py').splitlines() if not l.startswith('git ')]
rel = [l.strip() for l in run(ROOT + '/.venv/bin/python', '-I', 'scripts/reloc_pages.py').splitlines() if 'fully inside' in l]
block = '<!-- figures:begin -->\n' + 'Figures (written by `python3 -I scripts/status_update.py`; do not edit by hand):\n' + \
        '\n'.join('- ' + l for l in fig + ['reloc ' + ' '.join(l.split()) for l in rel]) + '\n<!-- figures:end -->'
p = ROOT + '/docs/STATUS.md'; t = open(p).read()
m = re.search(r'<!-- figures:begin -->.*?<!-- figures:end -->', t, re.S)
if not m:                                              # first run: replace the old hand-kept list
    m = re.search(r'^Figures \(.*?\n(?:- .*\n)+', t, re.M)
    if not m: sys.exit('no figures block in docs/STATUS.md: add the two marker lines where it should go')
    block += '\n'
def warn(t):                                           # handoff checks (eighteenth session): length, answered questions
    n = len(t.splitlines())
    if n > 66: print('WARNING: docs/STATUS.md has %d lines (rule: about 60): move older paragraphs to PROGRESS_LOG.md' % n)
    if len(t.encode()) > 9000: print('WARNING: docs/STATUS.md is %d bytes (rule since 2026-11-23: under 9000; every session reads it whole): '
                                     'move done lists and old decisions to PROGRESS_LOG.md' % len(t.encode()))
    b = len(t.encode())        # working target 8000, limit 9000 (2026-11-28: at a 9000 target the file sat 32 B under it and 37 trim commits followed in six days)
    print('docs/STATUS.md: %d B (target 8000, limit 9000: %d left), %d lines%s' % (b, 9000 - b, n,
          '' if b <= 8000 else '  OVER THE TARGET: at this handoff move done items out of "Next" (it holds open work only) to PROGRESS_LOG.md'))
    q = re.search(r'\*\*Pending owner questions[^*]*\*\*(.*?)\*\*Owner reminders', t, re.S)
    if q and re.search(r'ANSWERED|DONE', q.group(1)): print('WARNING: answered questions are still in "Pending owner questions": remove them')
if '--check' in sys.argv:
    warn(t)
    same = m.group() == block
    print('STATUS figures are current' if same else 'STATUS figures are OUT OF DATE: run python3 -I scripts/status_update.py')
    sys.exit(0 if same else 1)
open(p, 'w').write(t[:m.start()] + block + t[m.end():]); warn(t[:m.start()] + block + t[m.end():])
print(block)
try: print(run('python3', '-I', 'scripts/session_review.py', '--now').strip())      # 2026-11-23: this runs after every result, the moment to judge a /clear
except Exception: pass
