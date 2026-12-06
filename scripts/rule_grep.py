#!/usr/bin/env python3
"""Where a rule's key phrase is stated: every file an agent or the lead reads as a rule (skills, agent files, workflows, CLAUDE.md, docs), so a corrected line reaches all of them in the same commit.

usage (repo root): python3 -I scripts/rule_grep.py PHRASE [PHRASE2 ...] [--all]
  PHRASE  a regular expression, case-insensitive (several: a line must hold ALL of them)
  --all   also the history files (docs/PROGRESS_LOG.md, docs/RULES_HISTORY.md, docs/EXCHANGE_NOTES.md, recon/notes/): left out by
          default because they record what was said then and are not corrected
Why (189th, 2026-12-06): WORK_PACKAGES S3 corrected "register-only differences never move" on 2026-12-04; starsiege-only/SKILL.md and
agents/matcher.md kept the old line for two days and three waves were briefed with it. scripts/doc_refs.py checks references, not
statements. Use: when a rule line changes, run this on its key phrase BEFORE the commit and correct every hit.
Prints `file:line: text` (cut at 200 characters), then one line: files searched, hits, what was left out.
Gate (2026-12-06, one round): `rule_grep.py register-only` lists the two files that were stale in the 189th (.claude/skills/starsiege-only/SKILL.md,
.claude/agents/matcher.md) and the place that had been corrected (docs/WORK_PACKAGES.md): 3 of 3.
"""
import sys, re, os, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def main(a):
    if not a or a[0] in ('-h', '--help'): print(__doc__); return 0
    alle = '--all' in a; pats = [re.compile(x, re.I) for x in a if x != '--all']
    files = ['CLAUDE.md'] + sorted(glob.glob('.claude/skills/**/*.md', root_dir=ROOT, recursive=True)) + sorted(glob.glob('.claude/agents/*.md', root_dir=ROOT)) \
        + sorted(glob.glob('.claude/workflows/*.js', root_dir=ROOT)) + sorted(glob.glob('docs/*.md', root_dir=ROOT))
    hist = ['docs/PROGRESS_LOG.md', 'docs/RULES_HISTORY.md', 'docs/EXCHANGE_NOTES.md']
    if alle: files += sorted(glob.glob('recon/notes/**/*.md', root_dir=ROOT, recursive=True)) + sorted(glob.glob('recon/notes/*.js', root_dir=ROOT))
    else: files = [f for f in files if f not in hist]
    hits = 0; unread = 0
    for f in files:
        try: lines = open(os.path.join(ROOT, f), encoding='utf-8', errors='replace').read().split('\n')
        except OSError: unread += 1; continue
        for i, l in enumerate(lines, 1):
            if all(p.search(l) for p in pats):
                m = pats[0].search(l); s = max(0, m.start() - 80)
                print('%s:%d: %s' % (f, i, l[s:s + 200].strip())); hits += 1
    print('%d files searched, %d hits; left out: %s; unreadable %d; scripts\' docstrings and tables are not searched' % (
        len(files), hits, 'nothing' if alle else 'the history files (--all)', unread))
    return 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
