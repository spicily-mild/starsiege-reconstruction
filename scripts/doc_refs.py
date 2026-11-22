#!/usr/bin/env python3
"""Stale references in the instruction files: every file a skill, an agent page or a current doc names must exist.
usage: python3 -I scripts/doc_refs.py [FILE...] [--all] [--selftest]
  no FILE: CLAUDE.md, the current docs (STATUS, WORK_PACKAGES, COLLABORATION, NEXT_SESSION_PROMPT, PRESERVATION_PLAN, HARNESS,
  HANDOFF_MATCHING, EXCHANGE_README), .claude/skills, .claude/agents, .claude/workflows, tools/agent_kit. Not PROGRESS_LOG and
  HANDOFF.md (history). --all also checks names under work/, data/, ghidra/, tribes/ (git-ignored; normally skipped).
It reads the `backticked` spans. A span with a folder (scripts/x.py, docs/X.md, tables/x.csv, tools/x, .claude/..., recon/...) must
exist from the repo root (class PATH). A bare tool name (x.py, x.sh) must exist in scripts/, scripts/probes/, tools/, a skill folder,
the exchange folder or another project's scripts (class TOOL). A bare X.md / x.csv / x.js is looked for in docs/, tables/, the repo
root, .claude/, the exchange folder and the other projects (class FILE; weaker: such a name can be a file that is yet to be made).
Placeholders (<x>, NAME, *, ..., YYYY, a bare .csv name in capitals such as LIST.csv) are skipped; a path that exists in another
project's folder instead of ours (scripts/ss.py of the scripting project) counts as found. One line per missing name: class, name, the files that name it.
Why: the skills and pages are what a new session or a cheap agent follows; a tool that was renamed or never written costs it a
failed command and a search (2026-11-22: WORK_PACKAGES named scripts/status_overlaps.py, a tool that is only planned).
Gate (owner's rule for tools), measured 2026-11-22, two rounds: --selftest plants 12 broken and 12 good references: 12 of 12
found, 0 of 12 good ones flagged. Live files (26 read): round 1 gave 11 lines, 5 of them false (4 argument names in capitals,
1 path of another project); round 2 (those two rules) gives 6, read by hand: 3 stale (tools/tool_compare.py: the tool is in
scripts/; scripts/status_overlaps.py: planned, never written; tables/inbox_index.csv: the index is under data/), 2 named before
they exist on purpose (docs/START_HERE.md of package Z1, capture_manifest.csv of the exchange), 1 false (functions.csv, a work/
file named without its folder). So: a hint list to read, about half of it stale names; not a check_state step.
"""
import os, re, sys, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
X = '/mnt/c/starsiege_exchange'
OTHERS = ('/home/olli/claude/starsiege-lab', '/home/olli/claude/starsiege-scripting/starsiege', '/home/olli/claude/starsiege-preservation')
DIRS = r'(?:\.claude|docs|scripts|tables|tools|recon|work|data|tribes|ghidra)'
PATH = re.compile(r'(?<![\w/.~$\\-])(' + DIRS + r'/[\w./+\-]+)')
BARE = re.compile(r'(?<![\w/.\\-])([\w\-]+\.(?:py|sh|md|csv|js))\b')
SKIP = re.compile(r'[<>*]|\.\.\.|NAME|YYYY|NN\b|XXX|\bFILE\b')
def default_files():
    f = ['CLAUDE.md'] + ['docs/%s.md' % n for n in ('STATUS', 'WORK_PACKAGES', 'COLLABORATION', 'NEXT_SESSION_PROMPT', 'PRESERVATION_PLAN', 'HARNESS', 'HANDOFF_MATCHING', 'EXCHANGE_README')]
    for pat in ('.claude/skills/*/*.md', '.claude/agents/*.md', '.claude/workflows/*.js', 'tools/agent_kit/skills/*/*.md'): f += sorted(glob.glob(os.path.join(ROOT, pat)))
    return [x if os.path.isabs(x) else os.path.join(ROOT, x) for x in f]
