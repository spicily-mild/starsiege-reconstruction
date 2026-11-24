// Reconstruction (partial file p1 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x626e3c-0x627664: Surface::setSurfaceAlphaBlend .. QueuePoly.
// retail 1.000: no fxSetAlphaVertHaze (unused in 1999 too: its only use is commented out in SetAlphaSource). Data stays delinked (externs).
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
void Surface::setSurfaceAlphaBlend(ColorF *color, float alpha)
{
   alphaColor = *color;
   alphaBlend = alpha;
}

void Surface::_setGamma()
{
   grGammaCorrectionValue(gamma);
}

Surface::~Surface()
{
   if (!--CacheUsageCount) {
      delete tCache; tCache = 0;
      delete hCache; hCache = 0;
   }

   if (sstWinOpen == true)
      grSstWinClose();
   sstWinOpen = false;
}

void SetZTest(GFXSurface *, int enable)
{
   switch(enable)
   {
      case GFX_NO_ZTEST:
         grDepthBufferFunction(GR_CMP_ALWAYS);
         grDepthMask(FXFALSE);
         break;
      case GFX_ZTEST:
         grDepthBufferFunction(GR_CMP_LEQUAL);
         grDepthMask(FXFALSE);
         break;
      case GFX_ZTEST_AND_WRITE:
         grDepthBufferFunction(GR_CMP_LEQUAL);
         grDepthMask(FXTRUE);
         break;
      case GFX_ZALWAYSBEHIND:
      case GFX_ZWRITE:
         grDepthBufferFunction(GR_CMP_ALWAYS);
         grDepthMask(FXTRUE);
         break;
   }
}

