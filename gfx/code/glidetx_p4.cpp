// Reconstruction (partial file p4 of glidetx.cpp, retail 1.000 0x62a948-0x62ad08). TextureCache::flush, ~TextureCache, HandleCache.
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
void TextureCache::flush()
{
   curEntry = NULL;
   for(int i = 0; i < tmuCount; i++)
   {
      tmu[i].lastEntry = NULL;
      for(int j = 0; j < tableSize; j++)
      {
         TextureCacheEntry *e = tmu[i].entryTable[j];
         while(e)
         {
            TextureCacheEntry *n = e->next;
            delete e;
            e = n;
         }
         tmu[i].entryTable[j] = NULL;
      }
   }
}

TextureCache::~TextureCache()
{
   flush();
   for(int i = 0; i < tmuCount; i++)
      delete [] tmu[i].entryTable;
   delete [] downloadBuffer;
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

inline int HandleCache::HashHandle(GFXTextureHandle tex)
{
	int k = tex.key[0] ^ tex.key[1];
	return (k >> 16) ^ (k & 0xFFFF);
}

inline Bool HandleCache::HandleEqual(GFXTextureHandle t1, GFXTextureHandle t2)
{
	return (t1.key[0] == t2.key[0]) && (t1.key[1] == t2.key[1]);
}


void HandleCache::touch(HandleCacheEntry *entry)
{
	entry->next->prev = entry->prev;
	entry->prev->next = entry->next;

	entry->next = freeListTail;
	entry->prev = freeListTail->prev;

	freeListTail->prev = entry;
	entry->prev->next = entry;
}

HandleCacheEntry* HandleCache::getFreeEntry()
{
	HandleCacheEntry *ret = freeListHead->next;
	if(ret->lMap)
	{
		gfxLightMapCache.release(ret->lMap);
		ret->lMap = 0;
	}

	int index = HashHandle(ret->handle) & (entryTableSize - 1);
	HandleCacheEntry **walk = &entryTable[index];
	while(*walk)
	{
		if(*walk == ret)
		{
			*walk = ret->hashLink;
			break;
		}
		walk = &((*walk)->hashLink);
	}
	touch(ret);
	currentEntry = ret;

   ret->flags = 0;
   ret->bmp   = NULL;

	return ret;
}

void HandleCache::HashInsert(HandleCacheEntry *tce)
{
	int index = HashHandle(tce->handle) & (entryTableSize - 1);
	tce->hashLink = entryTable[index];
	entryTable[index] = tce;
}

Bool HandleCache::setTextureHandle(GFXTextureHandle handle)
{
	int index = HashHandle(handle) & (entryTableSize - 1);
	currentEntry = entryTable[index];
	while(currentEntry)
	{
		if(HandleEqual(currentEntry->handle, handle))
			break;
		currentEntry = currentEntry->hashLink;
	}
	if(currentEntry != NULL)
	{
		touch(currentEntry);
		return TRUE;
	}
	return FALSE;
}

HandleCache::HandleCache(int numHandles, int handleHashTableSize)
  : m_numHandles(numHandles)
{
	curCbKey = 1;

	array = new HandleCacheEntry[numHandles];
   int i;
	for(i = 0; i < numHandles;i++)
	{
		array[i].next = array + i + 1;
		array[i].prev = array + i - 1;
		array[i].lMap = NULL;
	}
	array[0].prev = NULL;
	array[numHandles-1].next = NULL;
		
	entryTableSize = handleHashTableSize;
	entryTable = new HandleCacheEntry*[entryTableSize];
	for(i = 0; i < entryTableSize; i++)
		entryTable[i] = NULL;
	freeListHead = array;
	freeListTail = array + numHandles - 1;
	currentEntry = NULL;
}

HandleCache::~HandleCache()
{
	delete[] array;
	delete[] entryTable;
}

void HandleCache::flush()
{
   currentEntry = NULL;
   int i;
   for(i = 0; i < entryTableSize;i++)
      entryTable[i] = NULL;
   
   // Whip through and release all the lightmaps...
   //
   for (i = 0; i < m_numHandles; i++) {
      if (array[i].lMap != NULL) {
		   gfxLightMapCache.release(array[i].lMap);
         array[i].lMap  = NULL;
         array[i].flags = 0;
      }
   }

#ifdef DEBUG
   GFXMetrics.numTMU0Wraps = 0;
   GFXMetrics.numTMU1Wraps = 0;
#endif
}


}
