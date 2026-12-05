#!/usr/bin/env python3
"""One row per session transcript, oldest first: how each session was worked (model, effort, skills, tools, records).

Made 2026-12-01 (145th session) for the owner's question "our sessions since about session 120 seem a lot different:
did we make a larger mistake somewhere?". `session_review.py` reviews ONE session's tokens; this probe puts ALL
transcripts side by side so a change of habit shows as a step in a column.

Reads only the main transcript of each session (~/.claude/projects/<project>/<session>.jsonl) and, for the agent
columns, the .meta.json and usage of <session>/subagents/agent-*.jsonl. Never reads tool-result side files.

Columns (default table):
  n       ordinal by start time (a /clear starts a new transcript, so n runs a little ahead of the project's count)
  start   first assistant record, local date and time
  model   main-thread model(s), short (o55 = claude-opus-5-5 ...), most used first
  eff     effort of the main thread (most used)
  req     main-thread requests (distinct requestId)
  peak    largest context of the main thread, k tokens
  out     output tokens of the main thread, k
  pr      owner prompts (typed text, not tool results or command echoes)
  skills  Skill tool calls, project skill names shortened (so = starsiege-only, bp = backport, ho = handoff,
          pr = parallel-run, ii = inbox-intake, ei = evidence-intake, vc = verified-copy); `-` = none
  st      S = session_start.py ran, s = only STATUS.md read, - = neither
  src     calls of scripts/sources.py           (the "sources first" rule)
  chk     check_state / check_full / commit_both --check runs
  cb      commit_both.py runs
  log     edits or appends that name docs/PROGRESS_LOG.md
  err     tool results marked is_error
  hook    of those, refused by a hook
  ag      agents started (Agent tool) + workflows (Workflow tool) as A+W
  agreq   requests of all sub-agents of the session, and their models

  --by-day      one line per day instead (sums and shares)
  --since DATE  only sessions starting on or after DATE (YYYY-MM-DD)
  --errors N    also print, per session, the first N distinct error texts (what failed)
  --tools       also print the project scripts each session ran (distinct count and the top five)
  --habits      another table: per session the Bash calls by habit (tool = names a scripts/ or tools/ program; hered = an
                inline python heredoc or -c; wait = sleep/pgrep/while loop; gitc = a hand-typed git commit; tidx = TOOL_INDEX
                looked up; newpy = a new scripts/*.py written), the calls of the main tools, and edits by tree
                (recon / tools / docs+tables). With --agents-detail a second line sums the session's sub-agents.

Gate (2026-12-01, one round): the `req` and `peak` columns against `session_review.py PATH` for three transcripts:
3 of 3 the same (af4684ae: 67 requests, largest context 119,608; dccc40a9: 92, 161,658; 7b865d38: 99, 183,745).
The --habits counters are pattern matches on the command text and are NOT gated: read them as a trend between blocks
of sessions, not as exact counts.
What it leaves out: sessions whose transcript holds no assistant record (printed as a count at the end); work done
inside sub-agents (only their request count and model are shown, not their tool use; `--agents-detail` adds the
agents' own skill and sources.py use).
"""
import collections
import datetime
import glob
import json
import os
import re
import sys

PROJ = os.path.expanduser('~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege')
SKILL_SHORT = {'starsiege-only': 'so', 'backport': 'bp', 'handoff': 'ho', 'parallel-run': 'pr', 'inbox-intake': 'ii',
               'evidence-intake': 'ei', 'verified-copy': 'vc'}


def short_model(m):
    if not m:
        return '?'
    m = m.replace('claude-', '')
    m = re.sub(r'-\d{8}$', '', m)
    mm = re.match(r'([a-z]+)-(\d+)-(\d+)', m)
    if mm:
        return mm.group(1)[0] + mm.group(2) + mm.group(3)
    return m[:8]


def local(ts):
    try:
        d = datetime.datetime.fromisoformat(ts.replace('Z', '+00:00')).astimezone()
        return d
    except Exception:
        return None


