#!/usr/bin/env python3
"""What each agent of a workflow run cost and what it brought in: one table, one row per agent in tables/swarm_runs.csv (2026-11-27).

Why: the owner asked (2026-11-27) whether an Opus agent instead of a Sonnet one would save tokens. The next wave runs ONE item with
another model (`model` in the item); this table is how the two are compared. Until now the lead saw only the harness total of a wave.

usage (repo root): python3 -I scripts/swarm_cost.py JOURNAL_OR_FOLDER [--date YYYY-MM-DD] [--total N] [--placed FILE.cpp[,FILE.cpp]] [--dry]
  JOURNAL_OR_FOLDER  the run's journal.jsonl or its folder: ~/.claude/projects/<project>/<session>/subagents/workflows/<run id>/
                     (the launch result names the run id; the folder holds journal.jsonl and one agent-*.jsonl + .meta.json per agent)
  --date   the wave's date for the table (default: the LOCAL date of the first agent's first record; 2026-12-05: was UTC, which moved evening runs a day)
  --total  the harness's "subagent tokens" figure (the SUM of the agents' tokens, not bytes) to compare with the sum; refused when it is
           smaller than the largest single agent's tokens (2026-12-06; session 178 passed bytes)   --dry: print only
  --placed the files the lead placed by hand (credited to the unit whose result names the file; see below)
Per agent, from its transcript (scripts/session_review.py agent_file): model (as the replies name it), tokens = the context of its LAST
request (the figure the workflow harness adds up as "subagent tokens"), requests, output tokens, cache read, cache written, cost units in
thousands (input 1, cache read 0.1, cache write 2.0, output 5.0: session_review's weights; THE figure to compare two agents of ONE
model by: an agent pays its context again on every request, so `tokens` alone hides most of the cost), tool uses, minutes.
Across models the units do not compare: a unit is a share of that model's input price, so multiply by the price ratio.
From the journal: the agent's returned exact and bytes_in_parts (its claim), its swaps_lines, its gate. Checked against the project:
lines_in = how many of those lines are active in tools/swaps.txt now; bytes_in = the verified code bytes of those files
(tables/split_verified.csv, written by the last full check; `?` when a line is in the list but not yet in that table).
The last columns: B per 1,000 tokens (= KB per million tokens) and B per 1,000 units, from bytes_in.
Input (2026-12-06): also ONE agent transcript (agent-*.jsonl of an Agent-tool run; no journal: claims and bytes_in stay empty unless --placed)
or a session folder (its subagents/agent-*.jsonl); the run id is then the folder name.
Lead-placed code (2026-12-06; swarm_cost printed 0.68 where the hand figure was 0.96, wave 6; and 0 for the 186th's part_move placements):
a swaps line of an agent that is not active under that path is credited when an active line has the SAME text address (the lead moved the
file: navmw14, recon/ts3/code -> recon/program/code); and a function the agent's result lists in `functions` with a 100% after-verdict is
credited with its size (tables/match_status.csv) when it is now `matching` and lies in a verified text range of tables/split_verified.csv
(= is in the relink) and not in a file the agent's own lines already count. Both are printed as "placed by the lead"; B/kunit includes them.
A run id + name that is in the table already is not written twice (printed as such).
The last output line `left out:` counts the lead-placed candidates not credited, by reason. Left out of the repair: a lead-placed function is found
only when the agent's result gives its address (`swaps_lines` or `functions[].addr`); a file the lead merged into another part is credited with the
whole extent of the file that now starts at the agent's address (printed "other file name": it can include other hands' functions: the 188th's
dlgchat shows 1,624 B that way); a function placed by the lead in a LATER session than the run is credited too (no commit range is read).
GATE (2026-12-06, one round): `python3 -I scripts/probes/runtools_gate.py` prints GATE PASSED: wave 6 (wf_758440eb-d48) 12,464 B / 12,924k units = 0.96
(hand 12,462 B: the 2 B are the agent's claim 3,684 against the 3,682 in the log; navmw14 3,684 B from the moved file); the 186th's run (wf_34300317-0ad)
792 B / 2,213k = 0.36 (hand +792 B: 344 + 264 + 184); four other runs print the same table as the tool of 8e92c426; one Agent-tool transcript
(hercfw12), a session folder, --total 12000 refused. Of the journals present, 11 of 20 compared print other figures than before (more credited, never fewer).

GATE (2026-11-27, one round), run wf_0ab91644-a61 (the 77th session's five class runs; harness: 5 agents, 1,289,268 subagent tokens,
507 tool uses, 2,158,895 ms): tool uses 507 = 507; the longest agent 35.98 min = 2,158,895 ms / 60,000; tokens 1,289,164, which is 104
under the harness figure (0.008%). The difference is not explained: no usage record of any agent holds it (tried: the last request's
context with and without its output, the request before it; about 21 tokens per agent, perhaps the returned structured result, which
follows the last request). bytes_in 17,816 B over the 24 of 25 lines that are in (savegame: 3 of 4, 1,388 B of its 5,280), against
21,708 B claimed: 13.8 KB per million tokens. First reading: the one back-port (ircban, two Tribes files) brought 5.46 B per 1,000 cost
units, the four class runs 0.37 to 1.30."""
import collections, csv, glob, io, json, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import session_review as SR
TABLE = 'tables/swarm_runs.csv'
COLS = ['date', 'run_id', 'name', 'model', 'tokens', 'requests', 'out_tokens', 'cache_read', 'cache_written', 'units_k', 'tool_uses', 'minutes',
        'exact', 'bytes_in_parts', 'lines_in', 'bytes_in', 'gate', 'note']


