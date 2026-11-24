# usage: mkpart.py N START END "range comment"   (1-based inclusive lines of glidesfc.cpp)
import sys
n,s,e,c=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4]
L=open('recon/gfx/code/glidesfc.cpp').read().split('\n')
body='\n'.join(L[s-1:e]).replace('static Point3F alphaPolyPts[4];\n','')
import re

open('recon/gfx/code/glidesfc_p%s.cpp'%n,'w').write('// Reconstruction (partial file p%s of glidesfc.cpp, Tribes back-port). Retail 1.000 %s. Data stays delinked: the extern block below is the same in every part.\n'%(n,c)+open('recon/program/tools_glidesfc/glidesfc_p_inc.txt').read()+'\nnamespace Glide {\n\n%s\n\n}\n'%body)
