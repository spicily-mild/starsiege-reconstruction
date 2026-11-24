// Reconstruction (partial file p13 of glidesfc.cpp, retail 1.000 0x626b80-0x626e3c: Surface::create.) glidetx job 2026-11-24 (retail texture cache API). Data stays delinked: the extern block below is the same in every part.
// Private declarations shared by the partial files glidesfc_pN.cpp (reconstruction of the 1999 glidesfc.cpp; data stays delinked).
#include <stdlib.h>
#include "glidesfc.h"

#include "g_bitmap.h"
#include "g_pal.h"
#include "fn_all.h"
#include "fn_table.h"
#include "gfxmetrics.h"
#include "p_txcach.h"

//#pragma pack(8)
#define __MSC__
#define DYNAHEADER
#include "glide.h"
#include "glidetx.h"
#include "d_caps.h"
#include "r_clip.h"
extern FunctionTable glide_table;
namespace Glide {
struct PolyStore
{
   PolyStore *pnext, *pprev;
   int state;
   int visxstart;
   DWORD spanList;
   DWORD renderer; // unused...
   DWORD flags;
   DWORD curblock; // current block of spans (4 to a block)
   // step constants
   double dwdx, dwdy, w0;
   HandleCacheEntry *tce;
   GrVertex *vertBase;
   Point3F *tvertBase;
   int vertexCount;
};

struct edge_t {
   edge_t   *pnext, *pprev, *pnextremove;
   Int32 x;
   Int32 dx;
   Int32 leading;
   PolyStore *ptrailsurf, *pleadsurf;
};

};
//----------------------------------------------------------------------------

extern "C" const Point3F *vList[];
extern "C" const Point2F *tList[];
extern "C" const GFXColorInfoF *cList[];
extern "C" DWORD kList[]; // key list.
extern "C" Glide::PolyStore  surfstack;
extern "C" Glide::edge_t  *pavailedge;
extern "C" Glide::edge_t  edgehead;
extern "C" Glide::edge_t  edgetail;
extern "C" Glide::edge_t  edges[];
extern "C" int __cdecl DeltaCalcPolyW(void *calcStruct);
extern "C" int __cdecl gfx_add_edges(void *surface);
extern "C" int __cdecl gfx_scan_edges_bool(int dstY);
extern "C" int vertexCount;
namespace Glide
{
extern int CacheUsageCount;
extern TextureCache *tCache;
extern HandleCache *hCache;
extern DWORD hazeColor;
extern GFXShadeSource curShadeSource;
extern GFXHazeSource curHazeSource;
extern GFXAlphaSource curAlphaSource;
extern int curFillMode;
extern Bool stateChanged;
extern GrVertex vertBase[8192];
extern Point3F texBase[8192];
extern GrVertex *verts;
extern Point3F *texCoords;
extern Point3F *curTex;
extern GrVertex *cur;
extern float constantHaze;
extern float constantAlpha;
extern ColorF constantShade;
extern ColorF constantFill;
typedef void (*fnVertexSetShade)(const GFXColorInfoF *);
typedef void (*fnVertexSetHaze)(const GFXColorInfoF *);
typedef void (*fnVertexSetAlpha)(const GFXColorInfoF *);
extern fnVertexSetShade curVertexShader;
extern fnVertexSetHaze curVertexHazer;
extern fnVertexSetAlpha curVertexAlpher;
extern PolyStore fxSurfs[3000];
extern PolyStore *curSurf;
extern bool allowSubSampling;
extern bool idle; extern bool drawToFrontBuffer; extern bool ztest; extern bool queuePolys; extern bool sg_bilinear;
extern GrTextureFilterMode_t sg_bilinearFilterMode, sg_nonblinearFilterMode;
extern const GFXBitmap *newTexture; extern int g_useCard;
extern Point3F alphaPolyPts[4];
extern float lscale, rscale, tscale, bscale;
extern Point2F textureOffset, textureScale;
void SetFillModeDualTMU(GFXSurface *, GFXFillMode fm);
void Draw3dBegin(GFXSurface *);
void InitVars();
void SetFillColorI(GFXSurface *io_pSurface, Int32 index, DWORD paletteIndex);
void DrawLine2d(GFXSurface*, const Point2I*, const Point2I*, DWORD);
void EmitPolyTwoPass(GFXSurface* surf);
void EmitPoly(GFXSurface* surf);
void EmitPoly2pDualTMU(GFXSurface *surf);
void AddVertex2pDualTMU(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD);
}
extern int glideHackVal;