def main():
    a = sys.argv[1:]
    def opt(k):
        if k in a: i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
    date = opt('--date'); total = opt('--total'); placed = opt('--placed'); dry = '--dry' in a; a = [x for x in a if not x.startswith('--')]
    if len(a) != 1: sys.exit(__doc__)
    if os.path.isfile(a[0]) and os.path.basename(a[0]) != 'journal.jsonl':     # one agent transcript (Agent tool)
        folder = os.path.dirname(os.path.abspath(a[0])); files = [a[0]]; jp = ''
    else:
        folder = a[0] if os.path.isdir(a[0]) else os.path.dirname(a[0])
        jp = os.path.join(folder, 'journal.jsonl')
        files = sorted(glob.glob(os.path.join(folder, 'agent-*.jsonl')))
        if not os.path.exists(jp):
            files = files or sorted(glob.glob(os.path.join(folder, 'subagents', 'agent-*.jsonl')))   # a session folder
            if not files: sys.exit('no journal.jsonl and no agent-*.jsonl in %s' % folder)
            jp = ''
    run_id = os.path.basename(os.path.normpath(folder if os.path.isdir(a[0]) else os.path.dirname(os.path.abspath(a[0])) if not jp else folder))
    if jp == '' and os.path.basename(folder) == 'subagents': run_id = os.path.basename(os.path.dirname(folder))
    label, result = {}, {}
    for l in (open(jp, encoding='utf-8', errors='replace') if jp else []):
        try: o = json.loads(l)
        except ValueError: continue
        if o.get('type') == 'started': label[o.get('agentId')] = o.get('label')
        elif o.get('type') == 'result' and isinstance(o.get('result'), dict): result[o.get('agentId')] = o['result']
    active = {}
    for l in open('tools/swaps.txt', encoding='utf-8', errors='replace'):
        if l.strip() and not l.lstrip().startswith('#'): active[l.split()[0]] = l.strip()
    ver = {r['file']: int(r['text_end'], 16) - int(r['text_start'], 16) for r in csv.DictReader(open('tables/split_verified.csv', newline='', encoding='utf-8')) if r['text_start']}
    def ldate(st):
        import datetime
        try: return datetime.datetime.fromisoformat(st.replace('Z', '+00:00')).astimezone().strftime('%Y-%m-%d')
        except (ValueError, AttributeError): return (st or '')[:10]
    if total:
        try: tn = int(total.replace(',', ''))
        except ValueError: sys.exit('--total must be the harness\'s "subagent tokens" figure, a number: %r' % total)
    stats = [SR.agent_file(f) for f in files]
    if total and stats and tn < max(x['last'] for x in stats):
        sys.exit('--total %s is smaller than the largest single agent\'s tokens (%d): --total is the harness\'s "subagent tokens" figure, the sum of the '
                 'tokens of ALL agents of the run, not a byte or line count' % (total, max(x['last'] for x in stats)))
    # lead-placed code: text start -> (file, size) of the verified ranges; function sizes of the status table
    vr = [(int(r['text_start'], 16), int(r['text_end'], 16), r['file']) for r in csv.DictReader(open('tables/split_verified.csv', newline='', encoding='utf-8')) if r['text_start']]
    byaddr = {a: (f, b - a) for a, b, f in vr}
    fsz = {int(r['addr'], 16): int(r['size']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8')) if r['status'] == 'matching' and r['byte_match'] == '100.0'}
    used = set(); left = collections.Counter(); wanted = [x for x in (placed or '').split(',') if x]; credited = set()
    rows = []
    for f, s in zip(files, stats):
        r = result.get(s['id'], {}); name = label.get(s['id']) or s['name']
        lines = [x.split('#')[0].split() for x in r.get('swaps_lines', []) if x.strip().startswith('recon/')]
        inn = [x[0] for x in lines if x and x[0] in active]
        pl = []       # (what, bytes) placed by the lead
        for x in lines:
            if x and x[0] not in active and len(x) > 1 and re.fullmatch(r'[0-9a-fA-F]+', x[1]) and int(x[1], 16) in byaddr:
                nf, sz = byaddr[int(x[1], 16)]
                if nf in active: pl.append(('%s -> %s%s' % (x[0].replace('recon/', '').replace('/code', ''), nf.replace('recon/', '').replace('/code', ''), '' if os.path.basename(x[0]) == os.path.basename(nf) else ' [other file name: merged or renamed, its whole extent]'), sz, 0)); inn.append(nf); credited.add(nf)
        have = [(int(x[1], 16)) for x in lines if len(x) > 1 and re.fullmatch(r'[0-9a-fA-F]+', x[1])]
        for fn in (r.get('functions') or []):
            if not isinstance(fn, dict): continue
            m = re.match(r'(?:0x)?([0-9a-fA-F]+)$', str(fn.get('addr', '')))
            if not m: continue
            ad = int(m.group(1), 16); aft = str(fn.get('after', '')); ver_ = str(fn.get('verdict', ''))
            if 'DIFF' in aft or 'DIFF' in ver_ or not re.search(r'100(\.0)?%', aft + ver_): left['function not claimed exact'] += 1; continue
            rg = [x for x in vr if x[0] <= ad < x[1]]
            if ad not in fsz: left['claimed exact, not matching in match_status'] += 1
            elif not rg: left['claimed exact, in no verified range (not in the relink)'] += 1
            elif rg[0][2] in inn: left['in a file the agent\'s own lines count'] += 1
            elif any(rg[0][0] <= h < rg[0][1] for h in have): left['in a file the agent\'s own lines count'] += 1
            else: pl.append(('%s %s in %s' % (fn.get('name', '?'), hex(ad), os.path.basename(rg[0][2])), fsz[ad], 1))
        for w in wanted:
            if w in credited: continue
            if re.sub(r'(_p\d+\w*)?\.cpp$', '', w) in json.dumps(r) or w in json.dumps(r):
                for a_, b_, f_ in vr:
                    if os.path.basename(f_) == w and f_ in active and f_ not in inn: pl.append((w, b_ - a_, 1)); credited.add(w); used.add(w); break
        unk = [p for p in inn if p not in ver]
        bytes_in = sum(ver.get(p, 0) for p in inn) + sum(b for _, b, e in pl if e)
        g = r.get('gate', '') if r else 'no result in the journal'
        gate = 'passed' if g.startswith('ALL CHECKS PASSED') else 'none' if not r else 'failed' if 'gate' in r else ''   # 2026-12-05: no gate key = no agent gate ran (was 'failed')
        miss = [os.path.basename(x[0]) for x in lines if x and x[0] not in active and os.path.basename(x[0]) not in [os.path.basename(q.split(' -> ')[0]) for q, _, _e in pl]]
        note = ('not in the list: ' + ', '.join(miss)) if miss else ''
        if pl: note += ('; ' if note else '') + 'placed by the lead: ' + ', '.join('%s %d B' % q[:2] for q in pl)
        rows.append(dict(date=date or ldate(s['start']), run_id=run_id, name=name, model=s['model_id'], tokens=s['last'], requests=s['requests'],
                         out_tokens=s['out'], cache_read=s['cr'], cache_written=s['cw'], units_k=round(s['units'] / 1000), tool_uses=s['tool_uses'],
                         minutes='%.1f' % s['minutes'], exact=(len(r['exact']) if isinstance(r.get('exact'), list) else r.get('exact', '')), bytes_in_parts=(r.get('bytes_in_parts', '') if not isinstance(r.get('bytes_in_parts'), list) else ''),  # 155th: a schema with exact as a list counts its rows
                         lines_in=('%d of %d' % (len(inn), len(lines))) if 'swaps_lines' in r else '', bytes_in=(('%d' % bytes_in) + ('?' if unk else '')) if ('swaps_lines' in r or pl) else '', gate=gate, note=note, _b=bytes_in, _u=s['units'], _m=s['minutes']))
    print('%-10s %-18s %8s %4s %7s %10s %9s %7s %5s %6s %5s %7s %8s %8s %-6s %7s %7s' % ('name', 'model', 'tokens', 'req', 'out', 'cache read', 'written', 'units k', 'tools', 'min',
          'exact', 'claimed', 'lines in', 'bytes in', 'gate', 'B/ktok', 'B/kunit'))
    for r in rows:
        print('%-10s %-18s %8d %4d %7d %10d %9d %7d %5d %6s %5s %7s %8s %8s %-6s %7.1f %7.2f' % (r['name'][:10], r['model'][:18], r['tokens'], r['requests'], r['out_tokens'], r['cache_read'],
              r['cache_written'], r['units_k'], r['tool_uses'], r['minutes'], r['exact'], r['bytes_in_parts'], r['lines_in'], r['bytes_in'], r['gate'],
              1000.0 * r['_b'] / max(r['tokens'], 1), 1000.0 * r['_b'] / max(r['_u'], 1)))
    T = lambda k: sum(r[k] for r in rows)
    print('%-10s %-18s %8d %4d %7d %10d %9d %7d %5d %6.1f %5s %7s %8s %8d %-6s %7.1f %7.2f' % ('all %d' % len(rows), '', T('tokens'), T('requests'), T('out_tokens'), T('cache_read'), T('cache_written'),
          T('units_k'), T('tool_uses'), max([r['_m'] for r in rows] or [0]), sum(int(r['exact'] or 0) for r in rows), sum(int(r['bytes_in_parts'] or 0) for r in rows), '', T('_b'), '',
          1000.0 * T('_b') / max(T('tokens'), 1), 1000.0 * T('_b') / max(T('_u'), 1)))
    print('(min of the last line = the longest agent; B/ktok = bytes in per 1,000 tokens = KB per million tokens; units: see the docstring)')
    for w in wanted:
        if w not in used and w not in credited: left['--placed file named by no unit: ' + w] += 1
    print('left out: ' + ('; '.join('%s: %d' % kv for kv in sorted(left.items())) if left else 'nothing dropped') + '  (lead-placed candidates not credited, by reason)')
    if total: print('harness total %s; sum of the agents\' tokens %d; difference %d' % (total, T('tokens'), int(total.replace(',', '')) - T('tokens')))
    for r in rows:
        if r['note']: print('  %s: %s' % (r['name'], r['note']))
    if dry: print('dry: %s not written' % TABLE); return
    have = set()
    if os.path.exists(TABLE): have = {(x['run_id'], x['name']) for x in csv.DictReader(open(TABLE, newline='', encoding='utf-8'))}
    new = [r for r in rows if (r['run_id'], r['name']) not in have]
    for r in rows:
        if r not in new: print('in %s already, not written again: %s %s' % (TABLE, r['run_id'], r['name']))
    if new:
        b = io.StringIO(); w = csv.writer(b, lineterminator='\n')
        if not os.path.exists(TABLE): w.writerow(COLS)
        w.writerows([[r[c] for c in COLS] for r in new])
        with open(TABLE, 'a', newline='', encoding='utf-8') as f: f.write(b.getvalue())
        print('%s: %d rows added' % (TABLE, len(new)))


if __name__ == '__main__':
    main()
