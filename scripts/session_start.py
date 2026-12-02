"""One-screen session start (token saver): figures, last check, exchange, parked swaps, queue top, open owner questions.
usage: python3 -I scripts/session_start.py     (reads docs/STATUS.md, tools/swaps.txt, work/check_full.log; runs exchange_check and class_queue)
       python3 -I scripts/session_start.py --quick     a "Continue" soon after a /clear (2026-11-30): only what can have changed since the
           last full form: figures, whether the last full check still covers the sources, git, the exchange counts (no file lists), the
           work lists audit line, owner questions, tokens. It names what it leaves out, and it refuses (runs the full form) when the last
           full form is not recorded or more than 6 hours old (work/session_start.stamp, written by every full form).
Both forms print "== full check:" NOT needed / NEEDED: not needed when work/check_full.log ends in ALL CHECKS PASSED and no recon source
(.cpp .h .asm .inc) and no line of tools/swaps.txt is newer than it. The first session of a day runs the check whatever this says
(this PC flips bits); the line is for the sessions that follow within hours.
Gate (2026-11-30): 22 minutes after a passing check with no source touched, the full form printed 79 lines, 8,716 B in
59 s and --quick 23 lines, 2,314 B in 35 s (the exchange check is most of both); both said "full check: NOT needed"."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
def rd(p):
    try: return open(p, errors='replace').read()
    except OSError: return ''
def run(*a):
    p = subprocess.run(list(a), capture_output=True, text=True, errors='replace'); return (p.stdout + p.stderr).strip()
st = rd('docs/STATUS.md')
Q = '--quick' in sys.argv[1:]; STAMP = 'work/session_start.stamp'; T = __import__('time').time()
if Q and not (os.path.exists(STAMP) and T - os.path.getmtime(STAMP) < 6 * 3600):
    print('== --quick refused (the last full form is %s): this is the full form' % ('%.1f h old, limit 6 h' % ((T - os.path.getmtime(STAMP)) / 3600) if os.path.exists(STAMP) else 'not recorded')); Q = False
print('== figures'); [print(l[:170]) for l in st.splitlines() if re.match(r'- (swaps|last relink|status table|from source|second tier)', l)]
log = rd('work/check_full.log'); print('== last full check:', log.strip().splitlines()[-1] if log.strip() else 'none', '| log age %d min' % ((__import__('time').time() - os.path.getmtime('work/check_full.log')) / 60) if os.path.exists('work/check_full.log') else '')
lt = os.path.getmtime('work/check_full.log') if os.path.exists('work/check_full.log') else 0
newer = [f for f in ['tools/swaps.txt'] + [os.path.join(d, n) for d, ds, ns in os.walk('recon') if '.git' not in d.split(os.sep) for n in ns if n.endswith(('.cpp', '.h', '.asm', '.inc'))] if os.path.getmtime(f) > lt]
ok = 'ALL CHECKS PASSED' in (log.strip().splitlines() or [''])[-1]
print('== full check:', 'NOT needed (it passed %d min ago and no recon source or swaps line is newer)' % ((T - lt) / 60) if ok and not newer else 'NEEDED (%s): tools/check_full' % ('the last one did not pass' if not ok else '%d files newer than the log, e.g. %s' % (len(newer), newer[0])))
print('== git:', run('git', 'log', '--oneline', '-1')[:100], '| dirty files:', len(run('git', 'status', '--short').splitlines()), '| recon dirty:', len(run('git', '-C', 'recon', 'status', '--short').splitlines()))
un = [l[3:] for l in run('git', '-C', 'recon', 'status', '--short').splitlines() if l.startswith('??')]
if un: print('   recon UNTRACKED (an agent that outlived a /clear? read its report before anything else): ' + ', '.join(un[:6]) + (' ...' if len(un) > 6 else ''))
if not Q:
    print('== parked swaps (tools/swaps.txt)')
    for l in rd('tools/swaps.txt').splitlines():
        if l.startswith('# parked'): m = re.search(r'recon/\S+', l); print('  %-34s %s' % (m.group(0).split('/')[-1] if m else '?', re.sub(r'^# parked \(', '', l)[:110]))
ex = run('python3', '-I', 'scripts/exchange_check.py', '/mnt/c/starsiege_exchange', '--me', 'reconstruction').splitlines()
k = next((i for i, l in enumerate(ex) if l.startswith('---')), 0)        # from "new or changed" on, plus every ERROR and TWICE line above it
if Q: print('== exchange (counts only)'); print('\n'.join('  ' + l.strip()[:190] for l in ex if l.strip().startswith(('---', 'ERROR', 'TWICE', 'WAIT', 'RESULT'))))
else:
    print('== exchange (requests to us, answered ones, our own open ones by addressee; TWICE = one table from two projects)')
    print('\n'.join('  ' + l[:190] for l in ([l for l in ex[:k] if l.startswith(('ERROR', 'TWICE', 'WAIT'))] + ex[k:])[:40]))
    ht = [l for l in run('python3', '-I', 'scripts/held_twice.py').splitlines() if l.startswith('DIFFERS') and 'ours newer' in l and 'handoff/SKILL.md' not in l]   # each project's own handoff skill shares the name only   # owner 2026-11-25: the others must not fall behind
    print('== the others hold an older copy of ours (held_twice.py; tell them in a note, N-013 form): %d' % len(ht))
    print('== ' + '\n'.join('  ' + l[:170] if i else l for i, l in enumerate(run('python3', '-I', 'scripts/notes_for_us.py', '--brief').splitlines())))   # 2026-11-28 (N-049): notes without a request id were marked read unanswered
    print('\n'.join('  ' + re.sub(r'\s+', ' ', l)[:150] for l in ht[:8]))
if not Q:
    print('== next targets (Tribes back-ports)'); nt = run('python3', '-I', 'scripts/next_targets.py').splitlines(); cut = next((i for i, l in enumerate(nt) if l.startswith('-- Tribes files retail anchors')), len(nt)); print('\n'.join('  ' + l[:200] for l in nt[:6] + ['   (rows 5 on of the table: next_targets.py)'] * (cut > 7) + nt[cut:]))   # 2026-11-27: the whole section (it names what it cuts); 7 lines of it hid fearGuiIRCBanControl.cpp
print('== work lists audit (scripts/work_coverage.py):'); print('  ' + run('python3', '-I', 'scripts/work_coverage.py', '--line'))
if not Q:
    print('== names known only at another build\'s address (scripts/names_without_retail.py):'); print('  ' + run('python3', '-I', 'scripts/names_without_retail.py', '--line'))
    print('== Starsiege-only queue'); print('\n'.join('  ' + l[:120] for l in run('python3', '-I', 'scripts/class_queue.py', '--top', '5').splitlines()))
m = re.search(r'\*\*Pending owner questions[^*]*\*\*(.*?)\*\*(?:Decisions in force|Owner reminders)', st, re.S)
print('== pending owner questions')      # one line per question (the list in STATUS holds open ones only), 230 characters each
for q in ([x for x in m.group(1).split('\n') if x.strip()] if m else ['(none found)']): print('  ' + re.sub(r'\s+', ' ', q)[:230])
print('== tokens:', run('python3', '-I', 'scripts/session_review.py', '--last').strip())   # 2026-11-23: the context read again on every request is the cost
if Q: print('== --quick left out: parked swaps, exchange file lists, older copies the others hold, notes without a request id, next targets, names without a retail address, the Starsiege-only queue (full form %d min ago)' % ((T - os.path.getmtime(STAMP)) / 60))
else: open(STAMP, 'w').write(run('git', 'rev-parse', 'HEAD')[:12] + ' ' + run('git', '-C', 'recon', 'rev-parse', 'HEAD')[:12] + '\n')
# Last line (owner, 2026-12-02: "All", proposal 3 of the 145th review): the skill docs/STATUS.md names for the work in hand, so that loading
# it is not left to memory (since the 130th `starsiege-only` was loaded in 13 of 29 sessions, `handoff` in none of 76).
import re as _re, os as _os
_st = open(_os.path.join(_os.path.dirname(_os.path.dirname(_os.path.abspath(__file__))), 'docs', 'STATUS.md'), encoding='utf-8').read()
_m = _re.search(r'\*\*Skill to load:\*\*\s*`([A-Za-z0-9_-]+)`([^\n]*)', _st)
print('== LOAD THIS SKILL NOW (Skill tool): %s%s | before a /clear: handoff' % (_m.group(1), _m.group(2).rstrip()) if _m
      else '== skill to load: docs/STATUS.md has no line "**Skill to load:** `name`": add it (handoff step 4)')
