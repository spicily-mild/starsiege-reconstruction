import re,sys
src=open('recon/program/code/simGuiHud2.cpp').read()
head_end=src.index('namespace SimGui')
head=src[:head_end]; body=src[head_end:]
blocks={}
for m in re.finditer(r'(// 0x([0-9a-f]+)[^\n]*\n(?:(?!// 0x)(?!// ----).)*?\n\}\n)',body,re.S):
    blocks[m.group(2)]=m.group(1)
parts=eval(open('/tmp/parts2.txt').read())
for name,addr,fs,desc in parts:
    out='// Reconstruction (partial file %s of the second half of the HUD meter file). Retail 1.000 %s. Contiguous exact functions cut from\n// recon/program/code/simGuiHud2.cpp (work draft with evidence and the not-yet-exact functions). Names are GUESSES, see simGuiHud.h.\n'%(name,desc)
    out+=head[head.index('#include'):]+'namespace SimGui\n{\n\n'
    for f in fs: out+=blocks[f]+'\n'
    out+='};\n'
    open('recon/program/code/simGuiHud2_%s.cpp'%name,'w').write(out)
