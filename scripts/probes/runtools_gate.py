#!/usr/bin/env python3
"""Gate of the 2026-12-06 repairs of scripts/swarm_cost.py (A1-A3) and scripts/probes/unit_wave_args.py (--check, lib rule).
usage (repo root): python3 -I scripts/probes/runtools_gate.py       prints one line per check and GATE PASSED / GATE FAILED (n)
Needs the workflow journals under ~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/ (a check whose journal is gone is
printed as SKIPPED and counted, not passed). Scratch: work/t191/runtools/ (the pre-change swarm_cost.py from git rev 8e92c426 runs there)."""
import glob, json, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
W = os.path.expanduser('~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege')
SCR = 'work/t191/runtools'; fails = 0; skipped = 0


def run(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)


def check(name, ok, detail=''):
    global fails
    print('%-60s %s %s' % (name, 'ok' if ok else 'FAILED', detail))
    if not ok: fails += 1


def find(rid):
    g = glob.glob('%s/*/subagents/workflows/%s' % (W, rid)); return g[0] if g else None


def swarm(path, *extra, script='scripts/swarm_cost.py'): return run([sys.executable, '-I', script, path, '--dry'] + list(extra))


# the pre-change tool, in a mirror tree (the tool takes its root from its own location)
old = SCR + '/orig'; os.makedirs(old + '/scripts', exist_ok=True)
for d in ('tables', 'tools'):
    if not os.path.exists(old + '/' + d): os.symlink(os.path.abspath(d), old + '/' + d)
for f in glob.glob('scripts/*.py'):
    t = old + '/' + f
    if not os.path.exists(t) and 'swarm_cost' not in f: os.symlink(os.path.abspath(f), t)
open(old + '/scripts/swarm_cost.py', 'w').write(run(['git', 'show', '8e92c426:scripts/swarm_cost.py']).stdout)


def total_row(out): return [l for l in out.splitlines() if l.startswith('all ')][0].split()
# (a) wave 6 and the 186th's run
r = find('wf_758440eb-d48')
if not r: print('SKIPPED (a) wave 6 journal gone'); skipped += 1
else:
    o = swarm(r).stdout; t = total_row(o)
    check('(a) wave 6 B/kunit 0.96 (hand figure 0.96)', t[-1] == '0.96', 'prints ' + t[-1] + ', bytes in ' + t[-3])
    check('(a) wave 6 line "placed by the lead" for navmw14', re.search(r'navmw14: placed by the lead: ts3/esNavMarkerFp_w14_p1.cpp -> program/', o) is not None)
r = find('wf_34300317-0ad')
if not r: print('SKIPPED (a) 186th journal gone'); skipped += 1
else:
    o = swarm(r).stdout; t = total_row(o)
    check('(a) 186th run B/kunit 0.36 and 792 B (hand: +792 B, 0.36)', t[-1] == '0.36' and t[-3] == '792', 'prints %s, bytes in %s' % (t[-1], t[-3]))
    check('(a) 186th lines "placed by the lead" (3 functions)', o.count('placed by the lead') == 3)
# (b) three other runs: the same table as before the change
for rid in ('wf_f1378624-5ed', 'wf_e8ebdba9-fd8', 'wf_10244493-18d', 'wf_c65c6106-28c'):
    r = find(rid)
    if not r: print('SKIPPED (b) %s journal gone' % rid); skipped += 1; continue
    n = swarm(r).stdout; o = run([sys.executable, '-I', old + '/scripts/swarm_cost.py', r, '--dry']).stdout
    cut = lambda s: [l for l in s.splitlines() if not l.startswith(('left out', 'dry'))]
    check('(b) %s table unchanged (%d lines)' % (rid, len(cut(n))), cut(n) == cut(o) and len(cut(n)) > 3)
# (c) A2: one Agent-tool transcript and a session folder; A3
tr = glob.glob(W + '/74f4379b-c639-4813-8247-60b39ab7a49d/subagents/agent-ahercfw12-*.jsonl')
if not tr: print('SKIPPED (c) hercfw12 transcript gone'); skipped += 1
else:
    p = swarm(tr[0]); line = [l for l in p.stdout.splitlines() if 'hercfw12' in l or l.startswith('herc')]
    check('(c) A2 one Agent transcript costed (hercfw12)', p.returncode == 0 and bool(line), (line[0][:90] if line else p.stderr[-120:]))
    p2 = swarm(os.path.dirname(os.path.dirname(tr[0])))
    check('(c) A2 a session folder costed', p2.returncode == 0 and 'hercfw12' in p2.stdout)
    p3 = swarm(tr[0], '--total', '12000')
    check('(c) A3 --total 12000 refused with the message', p3.returncode != 0 and "harness's \"subagent tokens\"" in p3.stderr, p3.stderr.strip()[:110])
    p4 = swarm(tr[0], '--total', '9,999,999')
    check('(c) A3 a sane --total accepted', p4.returncode == 0 and 'harness total' in p4.stdout)
# (d) unit_wave_args
U = '.venv/bin/python'; S = 'scripts/probes/unit_wave_args.py'
a = json.load(open('recon/notes/classruns_2026-12-05_w6_args.json'))
for i in a['items']:
    if i['name'] == 'navmw14': i['lib'] = 'ts3'      # the launch slip of session 188 (the file itself says program)
os.makedirs(SCR, exist_ok=True); json.dump(a, open(SCR + '/w6_slip_args.json', 'w'))
o = run([U, '-I', S, '--check', SCR + '/w6_slip_args.json']).stdout
ref = [l for l in o.splitlines() if l.strip().startswith('REFUSED')]
check('(d) --check refuses navmw14 (lib ts3) and no other unit', len(ref) == 1 and 'navmw14' in ref[0] and 'lib ts3' in ref[0] and 'recon/program/code' in ref[0] or (len(ref) == 1 and 'navmw14' in ref[0] and 'lib ts3' in ref[0]), ref[0][:140] if ref else 'none')
o = run([U, '-I', S, '--check', 'recon/notes/classruns_2026-12-05_w6_args.json']).stdout
check('(d) the real w6 args file (says program): nothing refused', ' 0 refused' in o)
o = run([U, '-I', S, '--gate']).stdout
check('(d) its own --gate', 'PASSED' in o, o.strip()[-30:])
print('left out: %d checks skipped (journal gone); nothing else dropped' % skipped)
print('GATE PASSED' if not fails and not skipped else 'GATE FAILED (%d)' % (fails + skipped))
