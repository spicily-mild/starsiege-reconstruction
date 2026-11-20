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
print('== exchange'); print('\n'.join('  ' + l[:150] for l in run('python3', '-I', 'scripts/exchange_check.py', '/mnt/c/starsiege_exchange', '--me', 'reconstruction').splitlines()[-4:]))
print('== next targets (Tribes back-ports)'); print('\n'.join('  ' + l[:120] for l in run('python3', '-I', 'scripts/next_targets.py').splitlines()[:6]))
print('== Starsiege-only queue'); print('\n'.join('  ' + l[:120] for l in run('python3', '-I', 'scripts/class_queue.py', '--top', '5').splitlines()))
m = re.search(r'\*\*Pending owner questions[^*]*\*\*(.*?)\*\*Owner reminders', st, re.S)
print('== pending owner questions'); print('  ' + re.sub(r'\s+', ' ', m.group(1))[:600] if m else '  (none found)')
