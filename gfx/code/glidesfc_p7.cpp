// Reconstruction (partial file p7 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x629120-0x6293fc: setupBitmapPoints, setupBitmapTexCoords. Data stays delinked: the extern block below is the same in every part.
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
void EmitPolyTwoPass(GFXSurface* surf);
void EmitPoly(GFXSurface* surf);
void EmitPoly2pDualTMU(GFXSurface *surf);
void AddVertex2pDualTMU(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD);
}
extern int glideHackVal;

namespace Glide {

bool setupBitmapPoints(GFXSurface *sfc,
                       int x0, int y0,
                       int x1, int y1)
{
   lscale = tscale = 0.0f;
   rscale = bscale = 1.0f;

   if(sfc->getFlags() & GFX_DMF_RCLIP) {
      RectI *cr = sfc->getClipRect();
      float le = float(cr->upperL.x);
      float te = float(cr->upperL.y);
      float re = float(cr->lowerR.x) + 1.0f;
      float be = float(cr->lowerR.y) + 1.0f;

      if(x0 >= re || (x0 + x1) <= le || y0 >= be || (y0 + y1) <= te)
         return false;

      if(x0 < le)
         lscale = (le - x0) / x1;
      if(y0 < te)
         tscale = (te - y0) / y1;
      if(x0 + x1 > re)
         rscale = (re - x0) / x1;
      if(y0 + y1 > be)
         bscale = (be - y0) / y1;
   }

   cur[0].x = float(x0) + float(lscale * x1);
   cur[0].y = float(y0) + float(tscale * y1);
   cur[1].x = float(x0) + float(rscale * x1);
   cur[1].y = float(y0) + float(tscale * y1);
   cur[2].x = float(x0) + float(rscale * x1);
   cur[2].y = float(y0) + float(bscale * y1);
   cur[3].x = float(x0) + float(lscale * x1);
   cur[3].y = float(y0) + float(bscale * y1);

   int i;
   for(i = 0; i < 4; i++) {
      cur->oow = 1.0f;
      cur->r = cur->g = cur->b = cur->a = 1.0f;
      cur++;
   }

   vertexCount = 4;
   return true;
}

void
setupBitmapTexCoords(float x0, float y0,
                     float x1, float y1)
{
   curTex[0].x = float(x0) + float(x1 - x0) * lscale;
   curTex[0].y = float(y0) + float(y1 - y0) * tscale;
   curTex[0].z = 1.0f;
   curTex[1].x = float(x0) + float(x1 - x0) * rscale;
   curTex[1].y = curTex[0].y;
   curTex[1].z = 1.0f;
   curTex[2].x = curTex[1].x;
   curTex[2].y = float(y0) + float(y1 - y0) * bscale;
   curTex[2].z = 1.0f;
   curTex[3].x = curTex[0].x;
   curTex[3].y = curTex[2].y;
   curTex[3].z = 1.0f;
   curTex += 4;
}

}
