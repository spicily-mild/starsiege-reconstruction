//------------------------------------------------------------------------------
// Description 
//    
// $Workfile$
// $Revision$
// $Author  $
// $Modtime $
//
//------------------------------------------------------------------------------

#ifndef _GOGLTX_H_
#define _GOGLTX_H_

//Includes
#include <windows.h>
#include <gl/gl.h>
#include <base.h>
#include "g_types.h"
#include "gOGLSfc.h"

#ifdef __BORLANDC__
#pragma option -a4
#endif
#ifdef _MSC_VER
#pragma pack(push,4)
#endif

class  GFXBitmap;
struct GFXBitmap::CacheInfo;
struct GFXLightMap;
class  GFXPalette;

namespace OpenGL {

//------------------------------------------------------------------------------
//-------------------------------------- TextureCache
//
class Surface::TextureCache
{
   static char const* const sm_pMultiTextureExtStringARB;
   static char const* const sm_pMultiTextureExtStringSGI;
   // retail 1.000 (0x7024dc-0x7024f4): ARB, SGI, paletted, shared palette, packed; no edge clamp string
   //  (the two paletted names are guesses, confidence 40)
   static char const* const sm_pPalettedTextureExtString;
   static char const* const sm_pSharedPaletteExtString;
   static char const* const sm_pPackedPixelsExtString;

   static UInt32 sm_cacheMagic;

   // Extension function structures.
   //
  public:
   struct {
      void (__stdcall* glMTexCoord2fv) (GLenum, GLfloat*);
      void (__stdcall* glMTexCoord4fv) (GLenum, GLfloat*);
      void (__stdcall* glSelectTexture)(GLenum);
   } m_multiTexExtSGI;

   struct {
      void (__stdcall* glMTexCoord2fv) (GLenum, GLfloat*);
      void (__stdcall* glMTexCoord4fv) (GLenum, GLfloat*);
      void (__stdcall* glSelectTexture)(GLenum);
   } m_multiTexExtARB;

   // retail 1.000: a single proc pointer at 0x18, fetched as "glColorTableEXT" in determineExtensions
   // (0x62bf5c stores it to [this+0x18]); member name and signature are guesses (confidence 60).
   void (__stdcall* m_glColorTableEXT)(GLenum, GLenum, GLsizei, GLenum, GLenum, const GLvoid*);

   // retail 1.000: one bool at 0x1c (ctor 0x62bcd4 clears byte [this+0x1c], m_currFrameKey at 0x20);
   // no m_supportsEdgeClamp (no "edge_clamp" string in the 1.000 exe).
   bool m_supportsPackedPixels;

   enum GeneralState {
      Disabled = 0,
      Enabled,
      Undetermined
   };
  
  private:
   // retail 1.000: no Dyn forms (dumpOGLTextureNormalDyn, dumpOGLTexturePackedDyn)
   void dumpOGLTextureNormal(const GFXBitmap*, const bool clamp);
   void dumpOGLTextureAlpha(const GFXBitmap*, const bool clamp);
   void dumpOGLTextureTransparent(const GFXBitmap*, const bool clamp);
   void dumpOGLLightmap(GFXLightMap*);

   void refreshOGLTextureNormal(const GFXBitmap*, const bool clamp);
   void refreshOGLTextureAlpha(const GFXBitmap*, const bool clamp);
   void refreshOGLTextureTransparent(const GFXBitmap*, const bool clamp);

   void dumpOGLTexturePacked(const GFXBitmap*, bool transparent, const bool clamp);
   void refreshOGLTexturePacked(const GFXBitmap*, bool transparent, const bool clamp);
   void dumpOGLLightmapPacked(GFXLightMap*);

   // retail 1.000: paletted textures (0x62ed68, 0x62f030; names are guesses, confidence 50)
   void dumpOGLTexturePaletted(const GFXBitmap*, bool transparent, const bool clamp);
   void refreshOGLTexturePaletted(const GFXBitmap*, const bool clamp);

   bool isFromCurrentRound(const GFXBitmap::CacheInfo&) const;
   bool isFromCurrentRoundLM(const GFXBitmap::CacheInfo&) const;
   bool isCurrentDynamic(const GFXBitmap::CacheInfo& in_rCI) const;
   GLuint getTexName(const GFXBitmap::CacheInfo& in_rCI) const;

   // retail 1.000 (0x62c164): no arena (the callers 0x62c3f7 and 0x62c71b load only edx)
   GLuint chooseDynamicName(GFXBitmap::CacheInfo& in_rCacheInfo);

