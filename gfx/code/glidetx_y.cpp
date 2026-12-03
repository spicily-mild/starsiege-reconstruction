// Reconstruction (partial file y of glidetx.cpp, retail 1.000 0x62977c-0x6298ac). setCurrentTexture (variant: curTMU set first, curEntry used as the null test).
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
Bool TextureCache::setCurrentTexture(int tmuId, DWORD key, DWORD seq)
{
   curTMU = tmuId;
   curEntry = tmu[curTMU].lastEntry;
   if(curEntry) if(curEntry->key == key && curEntry->seq == seq)
   {
      changed = false;
      return true;
   }
   changed = true;
   int index = (key >> 2) % tableSize;
   curEntry = tmu[curTMU].entryTable[index];
   while(curEntry)
   {
      if(curEntry->key == key && curEntry->seq == seq)
         break;
      curEntry = curEntry->next;
   }
   if(!curEntry)
   {
      curEntry = new TextureCacheEntry;
      curEntry->key = key;
      curEntry->seq = seq;
      curEntry->next = tmu[curTMU].entryTable[index];
      tmu[curTMU].entryTable[index] = curEntry;
      tmu[curTMU].lastEntry = curEntry;
      return false;
   }
   tmu[curTMU].lastEntry = curEntry;
   return curEntry->wrapCount == tmu[curTMU].wrapCount ||
      (curEntry->wrapCount == tmu[curTMU].wrapCount - 1 &&
       curEntry->texAddress > tmu[curTMU].curTexAddress);
}

}
