#!/usr/bin/env python3
"""Writes the table rows and log entry a class run leaves for the lead, from the ```records block at the end of the agent's report (P2, 2026-11-25).

usage (repo root):
  python3 -I scripts/record_run.py NAME [--dry] [--report PATH] [--not-run 0xLO-0xHI NAME_OF_THE_BLOCK WHY]
NAME = the agent's name; the report is the newest recon/notes/reports/NAME_*.md (or PATH). --dry prints every row and the log text and
changes nothing. Real run: tables/function_starts_extra.csv (kind recon_reported, confidence 0.8, one row per `start`; three retail
instructions before and after each address are printed with scripts/retdis.py so the lead can see it is a real start), tables/blockers.csv,
tables/class_runs.csv (the `runs` cell gets "(N requests, X M read, Y k out)" from `session_review.py --agents NAME` when that agent is found),
tables/workarounds.csv (next free W-NNN, status open, found = today), docs/BORLAND_QUIRKS.md (next free CNN, after the last `| CNN |` row),
docs/PROGRESS_LOG.md (after the last entry of the newest session block). It ends with one suggested STATUS line (never edited) and
`table_lint.py`. Existing rows (2026-11-27; before that ONE existing key refused the whole call, and `button` wrote nothing because its start
0x4d7530 was a `confirmed` row already: accept_run.py --post runs function_starts.py, which writes the starts of every swapped object, so a start
that an agent reports and swaps in is always there first): a record whose key exists (start address; blockers file+blocker_addr; class_runs `runs`
without the token suffix plus `file`; workaround `what`; first 50 characters of a quirk; first 60 of a log text) is SKIPPED and printed when the
row says the same (a start: any row at the address; the others: every cell the record gives, token suffix, id and dates aside; a workaround that
is no longer open: its resolution cell aside), and the new records are written. A key that exists with OTHER cells is a contradiction: the call
refuses with exit 1, prints both rows, and writes nothing at all. A second call is harmless (all skipped).
2026-12-06: a class_run whose `runs` is a bare count ("runs: 1", what most reports write; the token suffix is appended as always) is
taken: such a cell names no run, so the key then also holds the report cell (before, a second run of the same file with "runs: 1" was
refused as a contradiction of the first run's row: wg_orbit against wf_orbit, simCameraOrbit; with a name such as "herc1 2026-11-20" the
key is unchanged). Left out: two reports of ONE run with a bare count and the same report path cannot be told apart. Gate:
scripts/probes/second_tier_fin_gate.py (check c).

THE BLOCK (what the agent writes at the end of its report; strict, one line per field, value = rest of the line, nothing is guessed):
```records
start:                      <- a record: a key alone at column 0, then its fields indented, each `  field: value`
  addr: 0x519fc0
  evidence: push ebx/esi/edi prologue after the 20 B pool inside the 0x519cf0 row; tickHighlight (guess 0.2) (matcher shields report; retdis)
blocker:                    fields = the blockers.csv headers
  file / exact_bytes_waiting / blocker_addr / blocker / what_differs / rounds_spent / source
class_run:                  fields = the class_runs.csv headers
  file / retail_range / runs / written / exact_swapped / exact_waiting / functional / diff / left / report
workaround:                 fields: kind / files / what / what_it_may_mean / evidence / resolution
quirk:                      fields: text (the whole cell, starting with **Title.**) / files
log:                        fields: session (e.g. 53rd) / text (one line; wrapped here)
not_run:                    fields: range (0xLO-0xHI) / name / why     <- the run was no class and no file of its own
header_request:             fields: header / change / evidence         <- a change a recon/include header needs (the run did not make it)
```
HEADER REQUESTS (P7, 2026-11-30, 132nd): a `header_request` record writes one row of tables/header_requests.csv (id H-NNN, state open,
header, change, evidence, asking_run = NAME, report, found, resolution); the `headers` agent works the open rows in one batch and sets
state done/refused with the resolution. Key: header + change; same evidence = skipped, other evidence = contradiction. GATE, one round
(known truth: the three requests of comptype_2026-11-29.md line 45 and W-058): scripts/probes/record_run_fixture_hreq_comptype.md and
..._w058.md wrote H-001..H-004 on the real table, a second call skipped 3 of 3, table_lint 0 bad. Limit: the report cell takes the
--report path (the fixture), set by hand to the real report for these four rows.
NOT A RUN (2026-11-30, WORK_PACKAGES 4a; esshapeinst = the tail of esDamage.cpp cost 3 requests by hand): a `not_run` record, or the option
`--not-run 0xLO-0xHI NAME WHY` when the report has none (the lead's decision after reading it; a report without any ```records block is
then taken too), writes one row lo,hi,name,why of tables/not_class_runs.csv (read by class_queue.py and work_coverage.py: the block leaves
the queue). `why` gets " (REPORT PATH). DATE" unless it names the report already. Key: lo and hi; an existing row with the same name and why
(its date aside) is skipped, with other cells it is a contradiction. With such a record the "NO class_run RECORD" warning is not printed.
A key may repeat (several starts). Unknown key, unknown or missing or repeated field, empty value, text outside a record, a field line before
any key: an error naming the line number, nothing written. Blank lines are ignored.

GATE (2026-11-25, one round): scripts/probes/record_run_fixture_shields.md holds the block transcribed from the shields run's hand-written rows.
`python3 -I scripts/probes/record_run_gate.py`: 32 of 32 fields equal (start, blocker, class_run, workaround, quirk C77, PROGRESS_LOG entry; ids,
found date and token suffix aside), and 6 of 6 refusals on the existing rows (again 2026-11-26 with the run+file key, on ircjoin's real rows: 2 class_runs, 2 workarounds, quirk, log); `record_run.py --dry --report FIXTURE shields` and the non-dry call
both exit 1 (REFUSED), git status of tables/docs unchanged. The write path was tested on a scratch copy of the tables and docs with a changed
copy of the fixture (new address/names): one row per table appended (CRLF kept in function_starts_extra, LF elsewhere), C80 inserted after C79,
the log entry after the last entry of the newest session, table_lint 0 bad, a second call refused.
GATE of --not-run (2026-11-30, one round; known truth: the esshapeinst row of tables/not_class_runs.csv as written by hand): with the
row's range, name and why (without its report path and date) on the real table: `the same row exists`, skipped (4 of 4 cells, date aside);
on a scratch copy of the tool, tables and report with that row taken out: the row written, the table BYTE-IDENTICAL to the real one (cmp);
a second call skipped; another name for the range, and a range inside it (0x464d00-0x465000): REFUSED, nothing written. Gate met.
SWAP COUNT CHECK (2026-11-30, 129th): every class_run's exact_swapped is set against the active swaps.txt lines in its retail_range added since
HEAD; a claim with no new line (or new lines with a claim of 0) prints a WARNING. Gate, one round: the hercplugin2 report (claim 3, nothing
added) with --dry warns; the hercplugin run's case (two parts added, claim 3) replayed on an uncommitted swaps line: no warning.
Not proven: a `not_run` record written by an agent in its block (same code path from the parser on). Not proven: the write on the real files
(first new run) and `show_start` on a start after a `ret` (the shields start follows a constant pool, so only its after-lines show)."""
import csv, glob, os, re, subprocess, sys, textwrap, datetime
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
TODAY = datetime.date.today().isoformat()
T = {'starts': 'tables/function_starts_extra.csv', 'blockers': 'tables/blockers.csv', 'runs': 'tables/class_runs.csv',
     'work': 'tables/workarounds.csv', 'notruns': 'tables/not_class_runs.csv',
     'hreq': 'tables/header_requests.csv'}
