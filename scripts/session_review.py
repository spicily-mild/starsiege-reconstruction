#!/usr/bin/env python3
"""Where a past session spent its tokens: one screen from a Claude Code transcript (.jsonl).

Made 2026-11-23 for the owner's review ("review our recent session and improve anything that was wasteful
or incorrect"). Reads the transcript only (never the tool-result side files), prints:
  - the owner's prompts (time, first words);
  - the totals: requests, output tokens, fresh input, cache writes, cache reads, the largest context;
  - the tool results by kind of command (count, characters returned), biggest first;
  - the single largest results (what was read whole that should have been a filter);
  - commands that failed, and commands repeated three times or more;
  - agents started (type, model, size of the report that came back);
  - agents (2026-11-25): the tokens of the sub-agents of the session, one line each (see below).
A result's size is in characters as stored in the transcript (a persisted result counts as its preview).
Characters / 3.5 is a rough token figure; every result is paid again as cache-read on each later request
until the context is summarized, so an early large read costs more than a late one.

The cost of a session is mostly its context read again on every request (measured 2026-11-23: sessions 25-29 ran to
260k-540k tokens of context, 82 to 589 requests each; cache reads were 15M to 158M tokens against 95k to 367k of output).
The "with a /clear" line replays the session's growth with a restart whenever the context passed LIMIT (150k): it is rough,
because a clear is only possible after a commit, and it assumes a restart writes 65k tokens again (prices as shares of the
input price: cache read 0.1, cache write 2.0 for the one-hour cache, output 5.0; the shares printed rest on them).

usage (repo root):
  python3 -I scripts/session_review.py                 # the newest finished session (not the running one)
  python3 -I scripts/session_review.py -n 2            # the one before it
  python3 -I scripts/session_review.py PATH.jsonl [--top 15] [--prompts]
  python3 -I scripts/session_review.py ~/.claude/projects/<project>/<session>/subagents/agent-ID.jsonl   # ONE agent's own review:
        what it read and how its context grew (2026-11-28: such a path printed 0 requests, because every record of an agent
        file is marked isSidechain and was skipped. Gate: agent aa8002d19c of session 117d6258 prints 95 requests and a largest
        context of 197,783, the figures of that session's agent line)
  python3 -I scripts/session_review.py --agents [NAME]   # ONLY the agent lines (all, or the one named NAME) for the running session
  python3 -I scripts/session_review.py --now           # ONE line: the running session's context, and whether a /clear pays
  python3 -I scripts/session_review.py --last          # ONE line: the last finished session (session_start.py prints it)
  ... --project DIR (any of the forms above), or SESSION_REVIEW_PROJECT=DIR in the environment: another project's transcripts
  (lab request L-013, 2026-11-25). DIR is the transcript folder itself, its name under ~/.claude/projects, or the project's
  working directory (/home/olli/claude/starsiege-lab). Default: this project's folder. Checked: the three forms and the
  environment variable give the same --last line as the default for this project; an unknown project exits with a message.
Gate (2026-11-23), on the twenty-ninth session's transcript: 253 requests counted = the transcript's 253 `api-request`
records; the sum of the context sizes (54,790,076) = fresh input + cache written + cache read as the transcript gives them.
Agents (P5, 2026-11-25): a sub-agent's requests are not in the session's .jsonl; Claude Code writes them to
<session>/subagents/agent-*.jsonl (+ .meta.json with name, description, model). Their `assistant` records carry the same `usage`
as the main thread, one record per content block of a request (identical usage on each), so requests are counted by distinct requestId.
A line: name, model, requests, output, cache written, cache read, fresh input, largest context, cost units (units: input 1, cache read 0.1,
cache write 2.0, output 5.0; shown in k). Gate, session 695fed89: 4 agent files found (shields, aimret, aimret2, toolsmith). Checked:
distinct requestIds of the usage-bearing assistant records = the file's `api-request` records for the three finished agents (144 / 139 /
86); the raw usage-bearing records are more (271 / 254 / 157: one per content block); usage was identical across the records of one request
(139 of 139 requests of aimret). The running toolsmith read 9 distinct vs 10 api-requests: the request still in flight has no reply yet.
"""
import collections
import glob
import json
import os
import re
import sys

PROJ = os.path.expanduser('~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege')
AGENT_FILE = False      # set by main() when PATH is <session>/subagents/agent-*.jsonl (2026-11-28)


