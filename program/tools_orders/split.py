"""Cut recon/program/code/vehicleOrders.cpp into partial files (HARNESS "Partial files"). usage: split.py  (reads RUNS below)
Blocks start at a line `// 0xADDR` (first such line after the preamble) and run to the next one; the `Vector<ManeuverZone> zoneTable`
definition travels with the run that holds 0x4ad7a0."""
import re, sys, os
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
src = open(ROOT + '/recon/program/code/vehicleOrders.cpp').read().split('\n')
blocks = {}; order = []; cur = None
for l in src:
    m = re.match(r'// 0x([0-9a-f]{6})\b', l)
    if m: cur = int(m.group(1), 16); blocks[cur] = []; order.append(cur)
    if cur is not None: blocks[cur].append(l)
RUNS = [  # (part, first address, last address)
 (1, 0x4abbe0, 0x4abca8),
 (2, 0x4abe70, 0x4abe70),
 (7, 0x4ac1d4, 0x4ac1d4),
 (3, 0x4ac4f4, 0x4ac798),
 (4, 0x4ac884, 0x4aca6c),
 (5, 0x4ad1e0, 0x4ad1e0),
 (6, 0x4ad648, 0x4ad7a0),
]
if len(sys.argv) > 1: RUNS = [(int(a.split(':')[0]), int(a.split(':')[1], 16), int(a.split(':')[2], 16)) for a in sys.argv[1:]]
for part, a, b in RUNS:
    addrs = [x for x in order if a <= x <= b]
    out = ['// Reconstruction (partial file p%d of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x%x: %s' % (part, a, ', '.join('0x%x' % x for x in addrs)),
           '// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.',
           '#include "vehicleOrders.h"'] + (['#include "simGame.h"'] if 0x4abbe0 in addrs else []) + ['#include <stdlib.h>', '#include <stdio.h>', '#include <string.h>', '#include <math.h>', '']
    for x in addrs: out += blocks[x]
    while out and out[-1] == '': out.pop()
    txt = '\n'.join(out) + '\n'
    if 0x4ad7a0 in addrs and 'zoneTable;' not in txt: txt += '\nVector<ManeuverZone> zoneTable;\n'
    open('%s/recon/program/code/vehicleOrders_p%d.cpp' % (ROOT, part), 'w').write(txt)
    print('p%d: %s' % (part, ' '.join('%x' % x for x in addrs)))
