"""S10: frame slot of a spilled candidate vs plain stack locals (address-taken z, array buf) and vs a non-candidate (1-use) local.
Shows every h(ID) result store with its frame operand, in declaration order."""
import sys, re; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
D = lambda v, i: 'int %s = h(%d);' % (v, i)
def fn(name, pre, body):
    return 'int __fastcall %s(int t) { %s %s return 0; }' % (name, pre, body)
fill = ''.join(D('q%d' % i, 900 + i) for i in range(4)) 
fu = ' '.join(U('q%d' % i, 20) for i in range(4))
V = {}
# four heavy q live across; spilled candidates s1 s2 (5 uses) and plain: z (address taken), one-use w, buf
V['mix'] = fn('mix', 'int z = 0; g1((int)&z); ' + fill + ' char buf[8]; g1((int)buf);', D('s1',101) + D('w',102) + 'g1(w);' + D('s2',103) + U('s1',5) + U('s2',5) + fu)
V['mix2'] = fn('mix2', fill + ' char buf[8]; g1((int)buf); int z = 0; g1((int)&z);', D('w',102) + 'g1(w);' + D('s2',103) + D('s1',101) + U('s1',5) + U('s2',5) + fu)
V['spillonly'] = fn('spillonly', fill, D('s1',101) + D('s2',103) + D('s3',105) + U('s1',5) + U('s2',5) + U('s3',5) + fu)
out, log = build('s10', V)
print(log[-300:] if 'Error' in log else '')
for k in V:
    L = out[k].splitlines(); print('==', k, L[0])
    for i, l in enumerate(L):
        if re.search(r'h\$', l) and i + 1 < len(L): print('   ', L[i-1].strip().split('  ', 1)[-1], '|', L[i+1].strip().split('  ', 1)[-1])
        if 'lea' in l: print('   ', l.strip().split('  ', 1)[-1])
# --- round 2: spilled declared BEFORE plain locals; and spilled in nested block vs plain at top
V2 = {}
V2['spFirst'] = fn('spFirst', fill, D('s1',101) + D('s2',103) + 'char buf[8]; g1((int)buf); int z = 0; g1((int)&z);' + U('s1',5) + U('s2',5) + fu)
V2['spBlock'] = fn('spBlock', fill + 'char buf[8]; g1((int)buf);', '{ ' + D('s1',101) + D('s2',103) + ' int z = 0; g1((int)&z); ' + U('s1',5) + U('s2',5) + '} { ' + D('s3',105) + D('s4',107) + U('s3',5) + U('s4',5) + '}' + fu)
out2, log = build('s10b', V2)
for k in V2:
    L = out2[k].splitlines(); print('==', k, L[0])
    for i, l in enumerate(L):
        if re.search(r'h\$', l) and i + 1 < len(L): print('   ', L[i-1].strip().split('  ', 1)[-1], '|', L[i+1].strip().split('  ', 1)[-1])
        if 'lea' in l: print('   ', l.strip().split('  ', 1)[-1])