QUIRKS, LOG = 'docs/BORLAND_QUIRKS.md', 'docs/PROGRESS_LOG.md'
FIELDS = {
    'start': ['addr', 'evidence'],
    'blocker': ['file', 'exact_bytes_waiting', 'blocker_addr', 'blocker', 'what_differs', 'rounds_spent', 'source'],
    'class_run': ['file', 'retail_range', 'runs', 'written', 'exact_swapped', 'exact_waiting', 'functional', 'diff', 'left', 'report'],
    'workaround': ['kind', 'files', 'what', 'what_it_may_mean', 'evidence', 'resolution'],
    'quirk': ['text', 'files'],
    'log': ['session', 'text'],
    'not_run': ['range', 'name', 'why'],
    'header_request': ['header', 'change', 'evidence'],
}


def parse(path, need_block=True):
    """-> list of (key, {field: value}, line number of the key). SystemExit with the line number on any fault."""
    recs, inside, blocks = [], False, 0
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        l = line.rstrip('\n')
        if l.strip().startswith('```'):
            if inside: inside = False
            elif l.strip() == '```records': inside = True; blocks += 1
            continue
        if not inside or not l.strip(): continue
        if not l[0].isspace():
            m = re.fullmatch(r'([a-z_]+):?\s*', l)    # a bare key without the colon is taken too (wave 2026-11-27d: 3 of 5 reports)
            if m and not l.rstrip().endswith(':'): print('%s:%d: note: record key %r without its colon, taken' % (path, n, m.group(1)))
            if not m: sys.exit('%s:%d: a record key must stand alone (`key:`), got: %s' % (path, n, l[:60]))
            if m.group(1) not in FIELDS: sys.exit('%s:%d: unknown key %r (known: %s)' % (path, n, m.group(1), ', '.join(FIELDS)))
            recs.append((m.group(1), {}, n)); continue
        m = re.fullmatch(r'\s+([a-z_]+):\s(.*\S)\s*', l)
        if not recs: sys.exit('%s:%d: a field before any record key' % (path, n))
        key, d, _ = recs[-1]
        if not m: sys.exit('%s:%d: expected `  field: value` (non-empty), got: %s' % (path, n, l[:60]))
        if m.group(1) not in FIELDS[key]: sys.exit('%s:%d: %r has no field %r (fields: %s)' % (path, n, key, m.group(1), ', '.join(FIELDS[key])))
        if m.group(1) in d: sys.exit('%s:%d: field %r given twice' % (path, n, m.group(1)))
        d[m.group(1)] = m.group(2)
    if not blocks and need_block: sys.exit('%s: no ```records block' % path)
    for key, d, n in recs:
        miss = [f for f in FIELDS[key] if f not in d]
        if miss: sys.exit('%s:%d: record %r lacks field(s): %s' % (path, n, key, ', '.join(miss)))
    return recs