  public:
   void touchEntryIfNecessary(GFXBitmap::CacheInfo& in_rCacheInfo);

  protected:
   static UInt32 sm_currFlushNum;

   UInt32        m_currFrameKey;

   GeneralState m_texUnitState[2];
   GLenum       m_texUnitMode[2];
   GLenum       m_srcBlend;
   GLenum       m_dstBlend;
   GeneralState m_transpEnabled;
   GeneralState m_zTestEnabled;
   GeneralState m_zWriteEnabled;
   GLenum       m_zMode;
   GeneralState m_fogEnabled;

   int          m_currentTexUnit;
   int          m_currentTexName[2];
   void setTexUnit(int u);

   UInt8*       m_pTranslationBuffer;

   // reconstruction (retail 1.000, 2026-11-24): the 1999 GLuint was `unsigned int` (Dynamix's own GL typedef, Tribes glLoader.cpp:33), so
   // this is Vector<unsigned int>: retail's gOGLTx calls the copy at 0x447130.., the UInt32 (= unsigned long) files the copy at 0x4c5548..
   // (two template instances). Borland's gl.h has `unsigned long`, so the element type is spelled out here.
   typedef Vector<unsigned int> TextureNameVector;
   TextureNameVector m_currNormalNames;

   // retail 1.000: 16-byte entry, no frameKey (ctor 0x62bcd4 steps entries by 0x10 and sets +8 = 1)
   struct DynamicCacheEntry {
      DynamicCacheEntry* pPrev;
      DynamicCacheEntry* pNext;

      UInt32             wrapNumber;
      unsigned int       texName;   // the 1999 GLuint (see TextureNameVector)
   };

   typedef Vector<DynamicCacheEntry> DCEntryVector;
   
   // retail 1.000 (0x7024f8): one entry count, not csm_sizeIndices[6]/csm_cacheDSize[6]
   //  (name a guess, confidence 40)
   static const UInt32 csm_numDynamicEntries;
   
   // retail 1.000: one cache, not six arenas: the ctor (0x62bcd4) builds a single vector at 0x70
   //  (setSize 0x1000) and links it to three single sentries at 0x80, 0x90, 0xa0; m_gamma at 0xb0,
   //  m_pPalette 0xb4, m_multiPalettes 0xb8, m_pSurface 0xc178, sizeof 0xc17c (new in create, 0x646646).
   //  Member names are the Tribes ones in the singular (guesses, confidence 50).
   DCEntryVector     m_dynamicEntries;

   DynamicCacheEntry m_freeListSentry;
   DynamicCacheEntry m_inuseSentryHead;
   DynamicCacheEntry m_inuseSentryTail;
   
   void refreshOGLTexture(const GFXBitmap*);

   DynamicCacheEntry* getCacheEntry(const GFXBitmap::CacheInfo& in_rCI);
   // retail 1.000: no getEntryArena/getArena (one cache)

   //-------------------------------------- Palette elements
  public:
   void setPalette(GFXPalette* in_pPalette);
   void setGamma(const float in_gamma);

   struct MPCacher {
      GLubyte data[256*4];
      GLubyte dataTransparent[256*4];
      GLushort dataPacked[256];
      GLushort dataPackedTransparent[256];
      GLenum  packedType;
      GLenum  packedTransparentType;
      Int32   paletteIndex;
   };

   float       m_gamma;

  private:
   GFXPalette* m_pPalette;

   MPCacher m_multiPalettes[16];

   MPCacher* getMPCache(const Int32 in_palIndex);

   void determineExtensions();

   Surface* m_pSurface;
  public:
   TextureCache(Surface*);
   ~TextureCache();

   bool supportsSGIMultiTexture() const { return m_multiTexExtSGI.glMTexCoord2fv != NULL; }
   bool supportsARBMultiTexture() const { return m_multiTexExtARB.glMTexCoord2fv != NULL; }
   bool supportsPackedPixels()    const { return m_supportsPackedPixels;                  }
   // retail 1.000: no supportsEdgeClamp(); the setne/and/test at 0x62c34b is this inline bool
   //  (name a guess, confidence 50)
   bool supportsPalettedTextures() const { return m_glColorTableEXT != NULL; }

   void cacheBitmap(const GFXBitmap*      in_pBitmap,
                    GFXBitmap::CacheInfo& in_rCacheInfo,
                    int                   in_texUnit,
                    const bool            in_clampMode);
   void refreshBitmap(const GFXBitmap*      in_pBitmap,
                      GFXBitmap::CacheInfo& in_rCacheInfo);
   bool setTexture(GFXBitmap::CacheInfo& in_rCacheInfo, int in_texUnit = 0);