def project_dir(word):
    """The transcript folder for --project / SESSION_REVIEW_PROJECT (lab request L-013, 2026-11-25): a folder that holds
    .jsonl files as it is, a name under ~/.claude/projects, or a working directory (/home/x/proj -> -home-x-proj there)."""
    base = os.path.expanduser('~/.claude/projects')
    for c in (os.path.expanduser(word), os.path.join(base, word),
              os.path.join(base, re.sub(r'[^A-Za-z0-9]', '-', os.path.abspath(os.path.expanduser(word))))):
        if os.path.isdir(c) and glob.glob(os.path.join(c, '*.jsonl')):
            return c
    sys.exit('session_review: no transcripts (*.jsonl) for project %r (tried it as a folder, under %s, and as a working directory)'
             % (word, base))


if os.environ.get('SESSION_REVIEW_PROJECT'):
    PROJ = project_dir(os.environ['SESSION_REVIEW_PROJECT'])


def agent_file(f):
    """One dict for one sub-agent transcript F (agent-*.jsonl beside its .meta.json). Since 2026-11-27 also: tool_uses (distinct tool_use
    ids), last (the context of the last request = what the workflow harness reports as an agent's tokens), minutes (first to last
    timestamp) and the model the replies name (the meta file says only `sonnet`)."""
    try:
        meta = json.load(open(f[:-6] + '.meta.json'))
    except (OSError, ValueError):
        meta = {}
    seen, t, ctx, recs, model = set(), collections.Counter(), 0, 0, meta.get('model', '?')
    tools, models, t0, t1, last = set(), collections.Counter(), None, None, 0
    for line in open(f, encoding='utf-8', errors='replace'):
        if '"timestamp"' in line:
            m = re.search(r'"timestamp":\s*"([^"]+)"', line)
            if m: t0 = t0 or m.group(1); t1 = m.group(1)
        if '"usage"' not in line:
            continue
        try:
            o = json.loads(line)
        except ValueError:
            continue
        u = (o.get('message') or {}).get('usage')
        if o.get('type') != 'assistant' or not u:
            continue
        recs += 1
        for c in (o['message'].get('content') or []):
            if isinstance(c, dict) and c.get('type') == 'tool_use': tools.add(c.get('id'))
        rid = o.get('requestId') or o.get('uuid')
        if rid in seen:
            continue
        seen.add(rid); models[o['message'].get('model') or '?'] += 1
        t['n'] += 1; t['out'] += u.get('output_tokens', 0); t['in'] += u.get('input_tokens', 0)
        t['cw'] += u.get('cache_creation_input_tokens', 0); t['cr'] += u.get('cache_read_input_tokens', 0)
        last = u.get('input_tokens', 0) + u.get('cache_creation_input_tokens', 0) + u.get('cache_read_input_tokens', 0)
        ctx = max(ctx, last)
    units = t['cr'] * READ + t['cw'] * WRITE + t['out'] * OUT + t['in']
    mins = 0.0
    try:
        import datetime
        p = lambda x: datetime.datetime.fromisoformat(x.replace('Z', '+00:00'))
        if t0 and t1: mins = (p(t1) - p(t0)).total_seconds() / 60
    except ValueError:
        pass
    wf = '/workflows/' in f.replace(os.sep, '/')          # a workflow agent has no name of its own: its label is the description
    return dict(name=meta.get('name') or (meta.get('description') if wf else '') or os.path.basename(f)[6:-6], desc=meta.get('description', ''), model=model,
                requests=t['n'], records=recs, out=t['out'], cw=t['cw'], cr=t['cr'], inp=t['in'], ctx=ctx, units=units,
                tool_uses=len(tools), last=last, minutes=mins, model_id=(models.most_common(1) or [('?', 0)])[0][0], start=t0, id=os.path.basename(f)[6:-6])


def agent_stats(path):
    """One dict per sub-agent file of the session transcript PATH (see Agents above). Since 2026-11-27 the agents of workflow runs too
    (<session>/subagents/workflows/<run>/agent-*.jsonl): until then `--agents` and record_run.py's token suffix did not see them."""
    d = os.path.join(path[:-6], 'subagents')
    return [agent_file(f) for f in sorted(glob.glob(os.path.join(d, 'agent-*.jsonl')) + glob.glob(os.path.join(d, 'workflows', '*', 'agent-*.jsonl')))]


