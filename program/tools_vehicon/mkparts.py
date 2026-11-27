"""mkparts.py: cuts the parts simGuiVehIcon_pN.cpp out of the work draft recon/program/code/simGuiVehIcon.cpp by marker comments.
usage (repo root): python3 -I recon/program/tools_vehicon/mkparts.py"""
d = open('recon/program/code/simGuiVehIcon.cpp').read()
def cut(a, b):
    i = d.index(a); j = d.index(b, i) if b else len(d)
    return d[i:j]
HDR = '#include <string.h>\n#include <stdlib.h>\n#include "guiVehIcon_p.h"\n#include "simTagDictionary.h"\n\nextern const char *currentRaceName;      // retail 0x74c198 (SaveGame.h)\n'
tail = cut('// 0x50332c (slot 11)', None).rstrip().rstrip(';').rstrip('}')
parts = {
 1: ('0x502db0-0x50367b: all 14 functions of the GuiVehIcon file (onAdd .. read, drawFrame included); _DATA = "Ghostherc_cybrid.bmp", "Ghostherc_human.bmp", "IDBMP_*" 0x6db643-0x6db673. The static initialiser 0x50367c is not in a part', 'extern RandomGen iconRandom;   // retail 0x722690, constructed by the static initialiser 0x50367c (not in a part)\n', cut('// 0x502db0 (slot 13)', None).rstrip().rstrip(';').rstrip('}')),
}
for n, (what, pre, body) in parts.items():
    t = ('// Reconstruction (partial file p%d of simGuiVehIcon.cpp, retail 1.000 %s). The constructor is not in this file (0x4d1700, another TU).\n'
         '// Bounds of the whole 1999 file and the layout evidence: see simGuiVehIcon.cpp and guiVehIcon_p.h. Names are GUESSES (0.2-0.4).\n' % (n, what))
    t += HDR + pre + '\nnamespace SimGui\n{\n\n' + body.rstrip('\n') + '\n\n};\n'
    open('recon/program/code/simGuiVehIcon_p%d.cpp' % n, 'w').write(t)
