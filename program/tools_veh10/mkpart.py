"""veh10: cut a part file from the draft vehicle_m5.cpp: mkpart.py PARTNAME 'retail range text' FIRST_ADDR LAST_ADDR_EXCLUSIVE_MARKER|END  (functions are the blocks that start with a comment line '// 0xADDR'; FIRST_ADDR is the hex text of the first block, the cut ends before the block whose address text is LAST or at the end)."""
import sys, re
name, rng, first, last = sys.argv[1:5]
src = open('recon/program/code/vehicle_m5.cpp').read()
i0 = src.index('// 0x' + first)
if last == 'END': i1 = len(src)
else: i1 = src.index('// 0x' + last)
head = src[:src.index('// 0x467d54')]
# keep the head (includes + inline helpers) but rename the first comment
lines = head.split('\n')
lines[0] = "// Reconstruction (part %s of the Vehicle file A head, Starsiege-only; retail 1.000 %s; matcher veh10). A copy of the functions of vehicle_m5.cpp (draft, which holds the bounds and the evidence). All names are GUESSES, see vehicle_p.h and vehicle_m5.h." % (name[len('vehicle_'):], rng)
open('recon/program/code/%s.cpp' % name, 'w').write('\n'.join(lines) + src[i0:i1].rstrip('\n') + '\n')