def rows_of(path):
    return list(csv.reader(open(path, newline='', encoding='utf-8')))


def eol(path):
    r = open(path, newline='', encoding='utf-8').read(); return '\r\n' if r.count('\r\n') * 2 > r.count('\n') else '\n'


def token_suffix(name):
    """' (N requests, X M read, Y k out)' of the agent NAME in the running session, '' if not found."""
    try:
        import session_review as sr
        files = sorted(glob.glob(os.path.join(sr.PROJ, '*.jsonl')), key=os.path.getmtime, reverse=True)
        for a in sr.agent_stats(files[0]) if files else []:
            if a['name'] == name:
                return ' (%d requests, %.1fM read, %dk out)' % (a['requests'], a['cr'] / 1e6, round(a['out'] / 1000))
    except Exception:
        pass
    return ''


BASE = re.compile(r' \(\d+ requests,[^)]*\)$')


def both(label, mine, theirs):
    return '%s:\n      the report says: %s\n      the table has:   %s' % (label, ' | '.join(mine)[:500], ' | '.join(theirs)[:500])


def nows(s): return re.sub(r'\s+', '', s)


DATE_END = re.compile(r'\.? \d{4}-\d\d-\d\d$')


def build(recs, name, rep=''):
    """-> (rows per table, quirk row text, log text, contradictions, skipped). Rows are lists of cells; ids are the next free ones.
    A record whose row exists already with the same cells is skipped; one whose key exists with other cells is a contradiction."""
    new = {'starts': [], 'blockers': [], 'runs': [], 'work': [], 'notruns': [], 'hreq': []}; quirk = log = None; bad = []; skip = []
    old = {k: rows_of(p) for k, p in T.items()}
    same = lambda a, b: [x.strip() for x in a] == [x.strip() for x in b]
    nextw = max([int(r[0][2:]) for r in old['work'][1:] if re.fullmatch(r'W-\d+', r[0])] + [0]) + 1
    qtxt = open(QUIRKS, encoding='utf-8').read(); qids = [int(x) for x in re.findall(r'^\| C(\d+) \|', qtxt, re.M)]
    nextc = max(qids + [0]) + 1
    nexth = max([int(r[0][2:]) for r in old['hreq'][1:] if r and re.fullmatch(r'H-\d+', r[0])] + [0]) + 1
    for key, d, n in recs:
        if key == 'start':
            if not re.fullmatch(r'0x[0-9a-fA-F]+', d['addr']): sys.exit('record at line %d: start addr %r is not 0xHEX' % (n, d['addr']))
            # 2026-11-27 (button): accept_run.py --post runs function_starts.py, which writes a `confirmed` row for every start of a swapped
            # object, so a start the agent reports AND swaps in is in the table before this tool runs. Any row at the address says the
            # same thing (it is a start): skipped and shown, never a contradiction.
            ex = [r for r in old['starts'][1:] + new['starts'] if r and re.fullmatch(r'0x[0-9a-fA-F]+', r[0]) and int(r[0], 16) == int(d['addr'], 16)]
            if ex: skip.append('start %s is in the table already: %s' % (d['addr'], ' | '.join(ex[0])[:200])); continue
            new['starts'].append([d['addr'], 'recon_reported', '0.8', d['evidence']])
        elif key == 'blocker':
            row = [d[f] for f in FIELDS['blocker']]
            ex = [r for r in old['blockers'][1:] + new['blockers'] if r[0] == row[0] and r[2] == row[2]]
            if ex and same(ex[0], row): skip.append('blocker %s %s: the same row exists' % (row[0][:60], row[2]))
            elif ex: bad.append(both('blocker %s %s' % (row[0][:60], row[2]), row, ex[0]))
            else: new['blockers'].append(row)
        elif key == 'class_run':
            row = [d[f] for f in FIELDS['class_run']]
            # key = run + file (2026-11-26: one run writing two files gives two records with the same `runs`; ircjoin was refused)
            # 2026-12-06: `runs` is often a bare count ("1": the tool appends the token suffix), which names no run, so the same file worked
            # by two runs (wf_orbit and wg_orbit, simCameraOrbit) collided and the second was refused. With a bare count the report is
            # part of the key: another report = another run = a new row; the same report with other cells is still a contradiction.
            bare = re.fullmatch(r'\d+', row[2]) is not None
            ex = [r for r in old['runs'][1:] + new['runs'] if BASE.sub('', r[2]) == row[2] and r[0] == row[0] and (not bare or r[9] == row[9])]
            if ex and same(ex[0][:2] + [BASE.sub('', ex[0][2])] + ex[0][3:], row): skip.append('class_runs runs=%r file=%r: the same row exists' % (row[2], row[0][:40]))
            elif ex: bad.append(both('class_runs runs=%r file=%r' % (row[2], row[0][:40]), row, ex[0]))
            else: row[2] += token_suffix(name); new['runs'].append(row)
        elif key == 'workaround':
            ex = [r for r in old['work'][1:] + new['work'] if r[4] == d['what']]
            mine = [d[f] for f in FIELDS['workaround']]
            k = 6 if not ex or ex[0][1] == 'open' else 5       # a row no longer open: its resolution cell was rewritten when it was resolved
            if ex and same(ex[0][2:2 + k], mine[:k]): skip.append('workaround %s (%s) %r: the same row exists' % (ex[0][0], ex[0][1], d['what'][:40]))
            elif ex: bad.append(both('workaround %r (key: the `what` cell)' % d['what'][:40], mine, ex[0]))
            else: new['work'].append(['W-%03d' % (nextw + len(new['work'])), 'open', d['kind'], d['files'], d['what'], d['what_it_may_mean'],
                                      d['evidence'], d['resolution'], TODAY, ''])
        elif key == 'quirk':
            ex = [l for l in qtxt.split('\n') if d['text'][:50] in l]
            mine = '%s | %s |' % (d['text'], d['files'])
            if ex and re.sub(r'^\| C\d+ \| ', '', ex[0]).strip() == mine.strip(): skip.append('quirk %s %r: the same row exists' % (ex[0].split('|')[1].strip(), d['text'][:40]))
            elif ex: bad.append(both('quirk %r (key: its first 50 characters)' % d['text'][:40], ['| C?? | ' + mine], [ex[0]]))
            elif d['text'][:50] in qtxt: bad.append('quirk %r: its first 50 characters are in %s, but not in one table line' % (d['text'][:40], QUIRKS))
            else: quirk = '| C%d | %s | %s |' % (nextc, d['text'], d['files'])
        elif key == 'not_run':
            m = re.fullmatch(r'(0x[0-9a-fA-F]+)-(0x[0-9a-fA-F]+)', d['range'])
            if not m or int(m.group(1), 16) >= int(m.group(2), 16): sys.exit('record at line %d: not_run range %r is not 0xLO-0xHI' % (n, d['range']))
            why = d['why'] if rep and rep in d['why'] else '%s (%s)' % (d['why'].rstrip('. '), rep) if rep else d['why']
            row = [m.group(1).lower(), m.group(2).lower(), d['name'], why if DATE_END.search(why) else '%s. %s' % (why, TODAY)]
            ex = [r for r in old['notruns'][1:] + new['notruns'] if len(r) >= 4 and int(r[0], 16) == int(row[0], 16) and int(r[1], 16) == int(row[1], 16)]
            if ex and ex[0][2].strip() == row[2].strip() and DATE_END.sub('', ex[0][3].strip()) == DATE_END.sub('', row[3].strip()):
                skip.append('not_run %s-%s %r: the same row exists' % (row[0], row[1], row[2][:50]))
            elif ex: bad.append(both('not_run %s-%s' % (row[0], row[1]), row, ex[0]))
            else:
                over = [r for r in old['notruns'][1:] + new['notruns'] if len(r) >= 4 and int(r[0], 16) < int(row[1], 16) and int(row[0], 16) < int(r[1], 16)]
                if over: bad.append(both('not_run %s-%s overlaps another block of the table' % (row[0], row[1]), row, over[0]))
                else: new['notruns'].append(row)
        elif key == 'header_request':
            # P7 (2026-11-30, 132nd): key = header + change; the `headers` agent works the open rows in one batch
            ex = [r for r in old['hreq'][1:] + new['hreq'] if len(r) >= 5 and r[2].strip() == d['header'].strip() and r[3].strip() == d['change'].strip()]
            if ex and ex[0][4].strip() == d['evidence'].strip(): skip.append('header_request %s %s %r: the same row exists' % (ex[0][0], ex[0][2], d['change'][:40]))
            elif ex: bad.append(both('header_request %s %r (key: header + change)' % (d['header'], d['change'][:40]), [d['header'], d['change'], d['evidence']], ex[0]))
            else: new['hreq'].append(['H-%03d' % (nexth + len(new['hreq'])), 'open', d['header'], d['change'], d['evidence'], name, rep, TODAY, ''])
        elif key == 'log':
            mine = '- %s: %s' % (d['session'], d['text'])
            flat = re.sub(r'\n\s+', ' ', open(LOG, encoding='utf-8').read())
            if d['text'][:60].replace('  ', ' ') in flat:
                if nows(mine) in nows(flat): skip.append('log entry %r: the same entry exists' % d['text'][:40])
                else: bad.append(both('log entry (key: its first 60 characters)', [mine], [l for l in flat.split('\n') if d['text'][:60].replace('  ', ' ') in l][:1] or ['(the 60 characters span two entries)']))
            else: log = mine
    return new, quirk, log, bad, skip


