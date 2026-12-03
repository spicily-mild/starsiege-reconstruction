// Reconstruction (partial file glidetx_bp2 of glidetx.cpp, back-port of Tribes glidetx.cpp, retail 1.000 0x62a008). downloadTranslucentBitmap.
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
void TextureCache::downloadTranslucentBitmap(GFXBitmap *bmp, GFXPalette *pal)
{
   if(transRemapIndex != bmp->paletteIndex)
   {
      transRemapIndex = bmp->paletteIndex;
      GFXPalette::MultiPalette *mp = pal->findMultiPalette(transRemapIndex);
      DWORD *dst = transRemapTable;
      PALETTEENTRY *src = mp->color;
      for(int i = 0; i < 256;)
         *dst++ = (DWORD((src++)->peFlags) << 8) | i++;
   }

   calcLodAndAspectRatio(bmp->width, bmp->height, bmp->detailLevels);
   curEntry->textureFormat = GR_TEXFMT_AP_88;
   curEntry->paletteIndex = bmp->paletteIndex;
   advanceCurrentTexturePtr(); // allocate memory on the card...

   int i, j, k;
   DWORD *destPtr = (DWORD *) downloadBuffer;
   if(subsamp)
   {
      const BYTE *srcPtr = bmp->pMipBits[bmp->detailLevels - 1];
      int step = 1 << subsamp;
      int shift = bmp->detailLevels - 1 + subsamp;
      int height = bmp->height >> shift;
      int stride = bmp->stride >> (shift + 1);
      int ystep = ((step << 1) * stride) * (step -1);
      for(j = 0; j < height; j++)
      {
         for(i = 0; i < stride;i++)
         {
            *destPtr++ = transRemapTable[*srcPtr] |
                         (transRemapTable[*(srcPtr + step)] << 16);
            srcPtr += step << 1;
         }
         srcPtr += ystep;
      }
   }
   else
   {
      const BYTE *srcPtr = bmp->pMipBits[startdet];
      for(k = 0; k < bmp->detailLevels; k++)
      {
         int stride = bmp->stride >> (k + 1);
         int height = bmp->height >> k;
         for(j = 0; j < height; j++)
            for(i = 0; i < stride; i++)
            {
               *destPtr++ = transRemapTable[*srcPtr] |
                           (transRemapTable[*(srcPtr+1)] << 16);
               srcPtr += 2;
            }
      }
   }
   downloadData(downloadBuffer);
}

}
