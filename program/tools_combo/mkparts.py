"""mkparts.py: cut recon/program/code/simGuiCombo_pN.cpp parts out of simGuiCombo.cpp by retail address of the function comments.
usage: python3 -I mkparts.py  (parts table below). A function block starts at its '// 0x4dXXXX' comment line."""
import re
ROOT='/home/olli/claude/transfer/linux_kit/starsiege/'
src=open(ROOT+'recon/program/code/simGuiCombo.cpp').read()
head_end=src.index('namespace SimGui')
body=src[src.index('{',head_end)+1:src.rindex('};')]
blocks=re.split(r'\n(?=// 0x4d[0-9a-f]{4}[ :(\n])',body)
byaddr={}
for b in blocks:
    m=re.match(r'\s*// 0x(4d[0-9a-f]{4})',b)
    if m: byaddr[m.group(1)]=b.strip('\n')
PARTS={
 'p1':(['4dc020','4dc040','4dc048','4dc074'],'retail 0x4dc020-0x4dc08f (GuiComboTextList::onAdd, vfunc_68, setLastEntryData, getSelectedData)'),
 'p2':(['4dc2a0','4dc3dc','4dc3f0','4dc410'],'retail 0x4dc2a0-0x4dc487 (GuiComboPopUp::setDim, getDim, setPos, onPreRender)'),
 'p3':(['4dc884','4dc898','4dc8b0','4dc8c0'],'retail 0x4dc884-0x4dc8fb (GuiComboPopUp Responder onMouseDown, onMessage, onRemove, onDeleteNotify; the twin ComboPopUp_4dc8c0.cpp holds onDeleteNotify)'),
 'p4':(['4dcae4'],'retail 0x4dcae4-0x4dcb1b (GuiComboBox::onMouseEnter)'),
 'p5':(['4dd05c','4dd180','4dd1ac','4dd1d8','4dd34c','4dd3a8'],'retail 0x4dd05c-0x4dd3b7 (GuiComboBox::onAdd, setFont, setFontHL, openPopUpCtrl, closePopUpCtrl, getArrayCtrl)'),
 'p7':(['4dc22c'],'retail 0x4dc22c-0x4dc29f (GuiComboPopUp constructor)'),
 'p8':(['4dca3c'],'retail 0x4dca3c-0x4dcae3 (GuiComboBox constructor)'),
 'p6':(['4dd4ec','4dd4f4','4dd540'],'retail 0x4dd4ec-0x4dd567 (GuiComboBox::onAction, GuiComboPopUp::onKeyDown, GuiComboBox::createPopUp)'),
}
import sys
for n,(addrs,desc) in PARTS.items():
    t='// Reconstruction (retail 1.000), Starsiege-only: part %s of simGuiCombo.cpp, %s.\n// Bounds of the whole 1999 file and the layout evidence: see simGuiCombo.cpp and guiCombo_p.h. Names are GUESSES (0.4).\n'%(n,desc)
    t+='#include <string.h>\n#include "simAction.h"\n#include "grdBlock.h"\n#include "grdFile.h"\n#include "guiCombo_p.h"\n\nnamespace SimGui\n{\n\n'
    t+='\n\n'.join(byaddr[a] for a in addrs)+'\n\n};\n'
    open(ROOT+'recon/program/code/simGuiCombo_%s.cpp'%n,'w').write(t)
print(sorted(byaddr))
