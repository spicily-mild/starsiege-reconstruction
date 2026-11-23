"""Cut recon/program/code/guiServerInfo.cpp (whole-file draft) into guiServerInfo_p1.cpp (controller, 0x4fa8c4-0x4faf37) and
guiServerInfo_p2.cpp (list, 0x4fb02c-0x4fc1df). Run from the repo root."""
import re
src = open('recon/program/code/guiServerInfo.cpp').read()
head_end = src.index('namespace SimGui')
inc = src[:head_end]
inc_lines = [l for l in inc.split('\n') if l.startswith('#include') or l.startswith('// 0x') is False and False]
inc_block = '#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" first (C38, in this order)\n#include "grdFile.h"\n#include "simAction.h"\n#include "guiServerInfo.h"\n'
a_start = src.index('namespace SimGui')
a_end = src.index('// 0x6da3c8 / 0x6da3cc')
b_start = a_end
hand = src.index('// 0x4fada0')
a_text = src[a_start:hand] + '// 0x4fada0..0x4faf37 (the four client handlers and showMissionName) are NOT in this part: waitRoomDelegate_p5 calls them under the placeholder names SimGui::PageB_g::m4fada0 etc. (name_conflicts UNRESOLVED-AFTER-SWAP); they stay delinked until that caller is renamed.\n\n};\n'
p1 = ('// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoController, part 1 of guiServerInfo.cpp: retail 0x4fa8c4-0x4fad9f (the constructor and\n'
      '// onWake: 2 functions) and the data 0x6da280-0x6da3c7 (header literals, the literal, the vtable 0x6da2b0 and the\n'
      '// Responder vtable 0x6da384). Bounds and layout: guiServerInfo.cpp, guiServerInfo.h.\n' + inc_block + '\n' + a_text)
cmp_a = src.index('// 0x4fb02c')
cmp_b = src.index('namespace SimGui', cmp_a)
b_text = src[b_start:cmp_a] + '// 0x4fb02c: the row compare callback (compareServerRows) is NOT in this part: its bytes differ from retail in one idiom (see guiServerInfo.cpp); the retail copy stays delinked.\nint _USERENTRY compareServerRows(const void *pa, const void *pb);\n\n' + src[cmp_b:]
p2 = ('// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiServerInfoList, part 2 of guiServerInfo.cpp: retail 0x4fb21c-0x4fc1df (the list class: 10 functions; the row compare\n'
      '// callback 0x4fb02c before it is not written in this part) and the data 0x6da3c8-0x6da677 (statics, header literals, literals, the vtable 0x6da508 and the Responder vtable 0x6da634).\n'
      '// Bounds and layout: guiServerInfo.cpp, guiServerInfo.h.\n' + inc_block + '\n' + b_text)
open('recon/program/code/guiServerInfo_p1.cpp', 'w').write(p1)
open('recon/program/code/guiServerInfo_p2.cpp', 'w').write(p2)
