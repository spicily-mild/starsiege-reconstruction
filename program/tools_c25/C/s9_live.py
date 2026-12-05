"""S9: do disjoint live ranges share a register? scope vs liveness. IDs 100.. ; a prints R:reg / S."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
D = lambda v, i: 'int %s = h(%d);' % (v, i)
V = {}
# a dies early (declared at top, scope = whole function), 4 heavier vars live later
V['early'] = 'int __fastcall early(int t) { %s %s %s\n %s %s %s %s\n %s return 0; }' % (D('a',100), U('a',3), D('b',101), D('c',102), D('d',103), D('e',104), '', U('b',9)+U('c',9)+U('d',9)+U('e',9))
# sequential top-level vars (no braces), 8 of them
V['seq8'] = 'int __fastcall seq8(int t) { ' + ' '.join(D('v%d'%i, 100+i) + U('v%d'%i, 3) for i in range(8)) + ' return 0; }'
# nested scope heavy inside: outer var a (rank low) used before and after inner block of 4 heavy vars
V['outerLow'] = 'int __fastcall outerLow(int t) { %s %s { %s %s %s %s %s } %s return 0; }' % (D('a',100), U('a',2), D('b',101), D('c',102), D('d',103), D('e',104), U('b',9)+U('c',9)+U('d',9)+U('e',9), U('a',1))
V['outerLow2'] = 'int __fastcall outerLow2(int t) { %s %s { %s %s %s %s %s } %s return 0; }' % (D('a',100), U('a',2), D('b',101), D('c',102), D('d',103), D('e',104), U('b',9)+U('c',9)+U('d',9)+U('e',9), '')
# var defined in a loop body, used after the loop (extends)
V['sameTwice'] = 'int __fastcall sameTwice(int t) { int a = h(100); %s a = h(101); %s return 0; }' % (U('a',3), U('a',3))
out, log = build('s9', V)
print(log[-300:] if 'Error' in log else '')
for k in V:
    r = classify_raw(funcbytes('s9', k)); print('%-9s' % k, ' '.join('%d:%s' % (i, v) for i, v in sorted(r.items())))
