// Reconstruction (partial file p18 of glidesfc.cpp, retail 1.000 0x628d08-0x629120: bitmapDraw.) glidetx job 2026-11-24 (retail texture cache API). Data stays delinked: the extern block below is the same in every part.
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

void bitmapDraw(GFXSurface*      io_pSfc,
                const GFXBitmap* in_pBM)
{
   int wpow = NearestPow(in_pBM->getWidth());
   int hpow = NearestPow(in_pBM->getHeight());

   int longside = max(wpow, hpow);
   int i, j;

   float offset = 0.0f;
   float scale = 256.0f / float(longside);

   textureOffset.set(offset, offset);
   textureScale.set(scale,scale);

   if(!tCache->setCurrentTexture(0, (DWORD) in_pBM, in_pBM->getSequenceNumber()))
   {
      allowSubSampling = false;
      if(wpow == in_pBM->getWidth() && hpow == in_pBM->getHeight()) {
         if ((in_pBM->attribute & BMA_TRANSLUCENT) == 0)
            tCache->downloadBitmap((GFXBitmap *) in_pBM);
         else
            tCache->downloadTranslucentBitmap((GFXBitmap *) in_pBM, io_pSfc->getPalette());
      } else {
         GFXBitmap bmp;
         bmp.height = hpow;
         bmp.stride = bmp.width = wpow;
         bmp.pBits = tCache->downloadBuffer;
         bmp.pMipBits[0] = bmp.pBits;
         bmp.detailLevels = 1;
         bmp.bitDepth = 8;
         bmp.paletteIndex = in_pBM->paletteIndex;
         for(j = 0; j < in_pBM->getHeight(); j++)
         {
            BYTE *src = in_pBM->getAddress(0, j);
            BYTE *dst = bmp.getAddress(0, j);
            BYTE *dstLast = dst + in_pBM->getWidth();
            while(dst < dstLast)
            {
               *dst++ = *src++;
            }
         }

         if ((in_pBM->attribute & BMA_TRANSLUCENT) == 0)
            tCache->downloadBitmap(&bmp);
         else
            tCache->downloadTranslucentBitmap(&bmp, io_pSfc->getPalette());
      }
      allowSubSampling = true;
   }
   tCache->activate(io_pSfc, false);
   curFillMode = GFX_FILL_TEXTURE;
   grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_ONE,
      GR_COMBINE_LOCAL_NONE, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
   glide_table.fnAddVertexVTC = AddVertexVTC_Textured;
   guTexCombineFunction(0, GR_TEXTURECOMBINE_DECAL);
   
   if(in_pBM->attribute & BMA_TRANSPARENT)
   {
      grTexFilterMode(0, sg_nonblinearFilterMode, sg_nonblinearFilterMode);
      grChromakeyValue(0x00000000);
      grChromakeyMode(GR_CHROMAKEY_ENABLE);
   }
   if (in_pBM->attribute & BMA_TRANSLUCENT)
   {
      grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
                           GR_BLEND_ONE, GR_BLEND_ONE);
      grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
                     GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, FALSE);
   }
   
   for(i = 0; i < vertexCount; i++)
   {
      verts[i].tmuvtx[0].sow = (texCoords[i].x * 
         textureScale.x + textureOffset.x) * verts[i].oow;
      verts[i].tmuvtx[0].tow = (texCoords[i].y * 
         textureScale.y + textureOffset.y) * verts[i].oow;
      verts[i].a = constantAlpha;
   }

   grDrawPolygonVertexList(vertexCount, verts);

   cur = verts;
   curTex = texCoords;
   vertexCount = 0;
   if (in_pBM->attribute & BMA_TRANSLUCENT)
   {
      grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO,
                           GR_BLEND_ONE, GR_BLEND_ZERO);
      curAlphaSource = (GFXAlphaSource)-1;
   }
   if(in_pBM->attribute & BMA_TRANSPARENT)
   {
      grChromakeyMode(GR_CHROMAKEY_DISABLE);
      grTexFilterMode(0, sg_bilinearFilterMode, sg_bilinearFilterMode);
   }
}

}
