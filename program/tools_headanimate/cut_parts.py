# cut_parts.py: writes recon/program/code/simGuiHeadAnimate_pN.cpp from the draft simGuiHeadAnimate.cpp (functions delimited by their "// 0xADDR" comment lines)
import re,sys
src=open('recon/program/code/simGuiHeadAnimate.cpp').read()
head_end=src.index('namespace SimGui\n{\n')+len('namespace SimGui\n{\n')
body=src[head_end:src.rindex('};')]
funcs={}   # addr -> text
parts_=re.split(r'(?m)^(?=// 0x[0-9a-f]{6})',body)
for t in parts_:
    m=re.match(r'// 0x([0-9a-f]{6})',t)
    if m: funcs[m.group(1)]=t.rstrip('\n')+'\n'
PARTS={1:('501edc','502418',['501edc','501f78','502040','50215c','502190','5021b0','5021c8','502284','5022d0'],'6db49f',True),
       2:('502624','5029bc',['502624','50262c','5028c4','5028fc'],None,False),
       3:('502a90','502c54',['502a90','502b84'],None,False)}
for n,(a,b,fs,data,raceextern) in PARTS.items():
    h='// Reconstruction (partial file p%d of simGuiHeadAnimate.cpp, retail 1.000 0x%s-0x%s: %s). The constructor 0x501e34 (emits the vtable and thunks), onRender 0x502418 (DIFF, the inline getInt(max)) and inspectWrite 0x5029bc (its literals share a dword with p1) are not in a part.\n'%(n,a,b,', '.join('0x'+x for x in fs))
    h+='// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES 0.2-0.4): see simGuiHeadAnimate.cpp and guiHeadAnimate_p.h.\n'
    if raceextern: h+='#include "simAction.h"         // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" in front of the literal pool (C38)\n#include "grdBlock.h"\n#include "grdFile.h"\n'
    h+='#include <string.h>\n#include <stdlib.h>\n#include "guiHeadAnimate_p.h"\n#include "simGame.h"\n#include "simWorld.h"\n#include "simTagDictionary.h"\n\n'
    if raceextern: h+='extern const char *currentRaceName;      // retail 0x74c198 (SaveGame.h)\n\n'
    h+='namespace SimGui\n{\n\n'+'\n'.join(funcs[f] for f in fs)+'\n};\n'
    open('recon/program/code/simGuiHeadAnimate_p%d.cpp'%n,'w').write(h)