def agent_line(a):
    return ('%-10s %-7s %4d requests  out %6d  cache written %8d  cache read %9d  largest context %6d  = %6.0fk units  %s'
            % (a['name'][:10], a['model'][:7], a['requests'], a['out'], a['cw'], a['cr'], a['ctx'], a['units'] / 1000, a['desc'][:40]))


def pick(n):
    files = sorted(glob.glob(os.path.join(PROJ, '*.jsonl')), key=os.path.getmtime, reverse=True)
    # files[0] is the running session
    return files[n] if len(files) > n else None


def kind_of(name, inp):
    """A short label for a tool call: the tool, and for Bash the first real command."""
    if name != 'Bash':
        if name in ('Read', 'Edit', 'Write'):
            return name
        if name == 'Agent':
            return 'Agent:' + str(inp.get('subagent_type', '?'))
        return name
    cmd = inp.get('command', '')
    cmd = re.sub(r'^(cd [^&;]+(&&|;)\s*)+', '', cmd.strip())
    m = re.search(r'scripts/(?:probes/)?([A-Za-z0-9_]+\.py)', cmd)
    if m:
        return 'py:' + m.group(1)
    m = re.search(r'tools/([A-Za-z0-9_]+)', cmd)
    if m:
        return 'tools/' + m.group(1)
    if re.match(r'(\S*python3?\S*)\s+-I\s+-\s', cmd) or 'python3 -I - ' in cmd or "<<'EOF'" in cmd and 'python' in cmd:
        return 'py:(inline)'
    w = cmd.split()
    return 'sh:' + (os.path.basename(w[0]) if w else '?')


def size_of(content):
    if isinstance(content, str):
        return len(content)
    n = 0
    for b in content or []:
        if isinstance(b, dict):
            if b.get('type') == 'text':
                n += len(b.get('text', ''))
            elif b.get('type') == 'image':
                n += 5000
    return n


LIMIT, RESTART, READ, WRITE, OUT = 150000, 65000, 0.1, 2.0, 5.0     # prices as shares of the input price (assumed)


def series_of(path):
    """Context size (tokens sent) of every request of the main thread, in order."""
    out, seen = [], set()
    for line in open(path, encoding='utf-8', errors='replace'):
        if '"usage"' not in line:
            continue
        try:
            o = json.loads(line)
        except ValueError:
            continue
        if o.get('type') != 'assistant' or (o.get('isSidechain') and not AGENT_FILE):
            continue
        rid = o.get('requestId')
        u = (o.get('message') or {}).get('usage') or {}
        if rid and rid not in seen:
            seen.add(rid)
            out.append(u.get('input_tokens', 0) + u.get('cache_creation_input_tokens', 0) + u.get('cache_read_input_tokens', 0))
    return out


def replay(series):
    """(tokens read with a restart whenever the context passed LIMIT, number of restarts)."""
    tot = clears = 0
    c = prev = series[0] if series else 0
    for x in series:
        c += max(0, x - prev); prev = x
        if c > LIMIT:
            c = RESTART; clears += 1
        tot += c
    return tot, clears


