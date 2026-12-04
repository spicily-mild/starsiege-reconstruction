"""Park or unpark a line of tools/swaps.txt without hand edits. usage: python3 -I scripts/swaps.py park NAME "reason" | unpark NAME | list
NAME = recon file stem (simGuiFancyList). park writes `# parked (reason): <line>`; unpark restores the line and drops the comment line above it
if that comment starts with '#' and holds no recon path."""
import os, re, sys
P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools/swaps.txt')
L = open(P).read().split('\n'); a = sys.argv[1:]
hit = lambda l, n: re.search(r'recon/\S*/%s\.(cpp|asm)\b' % re.escape(n), l, re.I)
if a[:1] == ['list']:
    for l in L:
        m = re.search(r'recon/\S+', l)
        if m: print('PARKED' if l.startswith('# parked') else 'active', m.group(0))
elif a[:1] == ['park'] and len(a) == 3:
    n = [i for i, l in enumerate(L) if not l.startswith('#') and hit(l, a[1])]
    if len(n) != 1: sys.exit('%d active lines match %s' % (len(n), a[1]))
    L[n[0]] = '# parked (%s): %s' % (a[2], L[n[0]]); print('parked', a[1])
elif a[:1] == ['unpark'] and len(a) == 2:
    n = [i for i, l in enumerate(L) if l.startswith('# parked') and hit(l, a[1])]
    if len(n) != 1: sys.exit('%d parked lines match %s' % (len(n), a[1]))
    L[n[0]] = L[n[0]][L[n[0]].rindex('): recon/') + 3:]   # the reason may hold paths and ')' (167th: index('recon/') cut inside the reason); print('unparked', a[1], '- now run tools/check_state --full')
else: sys.exit(__doc__)
open(P, 'w').write('\n'.join(L))
