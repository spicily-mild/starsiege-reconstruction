# Generates recon/gfx/code/glidetx_pN.cpp (exact runs of glidetx.cpp) from the whole file; run: python3 -I recon/program/tools_glidetx/mkparts.py
import re
S=open('recon/gfx/code/glidetx.cpp').read()
def fn(start_pat, end_pat=None):
    a=S.index(start_pat)
    # back to line start
    a=S.rfind('\n',0,a)+1
    b=S.index(end_pat) if end_pat else len(S)
    b=S.rfind('\n',0,b)+1 if end_pat else b
    return S[a:b]
PRE='''// Reconstruction (partial file %s of glidetx.cpp, retail 1.000 %s). %s
// Data (mipCap, allowSubSampling, subsamp, startdet) stays delinked: extern block.
#include <stdlib.h>
#include "fn_all.h"
#include "g_pal.h"
#include "g_bitmap.h"
#include "p_txcach.h"

#define __MSC__
#define DYNAHEADER
#include "glide.h"
#include "glidetx.h"
#include "gfxmetrics.h"
#include "g_surfac.h"

int NearestPow(int);
namespace Glide
{
extern TextureCache *tCache;
extern int mipCap;
extern bool allowSubSampling;
extern int subsamp;
extern int startdet;
int CountBits(int in_val);
'''
def part(n, rng, what, body, pre_global=''):
    open('recon/gfx/code/glidetx_p%d.cpp'%n,'w').write(PRE%('p%d'%n,rng,what)+pre_global+body+'\n}\n')
cb=fn('int CountBits','void TextureCache::setCurrentTexture') if False else None
cb=fn('int CountBits','Bool TextureCache::setCurrentTexture')
# CountBits is followed by the comment block; cut at the section comment
cb=cb[:cb.index('//-----')] if '//-----' in cb else cb
part(1,'0x62976c-0x62977c','CountBits.',cb)
adv=fn('void TextureCache::advanceCurrentTexturePtr','int subsamp;')
calc=fn('void TextureCache::calcLodAndAspectRatio','void TextureCache::downloadTranslucentBitmap')
part(2,'0x629d84-0x62a008','advanceCurrentTexturePtr, calcLodAndAspectRatio, downloadData.',adv+calc)
dl=fn('void TextureCache::downloadBitmap','void TextureCache::activate')
part(3,'0x62a404-0x62a5c0','downloadBitmap, downloadLightMap.',dl)
rest=fn('void TextureCache::flush()')
rest=rest.rstrip(); assert rest.endswith('};'); rest=rest[:-2]
part(4,'0x62a948-0x62ad08','TextureCache::flush, ~TextureCache, HandleCache.',rest)
