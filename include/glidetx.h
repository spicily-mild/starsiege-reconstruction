// glidetx.h, retail 1.000 shape.  RECONSTRUCTION (step 1 of the glidetx job, 2026-11-24).
// Replaces tribes/darkstar/Dgfx/inc/glidetx.h.  Everything below is decided from retail 1.000
// (Ghidra export, retdis); names that are not in the Tribes header or the June 1999 PDB are GUESSES (marked "guess").
//
// retail 1.000 has an OLDER texture cache than Tribes and than the June 1999 MSVC build:
//  * there is no Glide::TMU class with methods and no per-TMU palette/remap tables: every method
//    below is a TextureCache member (retail calls them with eax = tCache; the TMU index is an
//    ordinary argument, e.g. `mov edx,0; call 0x62977c`).  tmuId == curTMU (this+8).
//  * the texture cache state is NOT kept in GFXBitmap::GlideCacheInfo / HandleCacheEntry any more: each TMU has a
//    hash table (tableSize buckets) of 0x24-byte TextureCacheEntry nodes keyed by (key, seq) where
//    key = bitmap pointer (or the light map pointer / handle key) and seq = the bitmap's first dword
//    (GFXBitmap::getSequenceNumber()) or 0 for light maps.
//  * the translucent remap index/table exist once (this+0x5c / this+0x60), not per TMU.
//  * curPaletteIndex is a global, 0x701910 (init 0xffffffff), set by Surface::_setPalette and activate().
//  * HandleCacheEntry is 0x58 bytes (HandleCache ctor: `push 0x58`-stride, create: TextureCache `new` is 0x468).
// GFXBitmap::GlideCacheInfo (g_bitmap.h) is no longer used by this file; leave g_bitmap.h as it is (GFXBitmap size is right).

#ifndef _H_GLIDETX
#define _H_GLIDETX

#include "g_types.h"
#include "g_bitmap.h"

class GFXPalette;
class GFXSurface;

namespace Glide {

// guess: hash node of one TMU's table, 0x24 bytes (HandleCache-like chain through +0x10).
// retail evidence: setCurrentTexture 0x62977c (`push 0x24; call operator new`), advanceCurrentTexturePtr 0x629d84
// (+8 texAddress, +0xc wrapCount), calcLodAndAspectRatio 0x629e4c (+0x14/+0x16 words, +0x18), downloadData 0x629fc8
// (reads +0x14,+0x16,+0x18,+0x1c as a GrTexInfo, +8 as the address), activate 0x62a5c0 (+0x20 vs curPaletteIndex).
struct TextureCacheEntry
{
   DWORD key;                  // +0x00 bitmap / light map pointer, or handle key
   DWORD seq;                  // +0x04 bitmap sequence number (first dword of GFXBitmap), 0 for light maps
   DWORD texAddress;           // +0x08 address in TMU memory
   Int32 wrapCount;            // +0x0c TMU wrap count when it was downloaded
   TextureCacheEntry *next;    // +0x10 hash chain
   UInt16 smallLod;            // +0x14 (GrTexInfo.smallLod, widened with movzx)
   UInt16 largeLod;            // +0x16
   Int32 aspectRatio;          // +0x18
   Int32 textureFormat;        // +0x1c
   DWORD paletteIndex;         // +0x20 palette index the texture was downloaded for (-1: none)
};

// guess: per-TMU state, 24 bytes, TextureCache::tmu[] at +0x14 (stride 0x18: `lea e,[e+e*2]; [ebx+e*8+0x24]`).
// retail evidence: constructor 0x62a894 (min/max from grTexMin/MaxAddress, rounded as in Tribes), flush 0x62a948,
// advanceCurrentTexturePtr 0x629d84, setCurrentTexture 0x62977c.
struct TMU
{
   Int32 wrapCount;            // +0x00 (tCache +0x14)
   DWORD curTexAddress;        // +0x04 (+0x18)
   DWORD minTexAddress;        // +0x08 (+0x1c)
   DWORD maxTexAddress;        // +0x0c (+0x20)
   TextureCacheEntry *lastEntry;     // +0x10 (+0x24) entry of the texture last made current on this TMU; guess name
   TextureCacheEntry **entryTable;   // +0x14 (+0x28) tableSize buckets; guess name
};

// Retail layout (size 0x468):
//   +0x000 bool  changed            guess: 1 = activate() must grTexSource, 0 = same texture still current
//   +0x004 TextureCacheEntry *curEntry   entry being looked up / downloaded
//   +0x008 int   curTMU             (grTexDownloadMipMap / grTexSource tmu argument)
//   +0x00c int   tableSize          (ctor second argument, 900 from Surface::create)
//   +0x010 int   tmuCount           (ctor first argument, capped at MAX_TMUS)
//   +0x014 TMU   tmu[3]             3 * 0x18
//   +0x05c DWORD transRemapIndex    (downloadTranslucentBitmap 0x62a008: compared with bmp->paletteIndex)
//   +0x060 DWORD transRemapTable[256]
//   +0x460 int   frameU             (ctor: = 1; Surface::draw3DBegin does frameU++)
//   +0x464 BYTE *downloadBuffer
class TextureCache
{
private:
   enum { MAX_TMUS = 3 };

