# Cut recon/program/code/guiActiveList.cpp (the one draft) into partial files guiActiveList_pN.cpp at function starts.
# usage: python3 -I mkparts.py   (parts table below: name, first block address, last block address, retail range text)
import re, sys
src = open('/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/guiActiveList.cpp').read()
head_end = src.index('namespace SimGui')
body = src[src.index('{', head_end) + 1:src.rindex('};')]
# blocks start at '// 0x4f....' lines
starts = [m.start() for m in re.finditer(r'^// 0x4f[0-9a-f]{3}', body, re.M)]
blocks = {}
for i, a in enumerate(starts):
    b = starts[i + 1] if i + 1 < len(starts) else len(body)
    addr = int(body[a + 3:a + 11], 16)
    blocks[addr] = body[a:b]
PARTS = [
    ('p1', 0x4f639c, 0x4f6564, 'setNumCols .. addObject(obj, cell): retail 0x4f639c-0x4f6618 (9 functions of GuiActiveArray)'),
    ('p2', 0x4f6684, 0x4f6740, 'layoutCell, layoutAll: retail 0x4f6684-0x4f677c'),
    ('p3', 0x4f6b3c, 0x4f6f18, 'write, read, inspectWrite, inspectRead, scroll_Line_V of GuiActiveArray: retail 0x4f6b3c-0x4f6f20'),
    ('p4', 0x4f6f6c, 0x4f705c, 'GuiActiveList addObject, appendControl, relayout: retail 0x4f6f6c-0x4f7098'),
    ('p5', 0x4f73dc, 0x4f77f4, 'GuiActiveList scrollTo, write, read, inspectWrite, inspectRead, scroll_Line_V: retail 0x4f73dc-0x4f77fc'),
]
for name, first, last, text in PARTS:
    keys = [k for k in sorted(blocks) if first <= k <= last]
    out = ('// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part %s of guiActiveList.cpp (the draft with the\n'
           '// bounds, evidence and notes on the functions that differ): %s. Layout and names (all GUESSES): guiActiveList.h.\n'
           '#include "guiActiveList.h"\n#include "simGuiActiveCtrl.h"\n\n#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)\n\n'
           'namespace SimGui\n{\n\n') % (name, text)
    out += ''.join(blocks[k] for k in keys).rstrip('\n') + '\n\n};\n'
    open('/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/guiActiveList_%s.cpp' % name, 'w').write(out)
    print(name, ['%x' % k for k in keys])
