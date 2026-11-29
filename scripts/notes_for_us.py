#!/usr/bin/env python3
"""Notes addressed to the reconstruction in the other three drops that carry no request id, and whether we acknowledged them.

usage: python3 -I scripts/notes_for_us.py [X] [--sync] [--all] [--brief]
  X        the exchange folder (default /mnt/c/starsiege_exchange)
  --sync   append every note not yet in tables/notes_acknowledged.csv as a row with an empty `answer` (then fill it in)
  --all    list every note found, not only the open ones
  --brief  one summary line and at most 8 open notes (for session_start.py)
Why (owner, 2026-11-28; N-049): requests are listed by id at session start, but a note without one reached us only as a changed
file and was marked read with it; the archive's note of 2026-11-23 on extract_vol.py went unanswered for five days.

What counts as a note for us:
  - a markdown heading (## and deeper) in from_archive/docs/answers.md, from_lab/LAB_NOTES.md, from_scripting/REQUESTS.md, or
    a line in from_scripting/REQUESTS.md that starts with a bold note (`**Notes of ...`, `**For the reconstruction ...`);
  - whose text (a bold note: its first 400 characters) names the reconstruction, "all three" or "for all";
  - that is not the section of a request (it starts, after an optional date, with an id R-/A-/L-/S-nnn: exchange_check.py
    follows those). Notes about our N-notes ("N-036 read") are kept: they may hold a question.
The key of a note is its project plus its heading text without markdown, lower case, at most 120 characters (no line numbers,
so it survives the file growing). tables/notes_acknowledged.csv: project, file, key, answer, date. An empty answer = open.
`answer` names where we answered (an N-note, a REQUESTS line, a doc) or says why none is needed ("record only: ...").
Gate (2026-11-28): before N-050 was recorded it listed the archive's 2026-11-23 extract_vol.py note as open (STATUS item 0c).
"""
import sys, os, re, csv

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'tables', 'notes_acknowledged.csv')
FIELDS = ['project', 'file', 'key', 'answer', 'date']
args = [a for a in sys.argv[1:] if not a.startswith('--')]
X = args[0] if args else '/mnt/c/starsiege_exchange'
FILES = [('archive', 'from_archive/docs/answers.md'), ('lab', 'from_lab/LAB_NOTES.md'),
         ('scripting', 'from_scripting/REQUESTS.md')]
FOR_US = re.compile(r'reconstruction|all three|for all\b', re.I)
REQ_SECTION = re.compile(r'^(?:\d{4}-\d\d-\d\d(?: \([^)]*\))?\s+)?(?:Note on )?(?:[RALS]-\d{3})', re.I)
BOLD_NOTE = re.compile(r'^\*\*(notes? |for the reconstruction|for all)', re.I)


def norm(t):
    t = re.sub(r'[*`#]', '', t)
    return re.sub(r'\s+', ' ', t).strip().lower()[:120]


def notes():
    out = []
    for proj, rel in FILES:
        p = os.path.join(X, rel)
        try:
            lines = open(p, encoding='utf-8', errors='replace').read().split('\n')
        except OSError as e:
            print(f'cannot read {p}: {e}'); continue
        for n, line in enumerate(lines, 1):
            if line.startswith('##'):
                text = line.lstrip('#').strip()
            elif proj == 'scripting' and BOLD_NOTE.match(line):
                text = line[2:line.find('**', 2)] if line.find('**', 2) > 0 else line
            else:
                continue
            names_us = FOR_US.search(text) or (not line.startswith('##') and FOR_US.search(line[:400]))
            if not names_us or REQ_SECTION.match(text.replace('**', '')):
                continue
            out.append({'project': proj, 'file': rel, 'line': n, 'key': norm(text), 'text': text})
    return out


def load():
    if not os.path.exists(TABLE):
        return []
    return list(csv.DictReader(open(TABLE, newline='', encoding='utf-8')))


found, rows = notes(), load()
have = {(r['project'], r['key']): r for r in rows}
if '--sync' in sys.argv:
    added = [f for f in found if (f['project'], f['key']) not in have]
    for f in added:
        r = {'project': f['project'], 'file': f['file'], 'key': f['key'], 'answer': '', 'date': ''}
        rows.append(r); have[(f['project'], f['key'])] = r
    with open(TABLE, 'w', newline='', encoding='utf-8') as fh:
        w = csv.DictWriter(fh, FIELDS); w.writeheader(); w.writerows(rows)
    print(f'--sync: {len(added)} rows added to {os.path.relpath(TABLE, ROOT)}')
open_ = [f for f in found if not have.get((f['project'], f['key']), {}).get('answer', '').strip()]
gone = [r for r in rows if (r['project'], r['key']) not in {(f['project'], f['key']) for f in found}]
by = {}
for f in found:
    by.setdefault(f['project'], [0, 0]); by[f['project']][0] += 1
    by[f['project']][1] += f in open_
print('notes for us without a request id: ' + ', '.join(f'{p} {a} ({o} open)' for p, (a, o) in by.items())
      + f'; table rows whose heading is no longer found: {len(gone)}')
show = found if '--all' in sys.argv else open_
for f in show[:8] if '--brief' in sys.argv else show:
    mark = ' ' if f not in open_ else 'OPEN'
    print(f"  {mark:4} {f['project']:9} {f['file'].split('/')[-1]}:{f['line']}  {f['text'][:130]}")
if '--brief' in sys.argv and len(show) > 8:
    print(f'  ... {len(show) - 8} more: python3 -I scripts/notes_for_us.py')
