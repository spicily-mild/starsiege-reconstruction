// Reconstruction (partial file p4 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x6283b8-0x6285bc: numPendingFlips .. validateLightMapSize. Data stays delinked: the extern block below is the same in every part.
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

int numPendingFlips()
{
   return (grSstStatus() >> 28) & 0x7;
}

void Surface::flip()
{
   if(alphaBlend != 0)
   {
      alphaPolyPts[0].set(0,0,1);
      alphaPolyPts[1].set(getWidth(),0,1);
      alphaPolyPts[2].set(getWidth(),getHeight(),1);
      alphaPolyPts[3].set(0,getHeight(),1);

      setAlphaSource(GFX_ALPHA_CONSTANT);
      setHazeSource(GFX_HAZE_NONE);
      setShadeSource(GFX_SHADE_NONE);
      setFillMode(GFX_FILL_CONSTANT);
      setConstantAlpha(alphaBlend);
      setFillColor(&alphaColor); 
      addVertex(alphaPolyPts);
      addVertex(alphaPolyPts+1);
      addVertex(alphaPolyPts+2);
      addVertex(alphaPolyPts+3);
      emitPoly();
   }

   while(numPendingFlips() > 1)
   {
      Sleep(10); // wait 10 ms.
   }
   grSstIdle();

   if (GFXPrefs.waitForVSync == true)
      grBufferSwap(1);
   else
      grBufferSwap(0);
}

void ClearScreen(GFXSurface *io_pSurface, DWORD in_color)
{
   PALETTEENTRY color;
   int c;
   if(io_pSurface->getPalette())
   {
      
      color = (io_pSurface->getPalette())->palette[0].color[in_color];
      c = (UInt32(color.peRed) << 16) | (UInt32(color.peGreen) << 8) | UInt32(color.peBlue);
   }
   else
      c = 0;
   grBufferClear(c, 0, 0);
}

Bool SetTextureHandle(GFXSurface *, GFXTextureHandle tex)
{
   bool ret = hCache->setTextureHandle(tex);
#ifdef DEBUG
   if(!ret)
      return ret;

   HandleCacheEntry *ent = hCache->getCurrentEntry();
   if(ent->cb == 0)
   {
      const GFXBitmap *tex = ent->bmp;
      AssertFatal(tex->getWidth() <= 256 && tex->getWidth() > 0 && tex->getHeight() <= 256
               && tex->getHeight() > 0, "Invalid texture size");
   }

#endif
   return ret;
}

void validateLightMapSize(Point2I *size)
{
   while((size->x << 3) < size->y)
      size->x <<= 1;
   while((size->y << 3) < size->x)
      size->y <<= 1;
}

}
