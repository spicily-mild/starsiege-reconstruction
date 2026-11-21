"""veh10: reorder the function blocks of vehicle_m5.cpp (blocks start at a line '// 0xADDR') into retail address order."""
import re
p = 'recon/program/code/vehicle_m5.cpp'
s = open(p).read()
parts = re.split(r'(?m)^(?=// 0x[0-9a-f]{6} )', s)
head, blocks = parts[0], parts[1:]
blocks = [b.rstrip('\n') + '\n' for b in blocks]
blocks.sort(key=lambda b: int(b[5:11], 16))
open(p, 'w').write(head + '\n'.join(blocks))
