#!/usr/bin/env python3
"""member_rename.py - rename members of ONE class in recon/ sources when other classes use the same stand-in names.

usage (repo root):
  python3 -I scripts/member_rename.py CLASS --obj REGEX OLD=NEW [OLD=NEW ...] [--files F.cpp ...] [--apply]
  CLASS    the class whose members are renamed (Pilot)
  --obj    a regex (case-blind) for the object expressions that are this class, e.g. 'pilot|^p$|pilotsA' : `X->old`, `X.old`
           is renamed when X matches; X is the identifier (with an index) just before the arrow or dot
  --files  the sources to edit (default: every recon .cpp that names an OLD word; notes/ and tools_*/ copies are left out)
  --apply  write the files; without it, print what would change and every use it cannot place
What is renamed: an OLD word (a) unqualified inside a member function of CLASS (the last definition line at column 0 that names
`CLASS::`), (b) after `X->` or `X.` when X matches --obj, (c) `CLASS::OLD`. Everything else that names an OLD word is printed
as UNPLACED (comments are left alone and not printed). The header is not edited: rename the members there by hand, with a
was-comment and a placeholder_names.csv row.
The tool is not the gate: the compiler is. With the old names gone from the header, a use sent to the wrong class, or one left
behind, does not compile; `.venv/bin/python -I scripts/header_change.py HEADER` must say `same` for every includer, then
`tools/check_state --full`.
Gate (2026-11-28, first use: Pilot 12 and Campaign 12 renames of SaveGame.h, WORK_PACKAGES §4a; one round): 415 uses in 20
files renamed, 6 UNPLACED (all Campaign::operator='s `o.`, right for the Campaign pass) plus ShellState::flag30 (another class,
rightly left); header_change.py: 46 includers same, 0 FAILS, 0 CHANGED.
MISSED in that round: vehCustController_p.h holds a reduced second copy of `class Campaign`; its two users compiled against it
and failed only in check_state --full. So the tool now prints every `class CLASS` / `struct CLASS` definition in recon/include:
rename the members in each, and give header_change.py all of those headers.
"""
import sys, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RECON = os.path.join(ROOT, 'recon')
a = sys.argv[1:]
cls = a.pop(0)
obj = re.compile(a[a.index('--obj') + 1], re.I); del a[a.index('--obj'):a.index('--obj') + 2]
apply = '--apply' in a; a = [x for x in a if x != '--apply']
files = []
if '--files' in a:
    i = a.index('--files'); files = a[i + 1:]; a = a[:i]
pairs = dict(x.split('=', 1) for x in a)
WORD = re.compile(r'\b(' + '|'.join(map(re.escape, pairs)) + r')\b')
if not files:
    for dp, dn, fn in os.walk(RECON):
        rel = os.path.relpath(dp, RECON)
        if rel.startswith(('notes', 'include')) or any(p.startswith('tools_') for p in rel.split(os.sep)) or '.git' in rel:
            continue
        for f in fn:
            if f.endswith('.cpp'):
                p = os.path.join(dp, f)
                if WORD.search(open(p, encoding='latin-1').read()):
                    files.append(p)
DEF = re.compile(r'^[A-Za-z_].*?\b(\w+)::~?\w+\s*\(')
ACCESS = re.compile(r'([A-Za-z_]\w*(?:\[[^\]]*\])?)\s*(->|\.)\s*$')
total, unplaced = 0, []
for p in sorted(files):
    src = open(p, encoding='latin-1').read().split('\n')
    scope, changed = None, 0
    for n, line in enumerate(src):
        m = DEF.match(line)
        if m and not line.rstrip().endswith(';'):
            scope = m.group(1)
        code, sep, comment = line.partition('//')
        out, pos = [], 0
        for w in WORD.finditer(code):
            before = code[:w.start()]
            am = ACCESS.search(before)
            if before.endswith(cls + '::'):
                ok = True
            elif am:
                ok = bool(obj.search(am.group(1)))
                if not ok:
                    unplaced.append((p, n + 1, f'{am.group(1)}{am.group(2)}{w.group(1)}', line.strip()))
            else:
                ok = scope == cls
                if not ok:
                    unplaced.append((p, n + 1, f'{w.group(1)} (scope {scope})', line.strip()))
            out.append(code[pos:w.start()]); out.append(pairs[w.group(1)] if ok else w.group(1)); pos = w.end()
            if ok:
                changed += 1
        out.append(code[pos:])
        src[n] = ''.join(out) + sep + comment
    if changed:
        total += changed
        print(f'  {changed:3d} renamed  {os.path.relpath(p, ROOT)}')
        if apply:
            open(p, 'w', encoding='latin-1', newline='').write('\n'.join(src))
defs = []
for dp, dn, fn in os.walk(os.path.join(RECON, 'include')):
    for f in fn:
        q = os.path.join(dp, f)
        for k, l in enumerate(open(q, encoding='latin-1')):
            if re.match(r'\s*(class|struct)\s+' + re.escape(cls) + r'\b[^;]*$', l):
                defs.append(f'{os.path.relpath(q, ROOT)}:{k + 1}')
print(f'definitions of {cls} in recon/include ({len(defs)}; rename in each, pass each to header_change.py): ' + ', '.join(defs))
print(f'{total} uses renamed in {len(files)} files' + ('' if apply else ' (dry run: --apply writes)'))
for p, n, what, line in unplaced:
    print(f'  UNPLACED {os.path.relpath(p, ROOT)}:{n}  {what}   | {line[:110]}')