   bool isCurrent(GFXBitmap::CacheInfo& in_rCacheInfo);
   bool isCurrentLM(GFXBitmap::CacheInfo& in_rCacheInfo);

   // For lightmaps
   //
   bool setLightmap(GFXBitmap::CacheInfo& in_rCacheInfo, int in_texUnit = 0);
   void cacheLightmap(GFXLightMap*          io_pLightmap,
                      GFXBitmap::CacheInfo& in_rCacheInfo,
                      int                   in_texUnit);

   void flushLightMap(GFXBitmap::CacheInfo& in_rCacheInfo);

   void enableTexUnits(const bool in_texUnit0,
                       const bool in_texUnit1 = false);
   void setTexMode(const GLenum in_mode0,
                   const GLenum in_mode1 = GL_REPLACE);
   void setBlendMode(const GLenum in_srcFactor,
                     const GLenum in_dstFactor);
   void setTransparent(const bool in_transp);
   void enableZBuffering(const bool   in_enableTest,
                         const bool   in_enableWrite,
                         const GLenum in_compare);
   void enableFog(const bool in_enable);

   void flushCache();
   void clearState();   

   void incFrameKey() { m_currFrameKey++; }

   // querys
  public:
   bool isTexturing() const { return m_texUnitState[0] == Enabled; }
};


//------------------------------------------------------------------------------
//-------------------------------------- HandleCache
//
struct HandleCacheEntry
{
   enum HandleFlags { LightMapValid = 1 };

   GFXTextureHandle  handle;
   UInt32            flags;
   HandleCacheEntry* hashLink;
   HandleCacheEntry* next;
   HandleCacheEntry* prev;

   Point2F coordScale, coordTrans;

   Point2F m_col0;
   Point2F m_col1;
   Point2F m_col2;

   bool isTerrain;
   UInt32 frameKey;

   const GFXBitmap* pBmp;
   GFXLightMap*     pLMap;
   int              size;
   GFXCacheCallback cb; // if it has one of these, we have to regen
                        // the bitmap when it's recached.

   GFXBitmap::CacheInfo  bitmapCacheInfo;
   GFXBitmap::CacheInfo* pLightmapCacheInfo;

   HandleCacheEntry();
   ~HandleCacheEntry();
};

class HandleCache
{
  private:
   int                  m_entryTableSize;
   int                  m_numHandles;
   HandleCacheEntry*    m_currentEntry;
   HandleCacheEntry**   m_entryTable;

   HandleCacheEntry     m_freeListTail;
   HandleCacheEntry     m_freeListHead;

   HandleCacheEntry*    m_array;

   void touch(HandleCacheEntry *entry);
   UInt32 HashHandle(GFXTextureHandle);
   Bool HandleEqual(const GFXTextureHandle&, const GFXTextureHandle&);

  public:
   HandleCache(int numHandles, int handleTableSize);
   ~HandleCache();

   void  HashInsert(HandleCacheEntry *);

   HandleCacheEntry* getFreeEntry(Surface::TextureCache*);
   HandleCacheEntry* getCurrentEntry() { return m_currentEntry; }

