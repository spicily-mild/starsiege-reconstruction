# splits recon/program/code/navigation.cpp (the whole draft) into partial files (exact runs); run from the repo root:  python3 recon/program/tools_nav/mkparts.py
import re
src = open('recon/program/code/navigation.cpp').read().split('\n')
starts = [i for i, l in enumerate(src) if re.match(r'// 0x[0-9a-f]{6}', l)]
chunks = {}
for k, i in enumerate(starts):
    j = starts[k + 1] if k + 1 < len(starts) else len(src)
    chunks[int(src[i][5:11], 16)] = '\n'.join(src[i:j]).rstrip('\n') + '\n'
def body(*addrs): return '\n'.join(chunks[a] for a in addrs)
hdr = '''#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>
'''
common = ('// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), %s of the Navigation file (retail 0x484464-0x4882f0; the whole draft is\n'
          '// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range %s.\n')
parts = [
 ('p1', '0x484624-0x48473c', [0x484624, 0x484658, 0x4846c0]),
 ('p2', '0x4852b8-0x48536c', [0x4852b8]),
 ('p3', '0x485db4-0x485e14', [0x485db4, 0x485dd8]),
 ('p4', '0x485fe8-0x486210', [0x485fe8, 0x486114]),
 ('p5', '0x4866d4-0x486818', [0x4866d4, 0x486788]),
 ('p6', '0x486bb0-0x486c18', [0x486bb0]),
]
for name, rng, addrs in parts:
    t = common % ('PART ' + name[1], rng) + hdr + '\n' + body(*addrs)
    open('recon/program/code/navigation_%s.cpp' % name, 'w').write(t)
    print(name, rng, len(addrs))
