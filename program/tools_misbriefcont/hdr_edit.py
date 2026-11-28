import sys
p='recon/include/guiMisBriefController_p.h'
s=open(p).read()
if 'pad210' not in s:
    s=s.replace("   bool flag214;  ","   char pad210[4];                                   // +0x210 (not seen)\n   bool flag214;  ",1)
    open(p,'w').write(s)
print('done')