def scan(path, agent=False):
    s = dict(path=path, start=None, end=None, models=collections.Counter(), eff=collections.Counter(),
             ver=collections.Counter(), req=set(), peak=0, out=0, think=0, prompts=0, skills=[], tools=collections.Counter(),
             scripts=collections.Counter(), sess_start=False, status_read=False, src=0, chk=0, cb=0, log=0, err=0, hook=0,
             errs=collections.Counter(), agents=0, wf=0, hab=collections.Counter(), agent_types=collections.Counter(), first_prompt='')
    seen_req = {}
    for line in open(path, errors='replace'):
        if '"type":"assistant"' not in line and '"type":"user"' not in line:
            continue
        try:
            r = json.loads(line)
        except Exception:
            continue
        t = r.get('type')
        if r.get('isSidechain') and not agent:
            continue
        msg = r.get('message') or {}
        if t == 'assistant':
            ts = r.get('timestamp')
            if ts:
                if s['start'] is None:
                    s['start'] = ts
                s['end'] = ts
            rid = r.get('requestId') or msg.get('id')
            u = msg.get('usage') or {}
            if rid and rid not in seen_req:
                seen_req[rid] = 1
                s['req'].add(rid)
                s['models'][msg.get('model')] += 1
                s['eff'][str(r.get('effort') or r.get('perTurnEffort') or '?')] += 1
                s['ver'][r.get('version')] += 1
                ctx = (u.get('input_tokens') or 0) + (u.get('cache_creation_input_tokens') or 0) + (u.get('cache_read_input_tokens') or 0)
                s['peak'] = max(s['peak'], ctx)
                s['out'] += u.get('output_tokens') or 0
                s['think'] += ((u.get('output_tokens_details') or {}).get('thinking_tokens') or 0)
            for c in msg.get('content') or []:
                if not isinstance(c, dict) or c.get('type') != 'tool_use':
                    continue
                name = c.get('name')
                inp = c.get('input') or {}
                s['tools'][name] += 1
                if name == 'Skill':
                    s['skills'].append(inp.get('skill') or '?')
                elif name == 'Agent' or name == 'Task':
                    s['agents'] += 1
                    s['agent_types'][(inp.get('subagent_type') or 'general', inp.get('model') or '')] += 1
                elif name == 'Workflow':
                    s['wf'] += 1
                elif name == 'Bash':
                    cmd = inp.get('command') or ''
                    h = s['hab']
                    h['bash'] += 1
                    if re.search(r'\bsleep \d|pgrep|while .*; do', cmd):
                        h['wait'] += 1
                    if re.search(r'git (-C \S+ )?commit', cmd) and 'commit_both' not in cmd:
                        h['gitc'] += 1
                    if re.search(r'python3?[^|\n]*<<', cmd) or re.search(r'python3?[^|\n]* -c ', cmd):
                        h['hered'] += 1
                    if re.search(r'scripts/(probes/)?\w+\.py|tools/\w+', cmd):
                        h['tool'] += 1
                    if 'TOOL_INDEX' in cmd:
                        h['tidx'] += 1
                    for w, k in (('accept_run', 'acc'), ('record_run', 'rec'), ('swap_preflight', 'pre'), ('try_func', 'tryf'),
                                 ('variant_sim', 'var'), ('multi_variants', 'var'), ('funcdiff', 'fd'), ('port_file', 'pf'),
                                 ('status_update', 'su'), ('exchange_', 'exch'), ('make_brief', 'brief'), ('class_queue', 'cq'),
                                 ('next_targets', 'cq'), ('gfn.py', 'gfn'), ('objdump', 'objd'), ('retdis', 'objd')):
                        if w in cmd:
                            h[k] += 1
                    for m in set(re.findall(r'scripts/(?:probes/)?(\w+)\.py', cmd)):
                        s['scripts'][m] += 1
                    for m in set(re.findall(r'tools/(\w+)', cmd)):
                        s['scripts']['tools/' + m] += 1
                    if 'session_start.py' in cmd:
                        s['sess_start'] = True
                    if 'STATUS.md' in cmd and re.search(r'\b(cat|head|sed -n|less)\b', cmd):
                        s['status_read'] = True
                    if 'sources.py' in cmd:
                        s['src'] += 1
                    if re.search(r'check_state|check_full|commit_both\.py[^|;&]*--check', cmd):
                        s['chk'] += 1
                    if 'commit_both.py' in cmd:
                        s['cb'] += 1
                    if 'PROGRESS_LOG.md' in cmd and re.search(r'>>|sed -i|tee -a|python', cmd):
                        s['log'] += 1
                elif name == 'Read':
                    if 'STATUS.md' in (inp.get('file_path') or ''):
                        s['status_read'] = True
                elif name in ('Edit', 'Write'):
                    fp = inp.get('file_path') or ''
                    if 'PROGRESS_LOG.md' in fp:
                        s['log'] += 1
                    if name == 'Write' and re.search(r'/scripts/.*\.py$', fp):
                        s['hab']['newpy'] += 1
                    if '/recon/' in fp:
                        s['hab']['recon_edit'] += 1
                    elif re.search(r'/(docs|tables|\.claude)/|CLAUDE\.md', fp):
                        s['hab']['doc_edit'] += 1
                    elif '/scripts/' in fp or '/tools/' in fp:
                        s['hab']['tool_edit'] += 1
        elif t == 'user':
            content = msg.get('content')
            if isinstance(content, str):
                if not r.get('isMeta') and not content.startswith('<') and content.strip():
                    s['prompts'] += 1
                    if not s['first_prompt']:
                        s['first_prompt'] = content.strip().replace('\n', ' ')[:90]
            elif isinstance(content, list):
                typed = False
                for c in content:
                    if not isinstance(c, dict):
                        continue
                    if c.get('type') == 'text' and not r.get('isMeta'):
                        tx = c.get('text') or ''
                        if tx.strip() and not tx.startswith('<'):
                            typed = True
                            if not s['first_prompt']:
                                s['first_prompt'] = tx.strip().replace('\n', ' ')[:90]
                    elif c.get('type') == 'tool_result' and c.get('is_error'):
                        s['err'] += 1
                        cc = c.get('content')
                        if isinstance(cc, list):
                            cc = ' '.join(x.get('text', '') for x in cc if isinstance(x, dict))
                        cc = (cc or '').strip().replace('\n', ' ')
                        if re.search(r'hook|PreToolUse', cc, re.I):
                            s['hook'] += 1
                        s['errs'][cc[:110]] += 1
                if typed:
                    s['prompts'] += 1
    return s


