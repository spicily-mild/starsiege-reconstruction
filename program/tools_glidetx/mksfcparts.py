# Generates recon/gfx/code/glidesfc_pNN.cpp (new exact runs of glidesfc.cpp, glidetx job 2026-11-24) from glidesfc.cpp.
# usage: python3 -I recon/program/tools_glidetx/mksfcparts.py     (run from the repo root)
import re
S=open('recon/gfx/code/glidesfc.cpp').read()
P10=open('recon/gfx/code/glidesfc_p10.cpp').read().split('\n')
PRE='\n'.join(P10[1:110])+'\n'   # everything after the first (comment) line up to the extern block's end
def func(name):
    m=re.search(r'\n(?:[A-Za-z_][\w:\*& <>]*\n)?(?:[A-Za-z_][\w:\*& <>]*[ \*&])?'+re.escape(name)+r'\(',S)
    assert m,name
    a=m.start()+1
    # include a preceding comment-free type line already matched; find body
    i=S.index('{',m.end())
    d=0; j=i
    while True:
        c=S[j]
        if c=='{': d+=1
        elif c=='}':
            d-=1
            if d==0: break
        j+=1
    return S[a:j+1]+'\n'
PARTS=[
 (12,'0x6266a0-0x626734','Surface::_setPalette.',['Surface::_setPalette']),
 (13,'0x626b80-0x626e3c','Surface::create.',['Surface::create']),
 (14,'0x627a3c-0x627ae4','EmitPoly.',['EmitPoly']),
 (15,'0x6285bc-0x628920','RegisterTexture, RegisterTextureCB.',['RegisterTexture','RegisterTextureCB']),
 (16,'0x62895c-0x62899c','HandleSetTextureMap, HandleSetMipLevel, HandleSetTextureSize.',['HandleSetTextureMap','HandleSetMipLevel','HandleSetTextureSize']),
 (17,'0x628a54-0x628b50','DrawLine2d.',['DrawLine2d']),
 (18,'0x628d08-0x629120','bitmapDraw.',['bitmapDraw']),
 (19,'0x6293fc-0x629698','DrawBitmap2d_f, DrawBitmap2d_rf, DrawBitmap2d_sf, FlushTexture.',['DrawBitmap2d_f','DrawBitmap2d_rf','DrawBitmap2d_sf','FlushTexture']),
]
import sys
for n,rng,what,names in PARTS:
    body=''.join('\n'+func(x) for x in names)
    open('recon/gfx/code/glidesfc_p%d.cpp'%n,'w').write('// Reconstruction (partial file p%d of glidesfc.cpp, retail 1.000 %s: %s) glidetx job 2026-11-24 (retail texture cache API). Data stays delinked: the extern block below is the same in every part.\n'%(n,rng,what)+PRE+'int NearestPow(int);\nnamespace Glide {\nvoid validateLightMapSize(Point2I *size);\nvoid AddVertexVTC_Textured(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD);\nbool setupBitmapPoints(GFXSurface *sfc, int x0, int y0, int x1, int y1);\nvoid setupBitmapTexCoords(float x0, float y0, float x1, float y1);\nvoid bitmapDraw(GFXSurface *io_pSfc, const GFXBitmap *in_pBM);\n'+body+'\n}\n')
