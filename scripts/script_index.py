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
def needs_venv(p, _memo={}):
    """True when the script cannot start without capstone: it imports capstone at module level, directly or through one of our own
    modules beside it (scripts/NAME.py). An import inside a module-level `try` counts when a handler exits or raises (delink.py);
    imports inside a function or an `if`, or in a `try` that carries on, are optional or lazy and not counted.
    Made 2026-11-26 after blockmap.py failed under `python3 -I` with ModuleNotFoundError. Scored that day, 12 of 12: marked: blockmap
    (failed without the venv), retdis, funcdiff, objdis (ran under it), delink, delink_retail (docstring: "Needs capstone"); unmarked:
    session_start, status_update, relink_triage, exchange_check, held_twice, recon_build (all ran under `python3 -I`)."""
    if p in _memo: return _memo[p]
    _memo[p] = False                                        # stops import cycles
    try: tree = ast.parse(open(p, errors='replace').read())
    except (OSError, SyntaxError): return False
    def fatal(h): return any(isinstance(x, ast.Raise) or (isinstance(x, ast.Call) and getattr(x.func, 'attr', getattr(x.func, 'id', '')) == 'exit') for x in ast.walk(h))
    body = list(tree.body)
    for n in tree.body:
        if isinstance(n, ast.Try) and any(fatal(h) for h in n.handlers): body += n.body
    mods = []
    for n in body:
        if isinstance(n, ast.Import): mods += [a.name.split('.')[0] for a in n.names]
        elif isinstance(n, ast.ImportFrom) and n.module: mods.append(n.module.split('.')[0])
    d = os.path.dirname(p)
    r = 'capstone' in mods or any(needs_venv(os.path.join(d, m + '.py')) for m in mods if os.path.isfile(os.path.join(d, m + '.py')))
    _memo[p] = r
    return r
groups = [('scripts/ (run from the repo root unless the docstring says `work/`)', sorted(glob.glob('scripts/*.py'))),
          ('scripts/probes/ (experiment harnesses; see scripts/probes/README.md)', sorted(p for p in glob.glob('scripts/probes/*') if not p.endswith(('README.md', '__pycache__')))),
          ('tools/ (toolchain wrappers and checks)', sorted(p for p in glob.glob('tools/*') if os.path.isfile(p) and not p.endswith('.txt')))]
o = ['# Tool index (written by `python3 -I scripts/script_index.py`; do not edit by hand)', '',
     'One line per tool: the first sentence of its docstring. Usage is in each docstring (`sed -n 1,15p scripts/NAME.py`); how the tools',
     'fit together is in `docs/HARNESS.md` (by section) and the skills. Search this file, do not read it whole.',
     '**Almost no tool takes `--help`:** the first argument is usually a path, and 13 tools would write a file or folder named `--help`.',
     '**`[venv]`** at the end of a line: the tool imports capstone (itself or through one of our modules): run it with `.venv/bin/python -I`,',
     'not `python3 -I` (which ends in `ModuleNotFoundError: No module named \'capstone\'`).', '']
missing = []
for title, files in groups:
    o += ['## ' + title]
    for p in files:
        d = desc(p)
        if not d: missing.append(p)
        o.append('- `%s`: %s%s' % (os.path.basename(p), d or '(no description)', ' [venv]' if p.endswith('.py') and needs_venv(p) else ''))
    o.append('')
if missing: o += ['## Without a description (add a docstring)', ', '.join('`%s`' % m for m in missing), '']
open('docs/TOOL_INDEX.md', 'w').write('\n'.join(o))
print('docs/TOOL_INDEX.md: %d tools, %d without a description' % (sum(len(f) for _, f in groups), len(missing)))
