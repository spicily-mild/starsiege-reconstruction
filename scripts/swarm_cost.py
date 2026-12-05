#!/usr/bin/env python3
"""What each agent of a workflow run cost and what it brought in: one table, one row per agent in tables/swarm_runs.csv (2026-11-27).

Why: the owner asked (2026-11-27) whether an Opus agent instead of a Sonnet one would save tokens. The next wave runs ONE item with
another model (`model` in the item); this table is how the two are compared. Until now the lead saw only the harness total of a wave.

usage (repo root): python3 -I scripts/swarm_cost.py JOURNAL_OR_FOLDER [--date YYYY-MM-DD] [--total N] [--dry]
  JOURNAL_OR_FOLDER  the run's journal.jsonl or its folder: ~/.claude/projects/<project>/<session>/subagents/workflows/<run id>/
                     (the launch result names the run id; the folder holds journal.jsonl and one agent-*.jsonl + .meta.json per agent)
  --date   the wave's date for the table (default: the LOCAL date of the first agent's first record; 2026-12-05: was UTC, which moved evening runs a day)
  --total  the harness's "subagent tokens" figure, to compare with the sum   --dry: print only
Per agent, from its transcript (scripts/session_review.py agent_file): model (as the replies name it), tokens = the context of its LAST
request (the figure the workflow harness adds up as "subagent tokens"), requests, output tokens, cache read, cache written, cost units in
thousands (input 1, cache read 0.1, cache write 2.0, output 5.0: session_review's weights; THE figure to compare two agents of ONE
model by: an agent pays its context again on every request, so `tokens` alone hides most of the cost), tool uses, minutes.
Across models the units do not compare: a unit is a share of that model's input price, so multiply by the price ratio.
From the journal: the agent's returned exact and bytes_in_parts (its claim), its swaps_lines, its gate. Checked against the project:
lines_in = how many of those lines are active in tools/swaps.txt now; bytes_in = the verified code bytes of those files
(tables/split_verified.csv, written by the last full check; `?` when a line is in the list but not yet in that table).
The last columns: B per 1,000 tokens (= KB per million tokens) and B per 1,000 units, from bytes_in.
A run id + name that is in the table already is not written twice (printed as such).

GATE (2026-11-27, one round), run wf_0ab91644-a61 (the 77th session's five class runs; harness: 5 agents, 1,289,268 subagent tokens,
507 tool uses, 2,158,895 ms): tool uses 507 = 507; the longest agent 35.98 min = 2,158,895 ms / 60,000; tokens 1,289,164, which is 104
under the harness figure (0.008%). The difference is not explained: no usage record of any agent holds it (tried: the last request's
context with and without its output, the request before it; about 21 tokens per agent, perhaps the returned structured result, which
follows the last request). bytes_in 17,816 B over the 24 of 25 lines that are in (savegame: 3 of 4, 1,388 B of its 5,280), against
21,708 B claimed: 13.8 KB per million tokens. First reading: the one back-port (ircban, two Tribes files) brought 5.46 B per 1,000 cost
units, the four class runs 0.37 to 1.30."""
import csv, glob, io, json, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import session_review as SR
TABLE = 'tables/swarm_runs.csv'
COLS = ['date', 'run_id', 'name', 'model', 'tokens', 'requests', 'out_tokens', 'cache_read', 'cache_written', 'units_k', 'tool_uses', 'minutes',
        'exact', 'bytes_in_parts', 'lines_in', 'bytes_in', 'gate', 'note']


def main():
    a = sys.argv[1:]
    def opt(k):
        if k in a: i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
    date = opt('--date'); total = opt('--total'); dry = '--dry' in a; a = [x for x in a if not x.startswith('--')]
    if len(a) != 1: sys.exit(__doc__)
    folder = a[0] if os.path.isdir(a[0]) else os.path.dirname(a[0])
    jp = os.path.join(folder, 'journal.jsonl')
    if not os.path.exists(jp): sys.exit('no journal.jsonl in %s' % folder)
    run_id = os.path.basename(os.path.normpath(folder))
    label, result = {}, {}
    for l in open(jp, encoding='utf-8', errors='replace'):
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
    rows = []
    for f in sorted(glob.glob(os.path.join(folder, 'agent-*.jsonl'))):
        s = SR.agent_file(f); r = result.get(s['id'], {}); name = label.get(s['id']) or s['name']
        lines = [x.split('#')[0].split() for x in r.get('swaps_lines', []) if x.strip().startswith('recon/')]
        inn = [x[0] for x in lines if x and x[0] in active]
        unk = [p for p in inn if p not in ver]
        bytes_in = sum(ver.get(p, 0) for p in inn)
        g = r.get('gate', '') if r else 'no result in the journal'
        gate = 'passed' if g.startswith('ALL CHECKS PASSED') else 'none' if not r else 'failed' if 'gate' in r else ''   # 2026-12-05: no gate key = no agent gate ran (was 'failed')
        left = [os.path.basename(x[0]) for x in lines if x and x[0] not in active]
        note = ('not in the list: ' + ', '.join(left)) if left else ''
        rows.append(dict(date=date or ldate(s['start']), run_id=run_id, name=name, model=s['model_id'], tokens=s['last'], requests=s['requests'],
                         out_tokens=s['out'], cache_read=s['cr'], cache_written=s['cw'], units_k=round(s['units'] / 1000), tool_uses=s['tool_uses'],
                         minutes='%.1f' % s['minutes'], exact=(len(r['exact']) if isinstance(r.get('exact'), list) else r.get('exact', '')), bytes_in_parts=(r.get('bytes_in_parts', '') if not isinstance(r.get('bytes_in_parts'), list) else ''),  # 155th: a schema with exact as a list counts its rows
                         lines_in=('%d of %d' % (len(inn), len(lines))) if 'swaps_lines' in r else '', bytes_in=(('%d' % bytes_in) + ('?' if unk else '')) if 'swaps_lines' in r else '', gate=gate, note=note, _b=bytes_in, _u=s['units'], _m=s['minutes']))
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
