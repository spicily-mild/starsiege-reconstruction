"""One-screen session start (token saver): figures, last check, exchange, parked swaps, queue top, open owner questions.
usage: python3 -I scripts/session_start.py     (reads docs/STATUS.md, tools/swaps.txt, work/check_full.log; runs exchange_check and class_queue)"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
def rd(p):
    try: return open(p, errors='replace').read()
    except OSError: return ''
def run(*a):
    p = subprocess.run(list(a), capture_output=True, text=True, errors='replace'); return (p.stdout + p.stderr).strip()
st = rd('docs/STATUS.md')
print('== figures'); [print(l[:170]) for l in st.splitlines() if re.match(r'- (swaps|last relink|status table|from source|second tier)', l)]
log = rd('work/check_full.log'); print('== last full check:', log.strip().splitlines()[-1] if log.strip() else 'none', '| log age %d min' % ((__import__('time').time() - os.path.getmtime('work/check_full.log')) / 60) if os.path.exists('work/check_full.log') else '')
print('== git:', run('git', 'log', '--oneline', '-1')[:100], '| dirty files:', len(run('git', 'status', '--short').splitlines()), '| recon dirty:', len(run('git', '-C', 'recon', 'status', '--short').splitlines()))
print('== parked swaps (tools/swaps.txt)')
for l in rd('tools/swaps.txt').splitlines():
    if l.startswith('# parked'): m = re.search(r'recon/\S+', l); print('  %-34s %s' % (m.group(0).split('/')[-1] if m else '?', re.sub(r'^# parked \(', '', l)[:110]))
ex = run('python3', '-I', 'scripts/exchange_check.py', '/mnt/c/starsiege_exchange', '--me', 'reconstruction').splitlines()
k = next((i for i, l in enumerate(ex) if l.startswith('---')), 0)        # from "new or changed" on, plus every ERROR and TWICE line above it
print('== exchange (requests to us, answered ones, our own open ones by addressee; TWICE = one table from two projects)')
print('\n'.join('  ' + l[:190] for l in ([l for l in ex[:k] if l.startswith(('ERROR', 'TWICE', 'WAIT'))] + ex[k:])[:40]))
ht = [l for l in run('python3', '-I', 'scripts/held_twice.py').splitlines() if l.startswith('DIFFERS') and 'ours newer' in l and 'handoff/SKILL.md' not in l]   # each project's own handoff skill shares the name only   # owner 2026-11-25: the others must not fall behind
print('== the others hold an older copy of ours (held_twice.py; tell them in a note, N-013 form): %d' % len(ht))
print('== ' + '\n'.join('  ' + l[:170] if i else l for i, l in enumerate(run('python3', '-I', 'scripts/notes_for_us.py', '--brief').splitlines())))   # 2026-11-28 (N-049): notes without a request id were marked read unanswered
print('\n'.join('  ' + re.sub(r'\s+', ' ', l)[:150] for l in ht[:8]))
print('== next targets (Tribes back-ports)'); nt = run('python3', '-I', 'scripts/next_targets.py').splitlines(); cut = next((i for i, l in enumerate(nt) if l.startswith('-- Tribes files retail anchors')), len(nt)); print('\n'.join('  ' + l[:200] for l in nt[:6] + ['   (rows 5 on of the table: next_targets.py)'] * (cut > 7) + nt[cut:]))   # 2026-11-27: the whole section (it names what it cuts); 7 lines of it hid fearGuiIRCBanControl.cpp
print('== work lists audit (scripts/work_coverage.py):'); print('  ' + run('python3', '-I', 'scripts/work_coverage.py', '--line'))
print('== names known only at another build\'s address (scripts/names_without_retail.py):'); print('  ' + run('python3', '-I', 'scripts/names_without_retail.py', '--line'))
print('== Starsiege-only queue'); print('\n'.join('  ' + l[:120] for l in run('python3', '-I', 'scripts/class_queue.py', '--top', '5').splitlines()))
m = re.search(r'\*\*Pending owner questions[^*]*\*\*(.*?)\*\*(?:Decisions in force|Owner reminders)', st, re.S)
print('== pending owner questions')      # one line per question (the list in STATUS holds open ones only), 230 characters each
for q in ([x for x in m.group(1).split('\n') if x.strip()] if m else ['(none found)']): print('  ' + re.sub(r'\s+', ' ', q)[:230])
print('== tokens:', run('python3', '-I', 'scripts/session_review.py', '--last').strip())   # 2026-11-23: the context read again on every request is the cost
