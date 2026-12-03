// Reconstruction (partial file glidetx_bp4 of glidetx.cpp, back-port of Tribes glidetx.cpp, retail 1.000 0x62a894). TextureCache ctor.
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
TextureCache::TextureCache(int tmuc, int in_tableSize)
{
   frameU = 1;
   curTMU = 0;
   curEntry = NULL;
   tmuCount = tmuc;
   if(tmuCount > MAX_TMUS)
      tmuCount = MAX_TMUS;
	tableSize = in_tableSize;
	downloadBuffer = new BYTE[174762]; // Maximum 256x256x16 image mip-mapped to 1x1
   TextureCacheEntry **p, **q;

   for(int i = 0; i < tmuCount; i++)
   {
      tmu[i].wrapCount = 0;
      q = p = new TextureCacheEntry*[tableSize];
      tmu[i].entryTable = p;
      int n = tableSize;
      while(n--)
         *q++ = NULL;

      tmu[i].minTexAddress = grTexMinAddress(i);
      tmu[i].maxTexAddress = grTexMaxAddress(i);

      tmu[i].minTexAddress = (tmu[i].minTexAddress + 7) & ~7;
      tmu[i].maxTexAddress = tmu[i].maxTexAddress & ~7;
      tmu[i].curTexAddress = tmu[i].minTexAddress;
      tmu[i].lastEntry = NULL;
   }
}

}