void ClearZBuffer(GFXSurface *)
{
   // SLOW!  Use only in emergencies...
   grColorMask(FXFALSE, FXFALSE);
   grDepthMask(FXTRUE);
   grBufferClear(0, 0, GR_WDEPTHVALUE_FARTHEST);
   grColorMask(FXTRUE, FXFALSE);
   grDepthMask(FXTRUE);
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------


#define MAX_VERTS 20


// New polygon interface functions...


typedef void (*fnVertexSetShade)(const GFXColorInfoF *);
typedef void (*fnVertexSetHaze)(const GFXColorInfoF *);
typedef void (*fnVertexSetAlpha)(const GFXColorInfoF *);

void fxSetShadeNone(const GFXColorInfoF *)
{
   cur->r = cur->g = cur->b = 255.0f;
}

void fxSetShadeConstant(const GFXColorInfoF *)
{
   cur->r = constantShade.red;
   cur->g = constantShade.green;
   cur->b = constantShade.blue;
}

void fxSetShadeVertex(const GFXColorInfoF *vert)
{
   cur->r = vert->color.red * 255.0f;
   cur->g = vert->color.green * 255.0f;
   cur->b = vert->color.blue * 255.0f;
}


void fxSetHazeNone(const GFXColorInfoF *)
{
   cur->a = 0.0f;
}

void fxSetHazeConstant(const GFXColorInfoF *)
{
   // set to the constant haze value
   cur->a = constantHaze;
}

void fxSetHazeVertex(const GFXColorInfoF *ci)
{
   cur->a = ci->haze * 255.0f;
}


void fxSetAlphaNone(const GFXColorInfoF *)
{
   // do nothing.
}

void fxSetAlphaConstant(const GFXColorInfoF *)
{
   // set to the constant haze value
//   cur->a = constantAlpha;
}

void fxSetAlphaVertex(const GFXColorInfoF *ci)
{
   cur->a = ci->alpha * 255.0f;
}


void SetShadeSource(GFXSurface *, GFXShadeSource ss)
{
   switch(ss)
   {
      case GFX_SHADE_NONE:
         curVertexShader = fxSetShadeNone;
         break;
      case GFX_SHADE_CONSTANT:
         curVertexShader = fxSetShadeConstant;
         break;
      case GFX_SHADE_VERTEX:
         curVertexShader = fxSetShadeVertex;
         break;
   }
}

void SetHazeSource(GFXSurface *, GFXHazeSource hs)
{
   if(curHazeSource == hs)
      return;
   curHazeSource = hs;
   switch(hs)
   {
      case GFX_HAZE_NONE:
         grFogMode(GR_FOG_DISABLE);
         curVertexHazer = fxSetHazeNone;
         break;
      case GFX_HAZE_CONSTANT:
         grFogMode(GR_FOG_WITH_ITERATED_ALPHA);
         curVertexHazer = fxSetHazeConstant;
         break;
      case GFX_HAZE_VERTEX:
         grFogMode(GR_FOG_WITH_ITERATED_ALPHA);
         curVertexHazer = fxSetHazeVertex;
         break;
   }
}

void SetAlphaSource(GFXSurface * sfc, GFXAlphaSource as)
{
   if (as != GFX_ALPHA_CONSTANT)
      sfc->setConstantAlpha(1.0f);

   if(curAlphaSource == as)
      return;
   curAlphaSource = as;
   switch(as)
   {
      case GFX_ALPHA_NONE:
         curVertexAlpher = fxSetAlphaNone;
         grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO,
            GR_BLEND_ONE, GR_BLEND_ZERO);
         break;
      case GFX_ALPHA_CONSTANT:
         curVertexAlpher = fxSetAlphaConstant;
         grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
               GR_BLEND_ONE, GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, FALSE);
         break;
      case GFX_ALPHA_VERTEX:
         curVertexAlpher = fxSetAlphaConstant;
         grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
               GR_BLEND_ONE, GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
               GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_NONE, FALSE);
         break;
      case GFX_ALPHA_TEXTURE:
         curVertexAlpher = fxSetAlphaNone;
         grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
               GR_BLEND_ONE, GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, FALSE);
         break;
      case GFX_ALPHA_FILL:
         curVertexAlpher = fxSetAlphaConstant;
         grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
               GR_BLEND_ONE, GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, FALSE);
         break;
      case GFX_ALPHA_ADD:
         curVertexAlpher = fxSetAlphaConstant;
         grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE, 
                              GR_BLEND_ONE,       GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, FALSE);
         break;
      case GFX_ALPHA_SUB:
         curVertexAlpher = fxSetAlphaConstant;
			curFillMode = -1;
         grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL_ALPHA,
                        GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
         grAlphaBlendFunction(GR_BLEND_ZERO, GR_BLEND_ONE_MINUS_SRC_COLOR, 
                              GR_BLEND_ONE,  GR_BLEND_ONE);
         grAlphaCombine(GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
               GR_COMBINE_LOCAL_CONSTANT, GR_COMBINE_OTHER_NONE, FALSE);
         break;
 
      //case GFX_ALPHA_TEXVERTEX:
		//	curVertexAlpher = fxSetAlphaVertHaze;
      //   grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, 
      //         GR_BLEND_ONE, GR_BLEND_ONE);
		//	grAlphaCombine(GR_COMBINE_FUNCTION_BLEND_OTHER,
		//						GR_COMBINE_FACTOR_LOCAL_ALPHA,
		//						GR_COMBINE_LOCAL_ITERATED,
		//						GR_COMBINE_OTHER_TEXTURE,
		//						FXFALSE);
			break;
 
      default:
         AssertFatal(0, "unknown blend mode");
   }
}

void InitVars()
{
   verts = vertBase;
   cur = verts;
   texCoords = texBase;
   curTex = texCoords;
   pavailedge = edges; // replace ClearEdgeLists()
   curVertexShader = fxSetShadeNone;
   curVertexHazer = fxSetHazeNone;
   curVertexAlpher = fxSetAlphaNone;
}   

void SetConstantHaze(GFXSurface *, float haze)
{
   // we haze with iterated alpha, so...
   constantHaze = 255.0f * haze;
}

void SetConstantShadeCF(GFXSurface *, const ColorF *col)
{
   constantShade.red   = col->red   * 255.0f;
   constantShade.green = col->green * 255.0f;
   constantShade.blue  = col->blue  * 255.0f;
}