def show_start(addr):
    a = int(addr, 16); py = ROOT + '/.venv/bin/python'
    def dis(start, n):
        try: o = subprocess.run([py, '-I', 'scripts/retdis.py', hex(start), hex(n)], capture_output=True, text=True).stdout.splitlines()
        except OSError: return []
        return [l for l in o if l.strip()]
    for back in range(0x20, 0x17, -1):        # a back start that lands on an instruction boundary at the address
        o = dis(a - back, back + 0x10); ad = [int(l.split()[0], 16) for l in o]
        if a in ad: break
    else:
        o = dis(a, 0x10); ad = [int(l.split()[0], 16) for l in o]
        if a not in ad: print('  (retdis gave nothing usable for %#x)' % a); return
        print('  (no instruction boundary found before %#x, probably data: after-lines only)' % a)
    i = ad.index(a)
    for l in o[max(0, i - 3):i]: print('    ' + l[:100])
    print('  > ' + o[i][:100])
    for l in o[i + 1:i + 3]: print('    ' + l[:100])


def swaps_in_range(lo, hi):
    """-> (lines in tools/swaps.txt with _TEXT in [lo, hi), the ones of them added since HEAD). Active lines only."""
    def act(text):
        out = []
        for l in text.splitlines():
            l = l.strip(); t = l.split()
            if not l or l.startswith('#') or len(t) < 2: continue
            try: a = int(t[1], 16)
            except ValueError: continue
            if lo <= a < hi: out.append(l)
        return out
    now = act(open('tools/swaps.txt', encoding='utf-8', errors='replace').read())
    head = subprocess.run(['git', 'show', 'HEAD:tools/swaps.txt'], capture_output=True, text=True, errors='replace').stdout
    old = set(act(head))
    return now, [l for l in now if l not in old]