_names = None
def names():                     # every file name findable for a bare reference
    global _names
    if _names is None:
        _names = set()
        for top in [ROOT + '/' + d for d in ('scripts', 'tools', 'docs', 'tables', '.claude')] + [X] + [o + '/' + d for o in OTHERS for d in ('scripts', 'docs', 'handover', 'for_lab', '.claude')] + list(OTHERS):
            if top in OTHERS: _names.update(n.lower() for n in os.listdir(top)) if os.path.isdir(top) else None; continue
            for dd, ds, fs in os.walk(top):
                ds[:] = [d for d in ds if d not in ('__pycache__', '.git', 'picks', 'node_modules')]
                _names.update(n.lower() for n in fs)
        _names.update(n.lower() for n in os.listdir(ROOT))
    return _names
def refs(text):
    for span in re.findall(r'`([^`\n]+)`', text):
        if SKIP.search(span): continue
        taken = set()
        for m in PATH.finditer(span):
            p = m.group(1).rstrip('.,;:)'); taken.add(os.path.basename(p)); yield 'PATH', p
        for m in BARE.finditer(span):
            if m.group(1) not in taken and '/' not in span[max(0, m.start() - 1):m.start()] and not (m.group(1).endswith('.csv') and m.group(1)[:-4].isupper()): yield ('TOOL' if m.group(1).endswith(('.py', '.sh')) else 'FILE'), m.group(1)
def missing(kind, name, every):
    if kind == 'PATH':
        if not every and name.split('/')[0] in ('work', 'data', 'tribes', 'ghidra'): return False
        if name.startswith('recon/') and not os.path.isdir(ROOT + '/recon'): return False
        return not any(os.path.exists(os.path.join(r, name.rstrip('/'))) for r in (ROOT,) + OTHERS)
    return name.lower() not in names()
def check(files, every=False):
    out = {}
    for f in files:
        try: text = open(f, encoding='utf-8', errors='replace').read()
        except OSError: print('cannot read', f); continue
        for kind, name in set(refs(text)):
            if missing(kind, name, every): out.setdefault((kind, name), []).append(os.path.relpath(f, ROOT))
    return out
def selftest():
    import tempfile
    bad = ['scripts/no_such_tool.py', 'docs/NO_SUCH.md', 'tables/no_such.csv', 'tools/no_such_wrapper', '.claude/skills/nope/SKILL.md', 'scripts/probes/no_probe.py',
           'no_such_bare_tool.py', 'no_such_script.sh', 'NO_SUCH_DOC.md', 'no_such_table.csv', 'docs/WORK_PACKAGE.md', 'scripts/exchange_chek.py']
    good = ['scripts/doc_refs.py', 'docs/STATUS.md', 'tables/match_status.csv', 'tools/check_state', '.claude/skills/handoff/SKILL.md', 'scripts/probes/README.md',
            'gfn.py', 'backup_repos.sh', 'STATUS.md', 'class_runs.csv', 'work/check_full.log', 'scripts/<name>.py']
    with tempfile.NamedTemporaryFile('w', suffix='.md', delete=False, encoding='utf-8') as t:
        t.write('\n'.join('run `%s` now (`python3 -I %s --x`)' % (b, b) for b in bad + good)); p = t.name
    got = {n for (k, n) in check([p])}; os.unlink(p)
    print('selftest: %d of %d broken found, %d of %d good flagged' % (len(got & set(bad)), len(bad), len(got & set(good)), len(good)))
    return 0 if got == set(bad) else 1
def main():
    a = sys.argv[1:]
    if '--selftest' in a: return selftest()
    files = [x for x in a if not x.startswith('--')] or default_files()
    out = check(files, '--all' in a)
    for (kind, name), fs in sorted(out.items()): print('%-4s %-46s %s' % (kind, name, ', '.join(sorted(set(fs)))[:150]))
    print('%d files read, %d missing names (PATH %d, TOOL %d, FILE %d)' % (len(files), len(out), *[sum(k == c for k, _ in out) for c in ('PATH', 'TOOL', 'FILE')]))
    return 0
sys.exit(main())