def agents_of(path, detail=False):
    d = path[:-6] + '/subagents'
    req = 0
    models = collections.Counter()
    skills = 0
    src = 0
    n = 0
    for f in sorted(glob.glob(d + '/agent-*.jsonl') + glob.glob(d + '/workflows/*/agent-*.jsonl')):   # 2026-12-05: workflow folders too
        n += 1
        model = None
        try:
            model = json.load(open(f[:-6] + '.meta.json')).get('model')
        except Exception:
            pass
        if detail:
            a = scan(f, agent=True)
            req += len(a['req'])
            skills += len(a['skills'])
            src += a['src']
            if not model and a['models']:
                model = a['models'].most_common(1)[0][0]
        else:
            ids = set()
            for line in open(f, errors='replace'):
                if '"type":"assistant"' not in line:
                    continue
                m = re.search(r'"requestId":"([^"]+)"', line)
                if m:
                    ids.add(m.group(1))
                if not model:
                    m = re.search(r'"model":"([^"]+)"', line)
                    if m:
                        model = m.group(1)
            req += len(ids)
        models[short_model(model)] += 1
    return n, req, models, skills, src


def main():
    args = sys.argv[1:]
    since = None
    nerr = 0
    if '--since' in args:
        since = args[args.index('--since') + 1]
    if '--errors' in args:
        nerr = int(args[args.index('--errors') + 1])
    by_day = '--by-day' in args
    show_tools = '--tools' in args
    detail = '--agents-detail' in args
    habits = '--habits' in args
    rows = []
    empty = 0
    for f in glob.glob(PROJ + '/*.jsonl'):
        s = scan(f)
        if not s['start']:
            empty += 1
            continue
        rows.append(s)
    rows.sort(key=lambda s: s['start'])
    for i, s in enumerate(rows, 1):
        s['n'] = i
    if since:
        rows = [s for s in rows if local(s['start']).strftime('%Y-%m-%d') >= since]
    if habits:
        cols = ['bash', 'tool', 'hered', 'wait', 'gitc', 'tidx', 'newpy', 'tryf', 'var', 'fd', 'pf', 'pre', 'acc', 'rec', 'brief',
                'cq', 'gfn', 'objd', 'su', 'exch', 'recon_edit', 'tool_edit', 'doc_edit']
        print('MAIN thread, then (with --agents-detail) the sum over the session\'s agents on the next line')
        print('  n start       ' + ' '.join('%5s' % c[:5] for c in cols))
        for s in rows:
            d = local(s['start'])
            print('%3d %s ' % (s['n'], d.strftime('%m-%d %H:%M')) + ' '.join('%5d' % s['hab'][c] for c in cols))
            if detail:
                tot = collections.Counter()
                sk = 0
                na = 0
                for f in sorted(glob.glob(s['path'][:-6] + '/subagents/agent-*.jsonl') + glob.glob(s['path'][:-6] + '/subagents/workflows/*/agent-*.jsonl')):
                    a = scan(f, agent=True)
                    tot.update(a['hab'])
                    sk += len(a['skills'])
                    na += 1
                if na:
                    print('    %d agents    ' % na + ' '.join('%5d' % tot[c] for c in cols) + '  skills %d' % sk)
        print('left out: %d transcripts with no assistant record' % empty)
        return
    if by_day:
        days = collections.OrderedDict()
        for s in rows:
            days.setdefault(local(s['start']).strftime('%m-%d'), []).append(s)
        print('day    sess models                 eff          req  peak_med  prompts skills/sess  start%  src  chk   cb  log  err hook  agents agreq')
        for d, ss in days.items():
            mods = collections.Counter()
            effs = collections.Counter()
            for s in ss:
                for m, c in s['models'].items():
                    mods[short_model(m)] += c
                effs.update(s['eff'])
            peaks = sorted(s['peak'] for s in ss)
            ag = [agents_of(s['path']) for s in ss]
            print('%s  %4d %-22s %-10s %5d  %7dk  %6d  %9.2f  %5d%% %4d %4d %4d %4d %4d %4d  %6d %5d' % (
                d, len(ss), ' '.join('%s:%d' % x for x in mods.most_common(3))[:22],
                ' '.join('%s:%d' % x for x in effs.most_common(2))[:10],
                sum(len(s['req']) for s in ss), peaks[len(peaks) // 2] // 1000, sum(s['prompts'] for s in ss),
                sum(len(s['skills']) for s in ss) / len(ss), 100 * sum(1 for s in ss if s['sess_start']) // len(ss),
                sum(s['src'] for s in ss), sum(s['chk'] for s in ss), sum(s['cb'] for s in ss), sum(s['log'] for s in ss),
                sum(s['err'] for s in ss), sum(s['hook'] for s in ss), sum(a[0] for a in ag), sum(a[1] for a in ag)))
    else:
        print('  n start        model        eff      req peak  out pr skills           st src chk  cb log err hook ag    agreq')
        for s in rows:
            d = local(s['start'])
            mods = ' '.join(short_model(m) for m, _ in s['models'].most_common(2))
            sk = ','.join(SKILL_SHORT.get(x.split(':')[-1], x.split(':')[-1][:6]) for x in s['skills']) or '-'
            n, areq, amods, askills, asrc = agents_of(s['path'], detail)
            agtxt = '%d %s' % (areq, ' '.join('%s:%d' % x for x in amods.most_common(3))) if n else '-'
            if detail and n:
                agtxt += ' sk%d src%d' % (askills, asrc)
            print('%3d %s %-12s %-7s %4d %4dk %3dk %2d %-16s %s  %3d %3d %3d %3d %3d %3d  %d+%d  %s' % (
                s['n'], d.strftime('%m-%d %H:%M'), mods[:12], s['eff'].most_common(1)[0][0][:7], len(s['req']), s['peak'] // 1000,
                s['out'] // 1000, s['prompts'], sk[:16], 'S' if s['sess_start'] else ('s' if s['status_read'] else '-'),
                s['src'], s['chk'], s['cb'], s['log'], s['err'], s['hook'], s['agents'], s['wf'], agtxt))
            if show_tools:
                print('      scripts %d: %s | %s' % (len(s['scripts']), ' '.join('%s:%d' % x for x in s['scripts'].most_common(6)),
                                                    s['first_prompt'][:70]))
            if nerr:
                for e, c in s['errs'].most_common(nerr):
                    print('      x%d %s' % (c, e))
    print('left out: %d transcripts with no assistant record' % empty)


if __name__ == '__main__':
    main()