def swap_count_check(recs):
    """2026-11-30 (129th fix, WORK_PACKAGES 4a): a class_run's exact_swapped against the swaps.txt lines really added in its range since the last
    commit (the hercplugin2 row copied the earlier run's 3/3: no line had been added). Line granularity: a part file holds several functions, so
    only the two impossible cases warn (claimed > 0 with no new line; new lines with a claim of 0); the counts are printed always."""
    for k, d, n in recs:
        if k != 'class_run': continue
        m = re.match(r'\s*0x([0-9a-fA-F]+)\s*-\s*0x([0-9a-fA-F]+)', d.get('retail_range', ''))
        if not m: print('swap check: retail_range %r not 0xLO-0xHI, not checked' % d.get('retail_range')); continue
        lo, hi = int(m.group(1), 16), int(m.group(2), 16)
        now, added = swaps_in_range(lo, hi)
        try: claim = int(d.get('exact_swapped', '0'))
        except ValueError: claim = -1
        print('swap check %s %s: report exact_swapped %s; swaps.txt lines in range %d, added since HEAD %d%s' % (
            d.get('file'), d.get('retail_range'), d.get('exact_swapped'), len(now), len(added),
            ''.join('\n  + ' + l for l in added)))
        if claim > 0 and not added:
            print('WARNING: the report claims %d functions swapped, but no swaps.txt line in %s was added since the last commit '
                  '(%d older line(s) there: copied from an earlier run?). Correct exact_swapped in the report before writing.' % (claim, d.get('retail_range'), len(now)))
        if claim == 0 and added:
            print('WARNING: %d swaps.txt line(s) added in the range, but the report says exact_swapped 0.' % len(added))


