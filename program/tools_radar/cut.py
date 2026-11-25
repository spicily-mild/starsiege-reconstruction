"""Cut contiguous partial files from the work draft recon/program/code/simGuiHudRadar.cpp (functions preceded by `// 0xADDR` lines).
usage: python3 -I cut.py NAME LO HI [--defs] [--hdr]    -> writes recon/program/code/NAME.cpp with the functions LO <= addr < HI
  --defs  keep the data definitions block (// @@DEFS-BEGIN..END) in this part; otherwise they are dropped and the statics are declared extern
  --bss   keep the definition of radarConsts (the static constructor group 0x5190ec belongs to the part that defines it)
  --hdr   keep the light header includes (grdBlock.h, grdFile.h, simAction.h; their literals sit at the start of the file's data)
The draft's text before the first `// 0x` comment is the prelude of every part."""
import re, sys
name, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
defs = '--defs' in sys.argv; hdr = '--hdr' in sys.argv; bss = '--bss' in sys.argv
src = open('recon/program/code/simGuiHudRadar.cpp').read()
tail = '}; // namespace SimGui'
body = src[:src.rindex(tail)]
blocks = re.split(r'(?m)^(?=// 0x[0-9a-f]+)', body)
prelude, funcs = blocks[0], blocks[1:]
out = []
for b in funcs:
    a = int(re.match(r'// (0x[0-9a-f]+)', b).group(1), 16)
    if lo <= a < hi:
        out.append(b.rstrip('\n') + '\n\n')
if not defs:
    prelude = re.sub(r'// @@DEFS-BEGIN.*?// @@DEFS-END\n', 'extern bool constsMade;\nextern float wedgeB;\nextern float wedgeA;\nextern int wedgeMode;\n', prelude, flags=re.S)
if not bss:
    prelude = re.sub(r'// @@BSS-BEGIN.*?// @@BSS-END\n', '', prelude, flags=re.S)
if not hdr:
    prelude = re.sub(r'#include "grdBlock.h".*\n#include "grdFile.h"\n#include "simAction.h"\n', '', prelude)
head = '// Reconstruction (partial file of the HudMtrRadar file, retail 1.000 0x%x-0x%x). Cut from recon/program/code/simGuiHudRadar.cpp (the work draft with the evidence).\n' % (lo, hi)
open('recon/program/code/%s.cpp' % name, 'w').write(head + prelude + ''.join(out) + tail + '\n')
print(name, len(out), 'functions')
