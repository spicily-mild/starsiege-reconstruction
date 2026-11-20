import re,sys
src=open('recon/program/code/simGuiHud.cpp').read()
# split master into header (before namespace) and function blocks keyed by "// 0xADDR" comment
head_end=src.index('namespace SimGui')
head=src[:head_end]
body=src[head_end:]
blocks={}
for m in re.finditer(r'(// 0x([0-9a-f]+)[^\n]*\n(?:(?!// 0x)(?!// ----).)*?\n\}\n)',body,re.S):
    blocks[m.group(2)]=m.group(1)
parts=[
 ('p2','51fd50',['51fd50','51fd78'],'0x51fd50-0x51fd94 (WeapDisplay slots 71 and 73)'),
 ('p3','522b1c',['522b1c','522b24','522b48'],'0x522b1c-0x522b68 (HudMtrDamage slots 76, 43, 82)'),
 ('p4','522eac',['522eac','523010','523178','5231c4','523214','523278','5232cc','5232d4'],'0x522eac-0x5232dc (HudMtrDamage flash drawing, slots 69-73, inspectRead/Write)'),
 ('p6','523520',['523520','523528','523558','5235c8','523624','523684','5236dc'],'0x523520-0x523758 (HudMtrTarget slots 76, 43, 82, 69-73)'),
 ('p8','523cec',['523cec','523cf4','523cfc','523d04','523df0','523f54','523f8c','523fa0'],'0x523cec-0x524008 (HudMtrIntDamage)'),
 ('p9','5241a8',['5241a8','52427c'],'0x5241a8-0x524284 (HudMtrIntDamage nextLine, slot 76)'),
]
only=sys.argv[1:] 
for name,addr,fs,desc in parts:
    if only and name not in only: continue
    out='// Reconstruction (partial file %s of the HUD meter file, WORK_PACKAGES F1/S1). Retail 1.000 %s. Contiguous exact functions cut from\n// recon/program/code/simGuiHud.cpp (the whole-file work draft, which holds the evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.\n'%(name,desc)
    out+=head[head.index('#include'):]
    out+='namespace SimGui\n{\n\n'
    for f in fs: out+=blocks[f]+'\n'
    out+='};\n'
    open('recon/program/code/simGuiHud_%s.cpp'%name,'w').write(out)
    print(name,addr,len(fs))
