import re,sys
L=open('recon/gfx/code/glidesfc.cpp').read().split('\n')
head='\n'.join(L[0:17])  # includes
# body lines 420..838 (1-based)
body=L[419:838]
t='\n'.join(body)
# drop non-defs
def rm(pat,rep=''):
    global t
    n=len(re.findall(pat,t,flags=re.M))
    assert n>=1,pat
    t=re.sub(pat,rep,t,flags=re.M)
rm(r'^void fxSetAlphaVertHaze\(const GFXColorInfoF \*ci\)\n\{\n   cur->a = ci->haze \* 255.0f;\n\}\n\n')
rm(r'^static GFXShadeSource curShadeSource;\nstatic GFXHazeSource curHazeSource;\nstatic GFXAlphaSource curAlphaSource;\nstatic int curFillMode;\nstatic Bool stateChanged = FALSE;\n','')
rm(r'^GrVertex vertBase\[8192\];\nPoint3F texBase\[8192\];\nGrVertex \*verts = NULL;\nPoint3F \*texCoords = NULL;\nPoint3F \*curTex = NULL;\nPoint2F textureOffset, textureScale;\n\n\nGrVertex \*cur;\n')
rm(r'^static float vertex_snapper.*\nstatic float  constantHaze;\nstatic float  constantAlpha;\nstatic ColorF constantShade;\nstatic ColorF constantFill;\n')
rm(r'^fnVertexSetShade curVertexShader = NULL;\n')
rm(r'^fnVertexSetHaze curVertexHazer = fxSetHazeNone;\n')
rm(r'^fnVertexSetAlpha curVertexAlpher = fxSetAlphaNone;\n')
rm(r'^static int testcolor = 0;\n#define MAX_POLYS          3000\n\nPolyStore fxSurfs\[MAX_POLYS\];\nstatic PolyStore \*curSurf;\n')
pre=open('recon/program/tools_glidesfc/p1_pre.txt').read()
open('recon/gfx/code/glidesfc_p1.cpp','w').write(pre+t+'\n\n}\n')
