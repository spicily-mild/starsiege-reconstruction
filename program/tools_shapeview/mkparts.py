"""mkparts.py: cuts the parts simGuiShapeView_pN.cpp out of the work draft recon/program/code/simGuiShapeView.cpp by marker comments.
usage (repo root): python3 -I recon/program/tools_shapeview/mkparts.py"""
import re
d = open('recon/program/code/simGuiShapeView.cpp').read()
def cut(a, b):
    i = d.index(a); j = d.index(b, i) if b else len(d)
    return d[i:j]
HDR = '#include <string.h>\n#include <math.h>\n#include <dinput.h>\n#include "simTagDictionary.h"\n#include "guiShapeView_p.h"\n'
NEAR = cut('static inline bool nearEq', '\nnamespace SimGui')
parts = {
 1: ('0x4ead94-0x4eb56f: onAdd, onRemove; _DATA = .dtb .dtf .sae (C38: the file\'s first literals, included from grdBlock.h grdFile.h simAction.h) and the literal "herc_pad.dts", 0x6d8a60-0x6d8a7b', '#include "grdBlock.h"\n#include "grdFile.h"\n#include "simAction.h"\n', cut('// 0x4ead94 (slot 13)', '// 0x4eb570 (GUESS 0.3)')),
 2: ('0x4eb7b0-0x4ebd6b: setVisible, onPreRender, setMarker; _DATA = the literal "GuiShapeView::shape" 0x6d8a7c-0x6d8a8f', NEAR, cut('// 0x4eb7b0 (slot 39)', '// file-level point array')),
 3: ('0x4ed094-0x4ed8c3: drawBox, the mouse and key handlers, setAngles, inspectRead/Write, write, read (and the file-level PointArray); no literals', '', cut('// file-level point array', '// 0x4edbb8 (slot 61)')),
4: ('0x4edbb8-0x4edbbf: becomeFirstResponder (slot 61); no data', '', cut('// 0x4edbb8 (slot 61)', None).rstrip().rstrip(';').rstrip('}')),
}
for n, (what, pre, body) in parts.items():
    t = ('// Reconstruction (partial file p%d of simGuiShapeView.cpp, retail 1.000 %s). The constructor 0x4eac30 (it emits the vtables, C30)\n'
         '// is not in any part. Bounds of the whole 1999 file and the layout evidence: see simGuiShapeView.cpp and guiShapeView_p.h. Names are GUESSES (0.3-0.4).\n' % (n, what))
    t += (pre if n == 1 else '') + HDR + (pre if n != 1 else '') + '\nnamespace SimGui\n{\n\n' + body.rstrip('\n') + '\n\n};\n'
    open('recon/program/code/simGuiShapeView_p%d.cpp' % n, 'w').write(t)