   bool changed;
   TextureCacheEntry *curEntry;
   int curTMU;
   int tableSize;
   int tmuCount;
   TMU tmu[MAX_TMUS];
   DWORD transRemapIndex;
   DWORD transRemapTable[256];
public:
   int frameU;
   BYTE *downloadBuffer; // in case we have to convert to 16-bit before DL.

   TextureCache(int tmuCount, int tableSize);     // 0x62a894
   ~TextureCache();                               // 0x62a9b8
   void flush();                                  // 0x62a948 (empties every TMU's table)

   // retail argument forms (eax = this, edx/ecx/stack = the rest); guess names/types:
   Bool setCurrentTexture(int tmuId, DWORD key, DWORD seq);                    // 0x62977c (was TMU::setCurrentTexture(ci, paletteIndex, pal))
   void flushTexture(GFXBitmap *texture, GFXPalette *io_pPal, const bool in_reload); // 0x6298ac, works on tmu[0]
   void advanceCurrentTexturePtr();                                            // 0x629d84
   void calcLodAndAspectRatio(int width, int height, int mipMapLevels);        // 0x629e4c
   void downloadData(const void *srcPtr);                                      // 0x629fc8
   void downloadTranslucentBitmap(GFXBitmap *bmp, GFXPalette *pal);            // 0x62a008
   void downloadBitmap(GFXBitmap *bmp);                                        // 0x62a404
   void downloadLightMap(GFXLightMap *map, int lmapWidth, int lmapHeight);     // 0x62a508
   void activate(GFXSurface *sfc, bool skipPalette);                           // 0x62a5c0 (uses sfc->pPalette = [sfc+0x30])
};

extern DWORD curPaletteIndex;   // 0x701910, defined in glidesfc.cpp (before tCache); initial 0xffffffff

enum HandleFlags { LightMapValid = 1 };

// retail 1.000: 0x58 bytes = the Tribes struct without lMapInfo, tMapInfo, tMapPaletteIndex (-0x24).
// Offsets checked in HandleCache ctor 0x62aba4 (next +0x14, prev +0x18, lMap +0x48), getFreeEntry 0x62aa38 (flags +8, bmp +0x44),
// Surface::RegisterTexture (size +0x4c, key +0x50, cb +0x54).
struct HandleCacheEntry
{
	GFXTextureHandle handle;
	DWORD flags;
   bool clamp;
	HandleCacheEntry *hashLink, *next, *prev;
	Point2F coordScale, coordTrans;
   Point2F lmapScale, lmapTrans;
   Point2I lmapSize;
	GFXBitmap *bmp;
	GFXLightMap *lMap;
	int size;
	DWORD key;
	GFXCacheCallback cb; // if it has one of these, we have to regen
										// the bitmap when it's recached.
};

class HandleCache
{
private:
	int                  entryTableSize;
   int                  m_numHandles;
	DWORD                curCbKey;
	HandleCacheEntry*    currentEntry;
	HandleCacheEntry**   entryTable;
	HandleCacheEntry*    freeListTail;
   HandleCacheEntry*    freeListHead;
	HandleCacheEntry*    array;

	void touch(HandleCacheEntry *entry);
	int  HashHandle(GFXTextureHandle);
	Bool HandleEqual(GFXTextureHandle, GFXTextureHandle);
public:
	HandleCache(int numHandles, int handleTableSize);
   ~HandleCache();
	void  HashInsert(HandleCacheEntry *);
	DWORD GetNextCbKey() { int temp = curCbKey; curCbKey += 4; return temp; }
	HandleCacheEntry* getFreeEntry();
	HandleCacheEntry* getCurrentEntry() { return currentEntry; }
	GFXLightMap* getLightMap();
	void setLightMap(int lightScale, GFXLightMap *map);
	void setTextureMap(const GFXBitmap *bmp);
	void setMipLevel(int mipLevel);
	Bool setTextureHandle(GFXTextureHandle tex);
   void flush();
};


}

#endif