int NearestPow(int);
namespace Glide {
void validateLightMapSize(Point2I *size);
void AddVertexVTC_Textured(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD);
bool setupBitmapPoints(GFXSurface *sfc, int x0, int y0, int x1, int y1);
void setupBitmapTexCoords(float x0, float y0, float x1, float y1);
void bitmapDraw(GFXSurface *io_pSfc, const GFXBitmap *in_pBM);

GFXSurface*
Surface::create(HWND  hwnd,
                Int32 in_width,
                Int32 in_height, bool fullscreen)
{
   Surface *ret = new Surface();
   if(!ret)
      return NULL;
   ret->surfaceWidth = in_width;
   ret->surfaceHeight = in_height;
   ret->surfaceStride = 2048;
   GrHwConfiguration hwconfig;
   grGlideInit();
   // qeury hardware
   if(!grSstQueryHardware(&hwconfig))
   {
      delete ret;
      UnloadGlide();
      return NULL;
   }
   ret->tmuCount = 1;
   if(hwconfig.SSTs[g_useCard].type == GR_SSTTYPE_VOODOO) {
      ret->tmuCount = hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.nTexelfx;
      if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.fbiRev > 200) {
         ret->isVoodoo2 = true;
      } else {
         ret->isVoodoo2 = false;
      }
   } else if(hwconfig.SSTs[g_useCard].type == GR_SSTTYPE_SST96) {
      ret->tmuCount = hwconfig.SSTs[g_useCard].sstBoard.SST96Config.nTexelfx;
   }

   grSstSelect(g_useCard);
   int mode;
   if(!fullscreen)
      mode = GR_RESOLUTION_NONE;

   else if (in_width == 512 && in_height == 384)
      mode = GR_RESOLUTION_512x384;
   else if (in_width == 640 && in_height == 400)
      mode = GR_RESOLUTION_640x400;
   else if (in_width == 640 && in_height == 480)
      mode = GR_RESOLUTION_640x480;
   else if (in_width == 800 && in_height == 600)
      mode = GR_RESOLUTION_800x600;
//   else if (in_width == 856 && in_height == 480)
//      mode = GR_RESOLUTION_856x480;
//   else if (in_width == 960 && in_height == 720)
//      mode = GR_RESOLUTION_960x720;
   else if (in_width == 1024 && in_height == 768)
      mode = GR_RESOLUTION_1024x768;
   else
   {
      delete ret;
      return NULL;
   }

   FxBool openSuccess;
   if (fullscreen == true) {
      openSuccess = grSstWinOpen((unsigned long)NULL,
                                 mode,
                                 GR_REFRESH_60Hz,
                                 GR_COLORFORMAT_ARGB,
                                 GR_ORIGIN_UPPER_LEFT,
                                 2, 1);
   } else {
      openSuccess = grSstWinOpen((unsigned long) hwnd,
                                 mode,
                                 GR_REFRESH_60Hz,
                                 GR_COLORFORMAT_ARGB,
                                 GR_ORIGIN_UPPER_LEFT,
                                 2, 1);
   }

   if(openSuccess == FALSE) {
      delete ret;
      return NULL;
   }
   ret->sstWinOpen = true;

   grGammaCorrectionValue(ret->gamma);
   grCullMode(GR_CULL_NEGATIVE);
   grTexFilterMode(0, sg_bilinearFilterMode, sg_bilinearFilterMode);
   grTexMipMapMode(0, GR_MIPMAP_NEAREST, FALSE);
   // retail 1.000: no grTexClampMode(0, WRAP, WRAP) calls here (the Tribes file has two)
   grDepthBufferMode(GR_DEPTHBUFFER_WBUFFER);   // this is a NOP on 3Dfx.

   CacheUsageCount++;
   if(!tCache) {
      tCache = new TextureCache(ret->tmuCount, 900);
      hCache = new HandleCache(2048, 2048);
   }
   tCache->flush();
   hCache->flush();
   if(ret->tmuCount > 1) {
      glide_table.fnSetFillMode = SetFillModeDualTMU;
      grTexFilterMode(1, sg_bilinearFilterMode, sg_bilinearFilterMode);
      grTexMipMapMode(1, GR_MIPMAP_NEAREST, FALSE);
   }
   return ret;
}

}
