"""Cut work/vehord1/vehicleOrders.cpp into recon/program/code/vehicleOrders_p8/p9 (vehord1, 2026-12-03). usage: split.py PART:LO:HI ..."""
import re, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
src = open(ROOT + '/work/vehord1/vehicleOrders.cpp').read().split('\n')
blocks = {}; order = []; cur = None
for l in src:
    m = re.match(r'// 0x([0-9a-f]{6})\b', l)
    if m: cur = int(m.group(1), 16); blocks[cur] = []; order.append(cur)
    if cur is not None: blocks[cur].append(l)
for a in sys.argv[1:]:
    part, lo, hi = a.split(':'); lo = int(lo, 16); hi = int(hi, 16)
    addrs = [x for x in order if lo <= x <= hi]
    out = ['// Reconstruction (partial file p%s of vehicleOrders.cpp, Starsiege-only; vehord1 2026-12-03). Retail 1.000: %s' % (part, ', '.join('0x%x' % x for x in addrs)),
           '// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.',
           '// The `Vehicle *self = this` / `Vehicle *w = v` copies before a push call reproduce retail\'s lazy copy of `this` (inlined push helper with',
           '// its own parameter register); GroupWalk is a stack object whose members stay in memory like retail\'s SimSet iterator (guess of the form).',
           '#include "vehicleOrders.h"', '#include <stdlib.h>', '#include <stdio.h>', '#include <string.h>', '#include <math.h>', '']
    for x in addrs: out += blocks[x]
    while out and out[-1] == '': out.pop()
    open(ROOT + '/recon/program/code/vehicleOrders_p%s.cpp' % part, 'w').write('\n'.join(out) + '\n')
