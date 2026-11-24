// Reconstruction (partial file p10 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x628b50-0x628d08: DrawRect2d, DrawRect_f. Data stays delinked: the extern block below is the same in every part.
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

namespace Glide {

void 
DrawRect2d(GFXSurface*  io_pSurface,
           const RectI* in_rect,
           DWORD        in_color)
{
   Point2I a;

   a(in_rect->lowerR.x, in_rect->upperL.y);
   DrawLine2d(io_pSurface, &in_rect->upperL, &a, in_color);       //top
   DrawLine2d(io_pSurface, &a, &in_rect->lowerR, in_color);       //right

   a(in_rect->upperL.x, in_rect->lowerR.y);
   DrawLine2d(io_pSurface, &in_rect->upperL, &a, in_color);       //left
   DrawLine2d(io_pSurface, &a, &in_rect->lowerR, in_color);       //bottom
}

void 
DrawRect_f(GFXSurface*  io_pSurface,
           const RectI* in_rect,
           float        in_w,
           DWORD        in_color)
{
   RectI clippedRect = in_rect;
   if(!rectClip(&clippedRect, io_pSurface->getClipRect()))
      return;

   curFillMode = -1;
   SetFillColorI(io_pSurface, in_color, 0xFFFFFFFF);
   grColorCombine(GR_COMBINE_FUNCTION_BLEND_OTHER, GR_COMBINE_FACTOR_ONE,
                  GR_COMBINE_LOCAL_NONE, GR_COMBINE_OTHER_CONSTANT, FALSE);
   cur[0].x = clippedRect.upperL.x + .5f;
   cur[0].y = clippedRect.upperL.y + .5f;
   cur[0].oow = in_w;
   cur[0].a = constantAlpha;
   cur[1].x = clippedRect.lowerR.x + 1.5f;
   cur[1].y = clippedRect.upperL.y + .5f;
   cur[1].oow = in_w;
   cur[1].a = constantAlpha;
   cur[2].x = clippedRect.lowerR.x + 1.5f;
   cur[2].y = clippedRect.lowerR.y + 1.5f;
   cur[2].oow = in_w;
   cur[2].a = constantAlpha;
   cur[3].x = clippedRect.upperL.x + .5f;
   cur[3].y = clippedRect.lowerR.y + 1.5f;
   cur[3].oow = in_w;
   cur[3].a = constantAlpha;

   grDrawTriangle(cur, cur + 1, cur + 2);
   grDrawTriangle(cur, cur + 2, cur + 3);
}

}
