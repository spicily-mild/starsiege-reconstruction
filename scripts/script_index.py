#!/usr/bin/env python3
"""Rewrite docs/TOOL_INDEX.md: every script, probe and tool wrapper with the first sentence of its docstring (or first comment).
usage (repo root): python3 -I scripts/script_index.py      Find a tool with `grep -i WORD docs/TOOL_INDEX.md` before writing a new one.
Run at each handoff (skill handoff, step 0). Tools without a description are listed at the end: give them a docstring.
Made 2026-11-20 (eighteenth session) so that CLAUDE.md need not carry a growing tool list (scripts/toolbin_index.py is something else:
the index of engine source files inside the Dynamix tool binaries)."""
import ast, glob, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
def desc(p):
    if os.path.isdir(p):                                   # a probe folder: its README, else its first script with a description (2026-11-21)
        for q in sorted(glob.glob(p + '/README*')) + sorted(glob.glob(p + '/*.py')) + sorted(glob.glob(p + '/*.sh')):
            d = desc(q)
            if d: return d
        return ''
    try: t = open(p, errors='replace').read()
    except (OSError, IsADirectoryError): return ''
    d = ''
    if p.endswith('.py'):
        try: d = ast.get_docstring(ast.parse(t)) or ''
        except SyntaxError: d = ''
    if not d: d = ' '.join(l.lstrip('#/ ').strip() for l in t.splitlines()[0:6] if l.startswith(('#', '//')) and not l.startswith('#!'))   # line 1 too (2026-11-21)
    d = ' '.join(d.split()); m = re.match(r'(.{20,}?[.:])(\s|$)', d)
    return (m.group(1) if m else d)[:230].rstrip(':')
groups = [('scripts/ (run from the repo root unless the docstring says `work/`)', sorted(glob.glob('scripts/*.py'))),
          ('scripts/probes/ (experiment harnesses; see scripts/probes/README.md)', sorted(p for p in glob.glob('scripts/probes/*') if not p.endswith(('README.md', '__pycache__')))),
          ('tools/ (toolchain wrappers and checks)', sorted(p for p in glob.glob('tools/*') if os.path.isfile(p) and not p.endswith('.txt')))]
o = ['# Tool index (written by `python3 -I scripts/script_index.py`; do not edit by hand)', '',
     'One line per tool: the first sentence of its docstring. Usage is in each docstring (`sed -n 1,15p scripts/NAME.py`); how the tools',
     'fit together is in `docs/HARNESS.md` (by section) and the skills. Search this file, do not read it whole.',
     '**Almost no tool takes `--help`:** the first argument is usually a path, and 13 tools would write a file or folder named `--help`.', '']
missing = []
for title, files in groups:
    o += ['## ' + title]
    for p in files:
        d = desc(p)
        if not d: missing.append(p)
        o.append('- `%s`: %s' % (os.path.basename(p), d or '(no description)'))
    o.append('')
if missing: o += ['## Without a description (add a docstring)', ', '.join('`%s`' % m for m in missing), '']
open('docs/TOOL_INDEX.md', 'w').write('\n'.join(o))
print('docs/TOOL_INDEX.md: %d tools, %d without a description' % (sum(len(f) for _, f in groups), len(missing)))