   GFXLightMap* getLightMap();
   void setLightMap(int lightScale, GFXLightMap *map);
   void setTextureMap(const GFXBitmap *bmp);
   void setMipLevel(int mipLevel);
   Bool setTextureHandle(GFXTextureHandle tex);
   void flush();
};

//------------------------------------------------------------------------------
//-------------------------------------- Public inlines
//
inline void
Surface::TextureCache::setBlendMode(const GLenum in_srcFactor,
                                    const GLenum in_dstFactor)
{
   if (in_srcFactor != m_srcBlend ||
       in_dstFactor != m_dstBlend) {
      glBlendFunc(in_srcFactor, in_dstFactor);
   }

   m_srcBlend = in_srcFactor;
   m_dstBlend = in_dstFactor;
}

inline void
Surface::TextureCache::setTransparent(const bool in_transp)
{
   GeneralState desired = in_transp ? Enabled : Disabled;

   if (desired != m_transpEnabled) {
      if (in_transp == true) {
         glEnable(GL_ALPHA_TEST);
         glAlphaFunc(GL_GREATER, GLclampf(0.65));
      } else {
         glDisable(GL_ALPHA_TEST);
      }
   }
   m_transpEnabled = desired;
}

inline void
Surface::TextureCache::enableFog(const bool in_enable)
{
   GeneralState desired = in_enable ? Enabled : Disabled;
   if (m_fogEnabled != desired) {
      m_fogEnabled = desired;

      if (in_enable)
         glEnable(GL_FOG);
      else
         glDisable(GL_FOG);
   }
}


inline void
Surface::TextureCache::enableZBuffering(const bool   in_enableTest,
                                        const bool   in_enableWrite,
                                        const GLenum in_compare)
{
   GeneralState desiredTest  = in_enableTest  ? Enabled : Disabled;
   GeneralState desiredWrite = in_enableWrite ? Enabled : Disabled;

   if (desiredTest != m_zTestEnabled) {
      if (in_enableTest)
         glEnable(GL_DEPTH_TEST);
      else
         glDisable(GL_DEPTH_TEST);
      m_zTestEnabled = desiredTest;
   }

   if (desiredWrite != m_zWriteEnabled) {
      if (in_enableWrite)
         glDepthMask(GL_TRUE);
      else
         glDepthMask(GL_FALSE);
      m_zWriteEnabled = desiredWrite;
   }


   if (in_compare != m_zMode) {
      glDepthFunc(in_compare);
      m_zMode = in_compare;
   }
}

inline void
Surface::TextureCache::clearState()
{
   m_texUnitState[0]    = Undetermined;
   m_texUnitState[1]    = Undetermined;
   m_texUnitMode[0]     = -1;
   m_texUnitMode[1]     = -1;
   m_srcBlend           = -1;
   m_dstBlend           = -1;
   m_transpEnabled      = Undetermined;
   m_zTestEnabled       = Undetermined;
   m_zWriteEnabled      = Undetermined;
   m_zMode              = -1;
   m_fogEnabled         = Undetermined;

   m_currentTexUnit    = -2;
   m_currentTexName[0] = -1;
   m_currentTexName[1] = -1;
}

inline void
Surface::TextureCache::setTexUnit(int u)
{
   const GLuint SGIS_TEXTURE_0 = 0x835E;
   const GLuint SGIS_TEXTURE_1 = 0x835F;
   AssertFatal(u == 0 || (supportsSGIMultiTexture() && u == 1), "oob tex unit");

   if (u != m_currentTexUnit) {
      m_currentTexUnit = u;

      if (supportsSGIMultiTexture())
         m_multiTexExtSGI.glSelectTexture(u == 0 ? SGIS_TEXTURE_0 : SGIS_TEXTURE_1);
   }
}

inline Surface::TextureCache::MPCacher*
Surface::TextureCache::getMPCache(const Int32 in_palIndex)
{
   if (m_multiPalettes[0].paletteIndex  == in_palIndex) return &m_multiPalettes[0];
   if (m_multiPalettes[1].paletteIndex  == in_palIndex) return &m_multiPalettes[1];
   if (m_multiPalettes[2].paletteIndex  == in_palIndex) return &m_multiPalettes[2];
   if (m_multiPalettes[3].paletteIndex  == in_palIndex) return &m_multiPalettes[3];
   if (m_multiPalettes[4].paletteIndex  == in_palIndex) return &m_multiPalettes[4];
   if (m_multiPalettes[5].paletteIndex  == in_palIndex) return &m_multiPalettes[5];
   if (m_multiPalettes[6].paletteIndex  == in_palIndex) return &m_multiPalettes[6];
   if (m_multiPalettes[7].paletteIndex  == in_palIndex) return &m_multiPalettes[7];
   if (m_multiPalettes[8].paletteIndex  == in_palIndex) return &m_multiPalettes[8];
   if (m_multiPalettes[9].paletteIndex  == in_palIndex) return &m_multiPalettes[9];
   if (m_multiPalettes[10].paletteIndex == in_palIndex) return &m_multiPalettes[10];
   if (m_multiPalettes[11].paletteIndex == in_palIndex) return &m_multiPalettes[11];
   if (m_multiPalettes[12].paletteIndex == in_palIndex) return &m_multiPalettes[12];
   if (m_multiPalettes[13].paletteIndex == in_palIndex) return &m_multiPalettes[13];
   if (m_multiPalettes[14].paletteIndex == in_palIndex) return &m_multiPalettes[14];
   if (m_multiPalettes[15].paletteIndex == in_palIndex) return &m_multiPalettes[15];

   return &m_multiPalettes[0];
}

} // namespace OpenGL

#ifdef __BORLANDC__
#pragma option -a.
#endif
#ifdef _MSC_VER
#pragma pack(pop)
#endif

#endif //_GOGLTX_H_
