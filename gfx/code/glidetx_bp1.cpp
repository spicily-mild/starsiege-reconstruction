// Reconstruction (partial file glidetx_bp1 of glidetx.cpp, back-port of Tribes glidetx.cpp, retail 1.000 0x6298ac). flushTexture.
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
void TextureCache::flushTexture(GFXBitmap *texture, GFXPalette *io_pPal, const bool in_reload)
{
   DWORD key = (DWORD) texture;
   int index = (key >> 2) % tableSize;
   TextureCacheEntry first;
   TextureCacheEntry *n, *del;
   TextureCacheEntry *prev = tmu[0].entryTable[index];
   if(!prev)
      return;
   if(prev->key == key && prev->seq == texture->getSequenceNumber())
   {
      if(!in_reload)
      {
         tmu[0].entryTable[index] = prev->next;
         prev->next = NULL;
         if(prev == tmu[0].lastEntry)
            tmu[0].lastEntry = NULL;
         if(prev == curEntry)
         {
            changed = true;
            curEntry = NULL;
         }
         delete prev;
         return;
      }
      first.next = prev;
      prev = &first;
   }
   else
   {
      while(prev->next)
      {
         n = prev->next;
         if(n->key == key && n->seq == texture->getSequenceNumber())
            break;
         prev = n;
      }
      if(!prev->next)
         return;
   }
   if(!in_reload)
   {
      if(prev->next)
      {
         del = prev->next;
         prev->next = del->next;
         prev = del;
      }
      if(prev == tmu[0].lastEntry)
         tmu[0].lastEntry = NULL;
      if(prev == curEntry)
      {
         changed = true;
         curEntry = NULL;
      }
      delete prev;
      return;
   }
   prev = prev->next;
   if(prev->wrapCount == tmu[0].wrapCount ||
      (prev->wrapCount == tmu[0].wrapCount - 1 && prev->texAddress > tmu[0].curTexAddress))
   {
      TextureCacheEntry *saved = curEntry;
      curEntry = prev;
      GFXBitmap *bmp = (GFXBitmap *) prev->key;
      int hPow = NearestPow(bmp->height);
      int wPow = NearestPow(bmp->width);
      if(bmp->width == wPow && bmp->height == hPow && (bmp->attribute & BMA_TRANSLUCENT) == 0)
      {
         downloadData(bmp->pBits);
      }
      else if((bmp->attribute & BMA_TRANSLUCENT) == 0)
      {
         for(int j = 0; j < bmp->height; j++)
         {
            BYTE *src = bmp->pBits + bmp->stride * j;
            BYTE *dst = downloadBuffer + j * wPow;
            BYTE *dstLast = dst + bmp->width;
            while(dst < dstLast)
               *dst++ = *src++;
         }
         downloadData(downloadBuffer);
      }
      else
      {
         if(transRemapIndex != bmp->paletteIndex)
         {
            DWORD idx = transRemapIndex = bmp->paletteIndex;
            GFXPalette::MultiPalette *mp = io_pPal->findMultiPalette(idx);
            for(int i = 0; i < 256; i++)
               transRemapTable[i] = (DWORD(mp->color[i].peFlags) << 8) | i;
         }
         curEntry->textureFormat = GR_TEXFMT_AP_88;
         curEntry->paletteIndex = bmp->paletteIndex;
         DWORD *destPtr = (DWORD *) downloadBuffer;
         BYTE *srcPtr = bmp->pBits;
         for(int k = 0; k < bmp->detailLevels; k++)
         {
            int stride = bmp->stride >> (k + 1);
            int height = bmp->height >> k;
            for(int j = 0; j < height; j++)
               for(int i = 0; i < stride; i++)
               {
                  *destPtr++ = transRemapTable[*srcPtr] |
                              (transRemapTable[*(srcPtr+1)] << 16);
                  srcPtr += 2;
               }
         }
         downloadData(downloadBuffer);
      }
      curEntry = saved;
   }
}
}