def main():
    args = sys.argv[1:]
    dry = '--dry' in args
    rep = args.pop(args.index('--report') + 1) if '--report' in args else None
    notrun = None
    if '--not-run' in args:
        k = args.index('--not-run'); notrun = args[k + 1:k + 4]; del args[k + 1:k + 4]
        if len(notrun) != 3 or any(x.startswith('--') for x in notrun): sys.exit('--not-run takes three values: 0xLO-0xHI NAME WHY')
    a = [x for x in args if not x.startswith('--')]
    if len(a) != 1: sys.exit(__doc__)
    name = a[0]
    if not rep:
        reps = sorted(glob.glob('recon/notes/reports/%s_*.md' % name), key=os.path.getmtime)
        if not reps: sys.exit('no report recon/notes/reports/%s_*.md' % name)
        rep = reps[-1]
    recs = parse(rep, need_block=not notrun)
    if notrun: recs.append(('not_run', dict(zip(FIELDS['not_run'], notrun)), 0))
    if not any(r[0] in ('class_run', 'not_run') for r in recs):       # 2026-11-26: 15 of 16 reports of that day had none; the queue kept listing Flyer, HudBase, ... as not worked
        print('NO class_run RECORD in %s: tables/class_runs.csv gets NO row from this call, and class_queue.py keeps listing the class as not worked. '
              'Write the row by hand (%s), the report path in its last cell; work_coverage.py --line counts reports without a row.' % (rep, ' / '.join(FIELDS['class_run'])))
    swap_count_check(recs)
    new, quirk, log, bad, skip = build(recs, name, rep)
    print('report %s: %s' % (rep, ', '.join('%d %s' % (sum(1 for r in recs if r[0] == k), k) for k in FIELDS if any(r[0] == k for r in recs))))
    for r in new['starts']:
        print('start %s (retdis, 3 before / 3 after):' % r[0]); show_start(r[0])
    out = {k: [[c for c in r] for r in v] for k, v in new.items()}
    for k in T:
        for r in out[k]: print('%s +' % os.path.basename(T[k]), ' | '.join(r)[:260])
    if quirk: print('%s +' % QUIRKS, quirk[:260])
    if log: print('%s +' % LOG, textwrap.fill(log, 150, subsequent_indent='  ')[:400])
    for x in skip: print('SKIPPED (in the table already, nothing written for it): ' + x)
    if bad:
        print('REFUSED%s: %d record(s) contradict an existing row with the same key; nothing written (also not the %d new and %d skipped ones). '
              'Correct the report\'s block or the table row, then call again:' % (' (dry)' if dry else '', len(bad),
              sum(len(v) for v in new.values()) + bool(quirk) + bool(log), len(skip)))
        for x in bad: print('  ' + x)
        sys.exit(1)
    if skip and not (any(new.values()) or quirk or log): print('nothing new: all %d records are in the tables already' % len(skip))
    if not dry:       # compute every new content first, then write: no partial writes
        texts = {}
        for k, p in T.items():
            if out[k]:
                import io
                b = io.StringIO(); csv.writer(b, lineterminator=eol(p)).writerows(out[k]); texts[p] = (open(p, newline='', encoding='utf-8').read(), b.getvalue())
        if quirk:
            q = open(QUIRKS, encoding='utf-8').read().split('\n')
            last = max(i for i, l in enumerate(q) if re.match(r'\| C\d+ \|', l)); q.insert(last + 1, quirk); texts[QUIRKS] = (None, '\n'.join(q))
        if log:
            q = open(LOG, encoding='utf-8').read().split('\n')
            last = max(i for i, l in enumerate(q) if l.startswith('- '))
            while last + 1 < len(q) and q[last + 1].startswith('  '): last += 1
            q[last + 1:last + 1] = textwrap.fill(log, 150, subsequent_indent='  ').split('\n'); texts[LOG] = (None, '\n'.join(q))
        for p, (old, new_) in texts.items():
            with open(p, 'w' if old is None else 'a', newline='', encoding='utf-8') as f: f.write(new_)
        print('written: ' + ', '.join(texts))
    nb = len(out['blockers']); nr = out['runs'][0] if out['runs'] else None
    print('suggested STATUS line: - %s run recorded (record_run.py): %s%d new starts%s%s%s%s%s' % (
        name, '%s written %s, exact swapped %s; ' % (nr[0], nr[3], nr[4]) if nr else '', len(out['starts']),
        ' (%d records skipped: in the tables already)' % len(skip) if skip else '',
        ', %d blocker rows' % nb if nb else '', ', %s' % ', '.join(r[0] for r in out['work']) if out['work'] else '',
        ''.join(', %s-%s is no run (%s)' % (r[0], r[1], r[2][:60]) for r in out['notruns']),
        ', quirk %s' % quirk.split()[1] if quirk else ''))
    print('table_lint%s: %s' % (' (dry: tables unchanged)' if dry else '', (subprocess.run(['python3', '-I', 'scripts/table_lint.py'], capture_output=True, text=True).stdout.strip().splitlines() or ['(no output)'])[-1]))


if __name__ == '__main__':
    main()
