#!/usr/bin/env python3
"""Set the status of our own requests in docs/EXCHANGE_REQUESTS.md and add a line to the answer cell. Standard library only.

usage: python3 -I scripts/request_status.py --behind              (our rows not `done` that the addressee's REQUESTS.md answers:
                                                                   `Answered:` = whole, `On`/`Part of` = a part; nothing is written)
       python3 -I scripts/request_status.py --check               (round trip only: every row split and joined again)
       python3 -I scripts/request_status.py ID STATUS "TEXT" [ID STATUS "TEXT" ...]   (STATUS `=` keeps the status)
A row is `| id | date | to | request | status | answer |`; the last two cells are taken from the right, so a ` | ` inside the
request text does no harm. TEXT is appended to the answer cell after `; `. The file is written once, after every ID was found.
Why (2026-11-28, 98th session): twelve requests the lab had answered in full between 2026-11-24 and 2026-11-28 still read `open`
or `partly` here, because closing a row was a hand edit of a 1,500-character table line; `exchange_check.py` counts by OUR status
column, so "your open requests: 24" overstated what we were waiting for.
Gate (2026-11-28): --check splits and joins all 63 R- rows of the table back to the same bytes (63 of 63); --behind named the 12
rows found by hand that day (R-018, R-020, R-029, R-038 to R-045, R-060) and no other with `Answered:`.
"""
import sys, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOC = ROOT + '/docs/EXCHANGE_REQUESTS.md'
EXCH = '/mnt/c/starsiege_exchange'
ROW = re.compile(r'\| ([A-Z]-\d+) \|')

def split(line):
    """-> (head, status, answer) of a table row without its newline; None when the row is not in the six-cell form."""
    body = line.rstrip('\n')
    if not body.endswith('|'): return None
    body = body[:-1].rstrip(' ')            # drop the closing bar
    if body.endswith(' |'):                 # empty answer cell: the row ends "| status | |"
        parts = body[:-2].rsplit(' | ', 1)
        return (parts[0], parts[1], '') if len(parts) == 2 else None
    parts = body.rsplit(' | ', 2)
    return (parts[0], parts[1], parts[2]) if len(parts) == 3 else None

def join(head, status, answer):
    return head + ' | ' + status + ' | ' + (answer + ' |' if answer else '|')   # an empty cell is written "| |"

def rows(lines):
    for i, l in enumerate(lines):
        m = ROW.match(l)
        if m: yield i, m.group(1), l

def main(a):
    lines = open(DOC, encoding='utf-8').read().split('\n')
    if a and a[0] == '--check':
        ok = bad = 0; kinds = {}
        for i, rid, l in rows(lines):
            s = split(l)
            if s and join(*s) == l and len(s[1]) <= 250 and '**' not in s[1][:2]: ok += 1; kinds[s[1].split(' ')[0].rstrip(':,')] = kinds.get(s[1].split(' ')[0].rstrip(':,'), 0) + 1
            else: bad += 1; print('NOT ROUND-TRIPPED or no status cell', rid, repr(l[-60:]))
        print('rows %d, same after split and join with a status cell %d, not %d; first words of the status cells: %s' % (ok + bad, ok, bad, ', '.join('%s %d' % kv for kv in sorted(kinds.items())))); return 1 if bad else 0
    if a and a[0] == '--behind':
        mine = {}
        for i, rid, l in rows(lines):
            s = split(l)
            if s: mine[rid] = (l.split(' | ')[2], s[1])
        seen = {}
        for proj in ('lab', 'archive', 'scripting'):
            p = '%s/from_%s/REQUESTS.md' % (EXCH, proj)
            if not os.path.exists(p): continue
            for l in open(p, encoding='utf-8', errors='replace'):
                m = re.match(r'(Answered|Noted|Part of|On)[: ]+\*\*([A-Z]-\d+)\*\*', l)
                if not m: continue
                whole = m.group(1) in ('Answered', 'Noted')
                for rid in re.findall(r'\*\*([A-Z]-\d+)', l[:200]):
                    if rid in mine: seen.setdefault(rid, set()).add((proj, 'whole' if whole and rid == m.group(2) else 'part'))
        n = 0
        for rid in sorted(seen, key=lambda r: int(r.split('-')[1])):
            to, st = mine[rid]
            if st.startswith('done'): continue
            kinds = sorted(k for p, k in seen[rid]); n += 1
            print('%-6s ours: %-22s theirs: %s' % (rid, st[:22], 'ANSWERED whole' if 'whole' in kinds else 'a part (their row stays open)'))
        print('%d of our rows not done have a line in the addressee\'s REQUESTS.md; left out: rows the addressee never wrote a line for' % n)
        return 0
    if not a or len(a) % 3:
        print(__doc__); return 2
    todo = [(a[i], a[i + 1], a[i + 2]) for i in range(0, len(a), 3)]
    idx = {rid: i for i, rid, l in rows(lines)}
    miss = [t[0] for t in todo if t[0] not in idx]
    if miss:
        print('not in the table, nothing written:', ' '.join(miss)); return 1
    for rid, status, text in todo:
        s = split(lines[idx[rid]])
        if not s:
            print('row not in the six-cell form, nothing written:', rid); return 1
        head, old, ans = s
        new = old if status == '=' else status
        ans = (ans + '; ' + text) if ans and text else (ans or text)
        lines[idx[rid]] = join(head, new, ans)
        print('%-6s %s -> %s' % (rid, old[:30], new))
    open(DOC, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
