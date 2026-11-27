# splits recon/program/code/simGuiButton.cpp into the swap parts (line ranges of the 1-based // 0x.. comment starts)
R='/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/'
L=open(R+'simGuiButton.cpp').read().split('\n')
def idx(addr):
    for i,l in enumerate(L):
        if l.startswith('// '+addr) : return i
    raise Exception(addr)
inc='#include <string.h>\n#include "guiButton_p.h"\n#include "redbook.h"\n#include "simCanvas.h"\n#include "netStats_p.h"\n#include "simGuiTextWrap.h"\n\nnamespace SimGui\n{\n\n'
parts=[
 ('p1','0x4d7154','0x4d7270','retail 0x4d7154-0x4d7270 (onAction, onMessage, setBitmap; no data)'),
 ('p2','0x4d72d0','0x4d7458','retail 0x4d72d0-0x4d7458 (setBitmapTag, getBitmapName, the three label font setters, setLabelTextTag; no data)'),
 ('p3','0x4d74c8','0x4d7540','retail 0x4d74c8-0x4d7540 (setKeyFont, setKeyFontDis, setKeyTextTag; no data. setLabelText 0x4d7458 and setKeyText 0x4d7540 are left to the delinked code: their "bad tag" literals 0x6d5f7f-0x6d5f8e end mid-dword in front of the "mount_size.pba" literal of the DIFF function renderDefault)'),
 ('p4','0x4d75b0','0x4d78d0','retail 0x4d75b0-0x4d78d0 (onMouseEnter .. renderStyle6, 7 functions; no data)'),
 ('p5','0x4d87d0','0x4d8878','retail 0x4d87d0-0x4d8878 (getTextWidth; no data)'),
 ('p6','0x4d8db0','END','retail 0x4d8db0-0x4d9ad8 (renderStyle5 .. Gui2ndCDButton::onAction, 12 functions; data: "$consoleWorld::appendedSearchPath" 0x6d5f9e-0x6d5fbf)'),
]
for name,a,b,desc in parts:
    i=idx(a)
    j=len(L) if b=='END' else idx(b)
    body=L[i:j]
    while body and body[-1].strip()=='' : body.pop()
    if b=='END':
        while body and body[-1].strip() in ('','};'): body.pop()
    txt='// Reconstruction (retail 1.000), Starsiege-only: part %s of simGuiButton.cpp, %s.\n// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiButton.cpp and guiButton_p.h.\n'%(name,desc)
    txt+=inc+'\n'.join(body)+'\n\n};\n'
    open(R+'simGuiButton_%s.cpp'%name,'w').write(txt)
    print(name,len(body))