def one_line(which):
    files = sorted(glob.glob(os.path.join(PROJ, '*.jsonl')), key=os.path.getmtime, reverse=True)
    if which == 'now':
        s = series_of(files[0]) if files else []
        if not s:
            return 'context now: unknown (no request in the transcript yet)'
        c = s[-1]
        if c <= LIMIT:
            return 'context now: %dk tokens after %d requests (under %dk: carry on)' % (c // 1000, len(s), LIMIT // 1000)
        even = RESTART * WRITE / ((c - RESTART) * READ)
        return ('context now: %dk tokens after %d requests: OVER %dk. Every further request reads it again; a /clear after this '
                'commit pays back within about %d requests. Tell the owner now (STATUS is the memory).'
                % (c // 1000, len(s), LIMIT // 1000, int(even) + 1))
    for f in files[1:]:
        s = series_of(f)
        if len(s) >= 20:
            sim, clears = replay(s)
            real = sum(s)
            return ('last session: %d requests, context %dk on average, %dk at most; with a /clear at each %dk: %d restarts, '
                    'about %d%% less read' % (len(s), real // len(s) // 1000, max(s) // 1000, LIMIT // 1000, clears,
                                              round(100.0 * (real * READ - sim * READ - clears * RESTART * WRITE) / (real * READ))))
    return 'last session: none found'


def main():
    global PROJ
    args = sys.argv[1:]
    if '--project' in args:
        k = args.index('--project'); PROJ = project_dir(args[k + 1]); del args[k:k + 2]
    if '--agents' in args:
        k = args.index('--agents'); want = args[k + 1] if k + 1 < len(args) and not args[k + 1].startswith('-') else None
        files = sorted(glob.glob(os.path.join(PROJ, '*.jsonl')), key=os.path.getmtime, reverse=True)
        for a in agent_stats(files[0]) if files else []:
            if want is None or a['name'] == want:
                print(agent_line(a))
        return 0
    if '--now' in args or '--last' in args:
        print(one_line('now' if '--now' in args else 'last'))
        return 0
    top = 12
    nth = 1
    prompts = False
    path = None
    i = 0
    while i < len(args):
        a = args[i]
        if a == '--top':
            top = int(args[i + 1]); i += 1
        elif a == '-n':
            nth = int(args[i + 1]); i += 1
        elif a == '--prompts':
            prompts = True
        else:
            path = a
        i += 1
    if path is None:
        path = pick(nth)
    global AGENT_FILE
    AGENT_FILE = '/subagents/' in os.path.abspath(path)      # an agent's own transcript: every record is a sidechain record
    if not path or not os.path.exists(path):
        print('no transcript'); return 1

    calls = {}            # tool_use id -> (kind, head, order)
    order = 0
    res = {}              # id -> (size, is_error)
    human = []
    seen_req = set()
    tot = collections.Counter()
    max_ctx = 0
    ctx_series = []
    agents = []
    summaries = 0
    t0 = t1 = None
    for line in open(path, encoding='utf-8', errors='replace'):
        try:
            o = json.loads(line)
        except ValueError:
            continue
        t = o.get('type')
        if o.get('isSidechain') and not AGENT_FILE:
            continue
        ts = o.get('timestamp')
        if ts and t in ('user', 'assistant'):
            t0 = t0 or ts
            t1 = ts
        if t == 'assistant':
            msg = o.get('message') or {}
            rid = o.get('requestId')
            u = msg.get('usage') or {}
            if rid and rid not in seen_req:
                seen_req.add(rid)
                tot['requests'] += 1
                tot['out'] += u.get('output_tokens', 0)
                tot['in'] += u.get('input_tokens', 0)
                tot['cw'] += u.get('cache_creation_input_tokens', 0)
                tot['cr'] += u.get('cache_read_input_tokens', 0)
                ctx = u.get('input_tokens', 0) + u.get('cache_creation_input_tokens', 0) + u.get('cache_read_input_tokens', 0)
                ctx_series.append(ctx)
                max_ctx = max(max_ctx, ctx)
            for b in msg.get('content') or []:
                if isinstance(b, dict) and b.get('type') == 'tool_use':
                    inp = b.get('input') or {}
                    k = kind_of(b.get('name', '?'), inp)
                    head = inp.get('command') or inp.get('file_path') or inp.get('description') or inp.get('skill') or ''
                    head = ' '.join(str(head).split())
                    order += 1
                    calls[b.get('id')] = (k, head, order)
                    if b.get('name') == 'Agent':
                        agents.append((b.get('id'), inp.get('subagent_type', '?'), inp.get('model', '-'),
                                       inp.get('description', ''), len(str(inp.get('prompt', '')))))
        elif t == 'user':
            msg = o.get('message') or {}
            c = msg.get('content')
            if (o.get('origin') or {}).get('kind') == 'human' or (isinstance(c, str) and o.get('promptSource')):
                txt = c if isinstance(c, str) else ' '.join(b.get('text', '') for b in c if isinstance(b, dict))
                human.append((ts, ' '.join(txt.split())))
            if isinstance(c, list):
                for b in c:
                    if isinstance(b, dict) and b.get('type') == 'tool_result':
                        res[b.get('tool_use_id')] = (size_of(b.get('content')), bool(b.get('is_error')))
        elif t == 'system' and 'compact' in json.dumps(o)[:400].lower():
            summaries += 1

    print('== %s' % os.path.basename(path))
    print('   %s .. %s | owner prompts %d | requests %d | tool calls %d | context summaries %d'
          % ((t0 or '?')[:16], (t1 or '?')[11:16], len(human), tot['requests'], len(calls), summaries))
    print('   tokens: output %d | fresh input %d | cache written %d | cache read %d | largest context %d'
          % (tot['out'], tot['in'], tot['cw'], tot['cr'], max_ctx))
    if ctx_series:
        step = max(1, len(ctx_series) // 12)
        print('   context over the session (k tokens): ' + ' '.join('%d' % (x // 1000) for x in ctx_series[::step]))
        sim, clears = replay(ctx_series)
        real = sum(ctx_series)
        print('   read again on every request: %dk on average; with a /clear at each %dk (rough): %d restarts, %d%% less'
              % (real // len(ctx_series) // 1000, LIMIT // 1000, clears,
                 round(100.0 * (real * READ - sim * READ - clears * RESTART * WRITE) / (real * READ))))
        cost = tot['cr'] * READ + tot['cw'] * WRITE + tot['out'] * OUT + tot['in']
        print('   share of the cost (assumed prices: read %.1f, cache write %.1f, output %.1f of the input price): reading the context again %d%%, '
              'writing it %d%%, output %d%%' % (READ, WRITE, OUT, round(100 * tot['cr'] * READ / cost), round(100 * tot['cw'] * WRITE / cost),
                                              round(100 * tot['out'] * OUT / cost)))
        idle = sum(1 for ts, txt in human if txt.startswith('<task-notification>'))
        if idle:
            print('   background-job notifications: %d (each is one more request at the full context)' % idle)
    if prompts or len(human) <= 12:
        print('== owner prompts')
        for ts, txt in human:
            print('   %s  %s' % ((ts or '')[11:16], txt[:150]))

    by = collections.defaultdict(lambda: [0, 0, 0])
    for cid, (k, head, _) in calls.items():
        sz, err = res.get(cid, (0, False))
        by[k][0] += 1; by[k][1] += sz; by[k][2] += err
    allsz = sum(v[1] for v in by.values()) or 1
    print('== tool results by kind (calls, characters returned, share, failed)')
    for k, v in sorted(by.items(), key=lambda kv: -kv[1][1])[:top]:
        print('   %-34s %4d %9d %5.1f%% %3d' % (k[:34], v[0], v[1], 100.0 * v[1] / allsz, v[2]))
    print('   %-34s %4d %9d' % ('(all)', len(calls), allsz))

    print('== largest single results')
    big = sorted(((res.get(cid, (0, False))[0], k, head, n) for cid, (k, head, n) in calls.items()), reverse=True)[:top]
    for sz, k, head, n in big:
        print('   %7d  #%-4d %-22s %s' % (sz, n, k[:22], head[:110]))

    fails = [(n, k, head) for cid, (k, head, n) in calls.items() if res.get(cid, (0, False))[1]]
    print('== failed calls: %d' % len(fails))
    for n, k, head in fails[:top]:
        print('   #%-4d %-22s %s' % (n, k[:22], head[:120]))

    rep = collections.Counter()
    for cid, (k, head, n) in calls.items():
        rep[(k, re.sub(r'\s+', ' ', head)[:160])] += 1
    reps = [(c, k, h) for (k, h), c in rep.items() if c >= 3]
    print('== the same command three times or more: %d' % len(reps))
    for c, k, h in sorted(reps, reverse=True)[:top]:
        print('   x%-3d %-22s %s' % (c, k[:22], h[:110]))

    print('== agents started: %d' % len(agents))
    for cid, typ, model, desc, plen in agents:
        sz, err = res.get(cid, (0, False))
        print('   %-14s model %-7s brief %6d chars  report %6d chars%s  %s'
              % (typ[:14], model, plen, sz, ' FAILED' if err else '', desc[:50]))
    ags = agent_stats(path)
    print('== agents (tokens of the sub-agents: %d)' % len(ags))
    for a in ags:
        print('   ' + agent_line(a))
    if ags:
        main_units = tot['cr'] * READ + tot['cw'] * WRITE + tot['out'] * OUT + tot['in']
        print('   agents: %.0fk units, main session: %.0fk units' % (sum(a['units'] for a in ags) / 1000, main_units / 1000))
    return 0


if __name__ == '__main__':
    sys.exit(main())
