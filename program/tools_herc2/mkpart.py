#!/usr/bin/env python3
"""mkpart.py DRAFT PART 'startaddr,startaddr,...' : write a partial file PART (recon/program/code/NAME.cpp) from the blocks of DRAFT
whose leading comment begins '// 0xADDR'. A block runs from its '// 0x' comment to the next top-level '// 0x' comment.
Blocks of one part must be contiguous in retail (checked by the caller)."""
import re, sys
draft, part, addrs = sys.argv[1], sys.argv[2], sys.argv[3].split(',')
src = open(draft).read()
parts = re.split(r'(?m)^(?=// 0x[0-9a-f]+(?:-\w+)? )', src)
head = parts[0]
blocks = {}
for b in parts[1:]:
    m = re.match(r'// 0x([0-9a-f]+(?:-\w+)?) ', b); blocks[m.group(1)] = b
import os
inc = ''.join(l + '\n' for l in head.split('\n') if l.startswith('#include') and not (os.environ.get('NOGRD') and 'grd' in l))
out = '// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 %s). A contiguous run of the exact\n// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).\n' % ', '.join('0x'+a.split('-')[0] for a in addrs)
out += inc + '\n' + '\n'.join(blocks[a].rstrip('\n') + '\n' for a in addrs)
open(part, 'w').write(out)
