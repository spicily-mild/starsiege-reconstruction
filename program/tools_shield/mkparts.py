# splits recon/program/code/shieldState.cpp (the whole draft) into the partial files that swap (exact runs); run from the repo root
import re
src = open('recon/program/code/shieldState.cpp').read().split('\n')
# chunks start at lines beginning with "// 0x"
starts = [i for i, l in enumerate(src) if re.match(r'// 0x[0-9a-f]{6}', l)]
chunks = {}
for k, i in enumerate(starts):
    j = starts[k + 1] if k + 1 < len(starts) else len(src)
    chunks[int(src[i][5:11], 16)] = '\n'.join(src[i:j]).rstrip('\n') + '\n'
def body(*addrs): return '\n'.join(chunks[a] for a in addrs)
hdr = '''#include "shieldState.h"
#include <string.h>
#include <stdlib.h>
#include <m_trig.h>
#include <tVector.h>
#include <math.h>
'''
common = ('// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), %s of the ShieldState file (retail 0x465474-0x466f1c; the whole draft is\n'
          '// shieldState.cpp, which holds the bounds evidence and the notes; names are GUESSES, see shieldState.h). Retail range %s.\n')
glob = '''// the three lists the static initialiser at the end builds (0x71f434 / 0x71f444 / 0x71f454); filled by the find-or-create functions
VectorPtr<ShieldDefinition *> shieldDefinitions;                      // 0x71f434 (the dat plugin 0x4188d4 sets its fields)
VectorPtr<ShieldModulatorDefinition *> shieldModulatorDefinitions;    // 0x71f444
VectorPtr<ShieldAmplifierDefinition *> shieldAmplifierDefinitions;    // 0x71f454

'''
parts = [
 ('p1', '0x465474-0x465564', '', [0x465474, 0x465500, 0x465548, 0x465560]),
 ('p2', '0x465630-0x4656d4', '', [0x465630, 0x46565c]),
 ('p3', '0x4656d4-0x465738', '', [0x4656d4, 0x465704]),
 ('p4', '0x465738-0x4658a4', '', [0x465738, 0x465774, 0x465784, 0x4657bc, 0x4657f4, 0x465818, 0x465840, 0x465850]),
 ('p5', '0x465bf0-0x465e34', 'struct ShieldHitSource { char pad[0x154]; float f154; float f158; float f15c; };\nShieldHitSource *sub_4487dc(int id);   // 0x4487dc (as esDamage.h)\n\n', [0x465bf0, 0x465dd0, 0x465dd8]),
 ('p6', '0x466168-0x466680', '', [0x466168, 0x466178, 0x466238, 0x4662f8, 0x466438]),
 ('p8', '0x466680-0x466800', '', [0x466680]),
 ('p9', '0x466800-0x466950', '', [0x466800]),
 ('p10', '0x466950-0x4669cc', '', [0x466950]),
 ('p11', '0x4669cc-0x466f1c', glob, [0x4669cc, 0x466b74, 0x466bf8, 0x466c84, 0x466cf8, 0x466d84, 0x466dc8, 0x466e3c]),
]
for name, rng, pre, addrs in parts:
    t = common % ('PART ' + name[1], rng) + hdr + '\n' + pre + body(*addrs)
    open('recon/program/code/shieldState_%s.cpp' % name, 'w').write(t)
    print(name, rng, len(addrs))
