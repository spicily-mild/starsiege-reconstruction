# Cut the drafts into the part files (draft_B.txt = file B; the A parts were cut by hand, read_blk.txt holds HudLayout::read).
D = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/'
B = open(D + 'tools_hudmgr/draft_B.txt').read()
def blk(start, end=None):
    i = B.index(start); j = B.index(end) if end else B.rindex("};")
    return B[i:j].rstrip() + "\n\n"
read = open(D + 'tools_hudmgr/read_blk.txt').read()
p2 = '''// Reconstruction (partial file p2 of the HUD manager file A, Starsiege-only; retail 1.000 0x508e54-0x509120: HudLayout::read and the end block of the file: the static initialiser
// and destructor of the registration object HudLayout::t, the type descriptors, the TaggedClass functions create/dump/initFields, the inline virtuals processEvent/processQuery).
// Names are GUESSES (see hudManager_p.h). See hudManager.cpp for the file bounds and the evidence. Data: 0x6dc5c8 (t, 0x98 B) and 0x6dc660 (instance).
#define HUDMGR_A_ONLY
#include "hudManager_p.h"

namespace Hud
{

''' + read.rstrip() + '''

// 0x6dc5c8: the registration object (static initialiser 0x508f60, destructor 0x508fa8)
Persistent::TaggedClass<HudLayout> HudLayout::t(FOURCC('E','S','h','l'));
HudLayout *HudLayout::instance = 0;

};
'''
open(D + 'code/hudManager_p2.cpp', 'w').write(p2)
hdr = '''// Reconstruction (partial file p%d of the HUD manager file B, Starsiege-only; retail 1.000 %s). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence.
%s#include "hudManager_p.h"
%s
namespace SimGui
{

'''
inc_full = '#include "grdBlock.h"\n#include "grdFile.h"\n#include "simAction.h"\n#include "simGuiCanvas.h"\n'
b3 = blk("// 0x50926c (slot 36)", "// 0x5093fc (slot 44)")
b3 = b3.replace("bool hudModeA;      // 0x6dc6f4 (GUESS 0.3: set by hudSetMode)\nbool hudModeB;      // 0x6dc6f5\n\n", "")
open(D + 'code/hudManager_p3.cpp', 'w').write(hdr % (3, "0x50926c-0x5093fc: findHitControl, hudSetMode, hudSub5093b8", inc_full, '#include "simGame.h"\n') + b3.rstrip() + "\n\n};\n")
b4 = blk("// 0x5094d4 (slot 13)", "// 0x509690 (GUESS name 0.3)")
open(D + 'code/hudManager_p4.cpp', 'w').write(hdr % (4, "0x5094d4-0x509690: onAdd, onRemove, onDeleteNotify, setPlayer; data 0x6dc6f4-0x6dc718", inc_full, '#include "simTagDictionary.h"\n') + "bool hudModeA = false;      // 0x6dc6f4 (GUESS 0.3: set by hudSetMode)\nbool hudModeB = false;      // 0x6dc6f5\n\n" + b4.rstrip() + "\n\n};\n")
b5 = blk("// 0x509b18 (GUESS name 0.3)", "// 0x509dfc (slot 30)")
open(D + 'code/hudManager_p5.cpp', 'w').write(hdr % (5, "0x509b18-0x509dfc: removeTemporary, showMeter, hideMeter, sub_509c44, sub_509ca4, onRightMouseDown, processEvent, onActionEvent, onPreRender", inc_full, '') + b5.rstrip() + "\n\n};\n")
b6 = blk("// 0x509f6c (slot 32)")
open(D + 'code/hudManager_p6.cpp', 'w').write(hdr % (6, '0x509f6c-0x50a454: resize, setStatusText, sub_50a1b8, setStatusVisible and the end block; data 0x6dc758 ("simCanvas")', '#include "simGuiCanvas.h"\n', '') + b6.rstrip() + "\n\n};\n")
