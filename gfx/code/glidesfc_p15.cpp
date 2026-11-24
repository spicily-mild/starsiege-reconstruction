// Reconstruction (partial file p15 of glidesfc.cpp, retail 1.000 0x6285bc-0x628920: RegisterTexture, RegisterTextureCB.) glidetx job 2026-11-24 (retail texture cache API). Data stays delinked: the extern block below is the same in every part.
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

void 
RegisterTexture(GFXSurface*      /*io_pSfc*/,
                GFXTextureHandle th,
                int              sizeX,
                int              sizeY,
                int              offsetX,
                int              offsetY,
                int              lightScale,
                GFXLightMap*     map,
                const GFXBitmap* tex,
                int              /*mipLevel*/)
{
   AssertFatal(tex->getWidth() <= 256 && tex->getWidth() > 0 && tex->getHeight() <= 256
               && tex->getHeight() > 0, "Invalid texture size");

   AssertFatal(hCache && tCache, "Error - surface not locked");
   HandleCacheEntry *ent = hCache->getFreeEntry(); // should be get free entry...
   
   ent->handle = th;
   ent->key    = (DWORD) tex; // key used for cacheing.
   ent->cb     = 0;
   ent->size   = 0;
   ent->bmp    = (GFXBitmap *) tex;
   ent->lMap   = map;
   
   ent->flags  = 0;

   ent->lmapSize.set(NearestPow(map->size.x),
                     NearestPow(map->size.y));
   validateLightMapSize(&ent->lmapSize);

   int longside = max(tex->getWidth(), tex->getHeight());

   ent->coordScale.set(sizeX * 256.0f / float(longside),
                       sizeY * 256.0f / float(longside));

   ent->coordTrans.set(offsetX * 256.0f / float(longside),
                       offsetY * 256.0f / float(longside));

   float scx = float(sizeX) / float(1 << lightScale);
   float scy = float(sizeY) / float(1 << lightScale);

   longside = max(ent->lmapSize.x, ent->lmapSize.y); 
   float baseoff = 128.0f / float(longside);

   ent->lmapScale.set(256.0f * scx / float(longside),
                      256.0f * scy / float(longside));

   ent->lmapTrans.set(baseoff + ent->lmapScale.x * map->offset.x / float(sizeX),
                      baseoff + ent->lmapScale.y * map->offset.y / float(sizeY));

   if(sizeX == tex->getWidth() && sizeY == tex->getHeight() &&
      offsetX == 0       && offsetY == 0         &&
      map->offset.x == 0 && map->offset.y == 0   &&
      ((map->size.x - 1) << lightScale) == sizeX &&
      ((map->size.y - 1) << lightScale) == sizeY)
   {
      ent->clamp = true;
   } else {
      ent->clamp = false;
   }

   hCache->HashInsert(ent);
}

void 
RegisterTextureCB(GFXSurface*      /*io_pSfc*/,
                  GFXTextureHandle tex,
                  GFXCacheCallback cb,
                  int              csizeX, 
                  int              /*csizeY*/,
                  int              /*lightScale*/,
                  GFXLightMap*     map)
{
   AssertFatal(hCache && tCache, "Error - surface not locked");
   HandleCacheEntry *ent = hCache->getFreeEntry(); // should be get free entry...
   
   ent->handle = tex;
   ent->key    = hCache->GetNextCbKey();
   ent->cb     = cb;
   ent->size   = csizeX;
   ent->lMap   = map;
   ent->flags  = 0;

   ent->coordScale.set(256.0, 256.0);
   ent->coordTrans.set(0, 0);

   ent->lmapSize.set(NearestPow(map->size.x), NearestPow(map->size.y));

   float spow   = float(NearestPow(map->size.x));
   float scale  = (map->size.x - 1) / spow;
   float offset = 128.0f / spow; // half a texel offset;

   scale *= 256.0f;// - 2 * offset;

   ent->lmapScale.set(scale,  scale);
   ent->lmapTrans.set(offset, offset);
   ent->clamp = true;

   hCache->HashInsert(ent);
}

}
