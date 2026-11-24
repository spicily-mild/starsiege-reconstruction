// Reconstruction (partial file p3 of glidetx.cpp, retail 1.000 0x62a404-0x62a5c0). downloadBitmap, downloadLightMap.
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
void TextureCache::downloadBitmap(GFXBitmap *bmp)
{
   calcLodAndAspectRatio(bmp->width, bmp->height, bmp->detailLevels);
   curEntry->textureFormat = GR_TEXFMT_P_8;
   curEntry->paletteIndex = bmp->paletteIndex;
   advanceCurrentTexturePtr(); // allocate memory on the card...
   if(!subsamp)
      downloadData(bmp->pMipBits[startdet]);
   else
   {
      const BYTE *srcPtr = bmp->pMipBits[startdet];
      BYTE *destPtr = downloadBuffer + 65536;

      int shift = bmp->detailLevels - 1 + subsamp;
      int height = bmp->height >> shift;
      int stride = bmp->stride >> shift;
      int xstep = 1 << subsamp;
      int ystep = (xstep * stride) * (xstep - 1);
      for(int i = 0; i < height; i++)
      {
         for(int j = 0; j < stride; j++)
         {
            *destPtr++ = *srcPtr;
            srcPtr += xstep;
         }
         srcPtr += ystep;
      }
      downloadData(downloadBuffer + 65536);
   }
}

void TextureCache::downloadLightMap(GFXLightMap *map, int lmapWidth, int lmapHeight)
{
   allowSubSampling = false;
   calcLodAndAspectRatio(lmapWidth, lmapHeight, 1);
   allowSubSampling = true;
   curEntry->textureFormat = GR_TEXFMT_ARGB_4444;
   curEntry->paletteIndex = 0xFFFFFFFF;
   advanceCurrentTexturePtr();

	int i, j;
	UInt16 *srcPtr = &(map->data);
   UInt16 *dbuff = (UInt16 *) gfxTextureCache.allocateChunk(lmapWidth * lmapHeight * 2);

	UInt16 *dstPtr = dbuff;
	for(j = 0; j < map->size.y; j++)
	{
		for(i = 0; i < map->size.x; i++)
			*dstPtr++ = *srcPtr++;
		dstPtr += lmapWidth - map->size.x;
	}
   downloadData(dbuff);
}


}