void SetConstantShadeF(GFXSurface *, float intensity)
{
   constantShade.red = constantShade.green = constantShade.blue = intensity * 255.0f;
}

void SetConstantAlpha(GFXSurface *, float alpha)
{
   constantAlpha = 255.0f * alpha;
   UInt32 c = (UInt32(constantAlpha)      << 24) |
              (UInt32(constantFill.red)   << 16) |
              (UInt32(constantFill.green) << 8)  |
              (UInt32(constantFill.blue)  << 0);
   grConstantColorValue((int) c);
}

void SetFillColorCF(GFXSurface *, const ColorF *col)
{
   constantFill.red   = col->red   * 255.0f;
   constantFill.green = col->green * 255.0f;
   constantFill.blue  = col->blue  * 255.0f;
   
   UInt32 c = (UInt32(constantAlpha)      << 24) |
              (UInt32(constantFill.red)   << 16) |
              (UInt32(constantFill.green) << 8)  |
              (UInt32(constantFill.blue)  << 0);
   grConstantColorValue(c);
}

void SetFillColorI(GFXSurface *io_pSurface, Int32 index, DWORD paletteIndex)
{
   PALETTEENTRY color;
   GFXPalette *pal = io_pSurface->getPalette();
   int i;
   for(i = pal->numPalettes - 1; i > 0; i--)
   {
      if(pal->palette[i].paletteIndex == paletteIndex)
         break;
   }

   color = pal->palette[i].color[index];
   if (curAlphaSource == GFX_ALPHA_FILL) 
      constantAlpha = float(color.peFlags);

   constantFill.red   = color.peRed;
   constantFill.green = color.peGreen;
   constantFill.blue  = color.peBlue;
   UInt32 c = (UInt32(constantAlpha)      << 24) |
              (UInt32(constantFill.red)   << 16) |
              (UInt32(constantFill.green) << 8)  |
              (UInt32(constantFill.blue)  << 0);
   grConstantColorValue((int) c);
}

void SetHazeColorCF(GFXSurface *, const ColorF *col)
{
   UInt32 colr = (UInt32(col->red * 255.0f) << 16) | (UInt32(col->green * 255.0f) << 8) | UInt32(col->blue * 255.0f);
   hazeColor = colr;
   grFogColorValue(colr);
}

void SetHazeColorI(GFXSurface *io_pSurface, Int32 index)
{
   PALETTEENTRY color = io_pSurface->getPalette()->palette[0].color[index];
   UInt32 c = (UInt32(color.peRed) << 16) | (UInt32(color.peGreen) << 8) | UInt32(color.peBlue);
   hazeColor = c;
   grFogColorValue((int) c);
}

// grDrawTriangle(



void Draw3dBegin(GFXSurface *)
{
   AssertFatal(hCache && tCache, "Error - surface not locked");
   GFXMetrics.reset();

   //grBufferClear(0,0,GR_WDEPTHVALUE_FARTHEST);
   verts = vertBase;
   cur = verts;
   texCoords = texBase;
   curTex = texCoords;
   curSurf = fxSurfs;
   pavailedge = edges; // replace ClearEdgeLists()
#ifdef DEBUG
   GFXMetrics.textureSpaceUsed = 0;
   GFXMetrics.textureBytesDownloaded = 0;
   tCache->frameU++;
#endif
}

void Draw3dEnd(GFXSurface *surf)
{
   surf;
   return;
}

void QueuePoly(void)
{
   // add the polygon to the edge table, etc...
   if(DeltaCalcPolyW(&(curSurf->dwdx)))
   {
      curSurf->flags = 0;
      curSurf->spanList = 0;
      curSurf->tce = hCache->getCurrentEntry();
      curSurf->vertBase = verts;
      curSurf->tvertBase = texCoords;
      verts = cur;
      texCoords = curTex;
      curSurf->vertexCount = vertexCount;
      gfx_add_edges(curSurf); 
      curSurf++;      
   }
   else
   {
      cur = verts;
      curTex = texCoords;
   }
   vertexCount = 0;
}

//----------------------------------------------------------------------------

}
