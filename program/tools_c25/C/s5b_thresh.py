"""S5b: threshold scan. 3 long-lived q (qpost uses after switch) vs case-local x (xu uses), y (yu uses). Table: R/S of q0..q2 and x,y per (qpost, xu=yu)."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from s5_prio_gen import gen
from c25lib import *
cfg = {}
for qp in (1, 3):
    for xu in range(2, 11): cfg['q%dx%d' % (qp, xu)] = dict(qpost=qp, xu=xu, yu=xu)
V = {k: gen(k, **v) for k, v in cfg.items()}
out, log = build('s5b', V)
for k, v in cfg.items():
    r = classify_raw(funcbytes('s5b', k))
    print('%-8s' % k, 'q:', ' '.join(r.get(900 + i, '-')[:1+2*(r.get(900+i,'-')!='-' and r.get(900+i)!='S')] for i in range(3)), '| x,y:', ' '.join(r.get(i, '?')[0] for i in (100,101)))
