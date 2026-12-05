"""S3: 6 simultaneously live int vars a0..a5 (defined first in order, then used in straight line, use-block order = 'order').
Weights = number of uses. Prints per var: uses -> register (ebx/esi/edi/ebp) or S. Shows rank->register order and who is spilled."""
import sys, itertools; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def gen(name, uses, order=None, defs=None, loop=False):
    n = len(uses); order = order or list(range(n)); defs = defs or list(range(n))
    s = 'int __fastcall %s(int t)\n{\n' % name
    for i in defs: s += ' int a%d = h(%d);\n' % (i, 100 + i)
    body = ''
    for i in order: body += ' '.join('g1(a%d);' % i for _ in range(uses[i])) + '\n'
    if loop: s += ' for (int j = 0; j < t; j++) {\n' + body + ' }\n'
    else: s += body
    return s + ' return 0;\n}\n'
cases = {
 'eq':       dict(uses=[3]*6),
 'asc':      dict(uses=[1,2,3,4,5,6]),
 'desc':     dict(uses=[6,5,4,3,2,1]),
 'mid':      dict(uses=[2,6,2,5,2,4]),
 'lastBig':  dict(uses=[2,2,2,2,2,9]),
 'ordRev':   dict(uses=[3]*6, order=[5,4,3,2,1,0]),
 'defRev':   dict(uses=[3]*6, defs=[5,4,3,2,1,0]),
 'asc_ordRev': dict(uses=[1,2,3,4,5,6], order=[5,4,3,2,1,0]),
 'loopEq':   dict(uses=[3]*6, loop=True),
 'loopAsc':  dict(uses=[1,2,3,4,5,6], loop=True),
}
V = {k: gen(k, **v) for k, v in cases.items()}
out, log = build('s3', V)
for k, v in cases.items():
    r = classify_raw(funcbytes('s3', k))
    print('%-10s' % k, ' '.join('u%d:%s' % (v['uses'][i], r.get(100 + i, '?')) for i in range(6)))
