// Reconstruction (partial file p2 of glidetx.cpp, retail 1.000 0x629d84-0x62a008). advanceCurrentTexturePtr, calcLodAndAspectRatio, downloadData.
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
void TextureCache::advanceCurrentTexturePtr()
{
   DWORD size = grTexCalcMemRequired(curEntry->smallLod,
                  curEntry->largeLod, curEntry->aspectRatio,
                  curEntry->textureFormat);
   // 8-byte align size...
   size = (size + 7) & ~7;
   if(size + tmu[curTMU].curTexAddress >= tmu[curTMU].maxTexAddress)
   {
      tmu[curTMU].wrapCount += 1;
      tmu[curTMU].curTexAddress = tmu[curTMU].minTexAddress;
   }

   UInt32 low  = tmu[curTMU].curTexAddress;
   UInt32 high = tmu[curTMU].curTexAddress + size;
   low  &= ~((2 << 20) - 1);
   high &= ~((2 << 20) - 1);
   if (low != high) {
      tmu[curTMU].curTexAddress = high;

      // double check.  On banshee, this isn't always obvious...
      if(size + tmu[curTMU].curTexAddress >= tmu[curTMU].maxTexAddress) {
         tmu[curTMU].wrapCount += 1;
         tmu[curTMU].curTexAddress = tmu[curTMU].minTexAddress;
      }
   }
   curEntry->wrapCount = tmu[curTMU].wrapCount;
   curEntry->texAddress = tmu[curTMU].curTexAddress;
   tmu[curTMU].curTexAddress += size;
}

void TextureCache::calcLodAndAspectRatio(int width, int height, int mipMapLevels)
{
	// figure out LOD and ASPECT ratio.
	int widthCount = CountBits(width);
	int heightCount = CountBits(height);

   int maxC = 0;
   subsamp = 0;
   startdet = 0;
   if(mipCap != 9)
   {
      maxC = max(widthCount - mipCap, heightCount - mipCap);
      if(maxC > 0)
      {
         maxC = min(maxC, min(widthCount -1, heightCount - 1));
         if(maxC > 0)
         {
            if(!allowSubSampling)
            {
               if(maxC > mipMapLevels - 1)
                  maxC = mipMapLevels - 1;
            }
            widthCount -= maxC;
            heightCount -= maxC;
            mipMapLevels -= maxC;
            startdet += maxC;
            if(mipMapLevels <= 0)
            {
               subsamp = 1 - mipMapLevels;
               startdet -= subsamp;
               mipMapLevels = 1;
            }
         }
      }
   }
	// ok, GR_LOD_256 = 0, GR_LOD_1 = 8
	// formula = 9 - # of highest bit in maxSize

	int bitCount = max(widthCount, heightCount);

   // don't download any mipmaps past a 1 wide/high (bitmaps include these for OGL)
   int detailLevels = min(widthCount, min(heightCount, mipMapLevels));

	curEntry->largeLod = 9 - bitCount;
	curEntry->smallLod = curEntry->largeLod + detailLevels - 1;

	// figure out the aspect ratio...
	curEntry->aspectRatio = GR_ASPECT_1x1;
	curEntry->aspectRatio += (heightCount - widthCount);
}

void TextureCache::downloadData(const void *srcPtr)
{
   GrTexInfo ti;
   ti.smallLod = curEntry->smallLod;
   ti.largeLod = curEntry->largeLod;
   ti.aspectRatio = curEntry->aspectRatio;
   ti.format = curEntry->textureFormat;
   ti.data = (void *) srcPtr;
   grTexDownloadMipMap(curTMU, curEntry->texAddress, GR_MIPMAPLEVELMASK_BOTH, &ti);
}


}
