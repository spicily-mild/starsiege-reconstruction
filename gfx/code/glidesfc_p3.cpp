// Reconstruction (partial file p3 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x627df0-0x62836c: AddVertexV .. SetTextureMap (setChromaKey, 0x628370, has a data byte in a data block shared with other parts: not in a part). Data stays delinked: the extern block below is the same in every part.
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

void AddVertexV(GFXSurface *, const Point3F *in_vert, DWORD)
{
   cur->x = in_vert->x + float(3<<18);
   cur->y = in_vert->y + float(3<<18);
   cur->oow = in_vert->z;

   curVertexShader(NULL);
   curVertexHazer(NULL);
   curVertexAlpher(NULL);
   vertexCount++;
   cur++;
}

void AddVertexVT(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, DWORD)
{
   cur->x = float(int(in_vert->x * 16.0f)) / 16.0f;
   cur->y = float(int(in_vert->y * 16.0f)) / 16.0f;
// cur->x = (in_vert->x + vertex_snapper); cur->x -= vertex_snapper;
// cur->y = (in_vert->y + vertex_snapper); cur->y -= vertex_snapper;
   //cur->oow = 1 / (in_vert->z / in_vert->w);
   //cur->ooz = 65535.0f * cur->oow;
   
   cur->oow = in_vert->z;
   if(in_tvert)
   {
      cur->tmuvtx[0].sow = (in_tvert->x * 255.0f + 0.5f) * cur->oow;
      cur->tmuvtx[0].tow = (in_tvert->y * 255.0f + 0.5f) * cur->oow;
   }
   curVertexShader(NULL);
   curVertexHazer(NULL);
   curVertexAlpher(NULL);
   vertexCount++;
   cur++;
}

void AddVertexVC(GFXSurface *, const Point3F *in_vert, const GFXColorInfoF *in_color, DWORD)
{
   cur->x = float(int(in_vert->x * 16.0f)) / 16.0f;
   cur->y = float(int(in_vert->y * 16.0f)) / 16.0f;
// cur->x = (in_vert->x + vertex_snapper); cur->x -= vertex_snapper;
// cur->y = (in_vert->y + vertex_snapper); cur->y -= vertex_snapper;
   cur->oow = in_vert->z;
   //cur->oow = 1 / (in_vert->z / in_vert->w);
   cur->ooz = 65535.0f * cur->oow;
   
   curVertexShader(in_color);
   curVertexHazer(in_color);
   curVertexAlpher(in_color);
   
   vertexCount++;
   cur++;
}

void AddVertexVTC_NoTex(GFXSurface *, const Point3F *in_vert, const Point2F * /*in_tvert*/, const GFXColorInfoF *in_color, DWORD /*in_key*/)
{
   cur->x = in_vert->x + float(3<<18);
   cur->y = in_vert->y + float(3<<18);

   cur->oow = in_vert->z;
   curVertexShader(in_color);
   curVertexHazer(in_color);
   curVertexAlpher(in_color);
      
   vertexCount++;
   cur++;
   curTex++;
}   

void AddVertexVTC_Textured(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD /*in_key*/)
{
   cur->x = in_vert->x + float(3<<18);
   cur->y = in_vert->y + float(3<<18);
   cur->oow = in_vert->z;
   
   cur->tmuvtx[0].sow = (in_tvert->x * textureScale.x + textureOffset.x) * cur->oow;
   cur->tmuvtx[0].tow = (in_tvert->y * textureScale.y + textureOffset.y) * cur->oow;
   
   curVertexShader(in_color);
   curVertexHazer(in_color);
   curVertexAlpher(in_color);
      
   vertexCount++;
   cur++;
   curTex++;
}

void AddVertexVTC_TwoPass(GFXSurface *, const Point3F *in_vert, const Point2F *in_tvert, const GFXColorInfoF *in_color, DWORD /*in_key*/)
{
   cur->x = in_vert->x + float(3<<18);
   cur->y = in_vert->y + float(3<<18);

   cur->oow = in_vert->z;
   
   curTex->z = in_vert->z;
   curTex->x = in_tvert->x;
   curTex->y = in_tvert->y;
   
   curVertexShader(in_color);
   curVertexHazer(in_color);
   curVertexAlpher(in_color);
      
   vertexCount++;
   cur++;
   curTex++;
}

//----------------------------------------------------------------------------

void SetTexturePerspective(GFXSurface *, Bool )
{
   // This is a NOP on the 3Dfx... all texturing is perspective
}

void SetFillMode(GFXSurface *, GFXFillMode fm)
{
   //fm = GFX_FILL_CONSTANT;
   //grConstantColorValue(0xFFFFFFFF);
   if(curFillMode == fm)
      return;
   curFillMode = fm;
   switch(fm)
   {
      case GFX_FILL_CONSTANT:
         newTexture = NULL;
         glide_table.fnAddVertexVTC = AddVertexVTC_NoTex;
         glide_table.fnEmitPoly = EmitPoly;
         grColorCombine(GR_COMBINE_FUNCTION_BLEND_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_CONSTANT, FALSE);
         break;
      case GFX_FILL_TEXTURE:
         glide_table.fnAddVertexVTC = AddVertexVTC_Textured;
         glide_table.fnEmitPoly = EmitPoly;
         grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
         guTexCombineFunction(0, GR_TEXTURECOMBINE_DECAL);
         break;
      case GFX_FILL_TWOPASS:
         glide_table.fnAddVertexVTC = AddVertexVTC_TwoPass;
         glide_table.fnEmitPoly = EmitPolyTwoPass;
         grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
         guTexCombineFunction(0, GR_TEXTURECOMBINE_DECAL);
         break;
   }
}

void SetFillModeDualTMU(GFXSurface *, GFXFillMode fm)
{
   if(curFillMode == fm)
      return;
   curFillMode = fm;
   glide_table.fnEmitPoly = EmitPoly;
   grHints(GR_HINT_STWHINT, 0);
   switch(fm)
   {
      case GFX_FILL_CONSTANT:
         newTexture = NULL;
         glide_table.fnAddVertexVTC = AddVertexVTC_NoTex;
         grColorCombine(GR_COMBINE_FUNCTION_BLEND_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_CONSTANT, FALSE);
         break;
      case GFX_FILL_TEXTURE:
         glide_table.fnAddVertexVTC = AddVertexVTC_Textured;
         grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
         grTexCombine( 0, GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
            GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
            FXFALSE, FXFALSE ); 
         break;
      case GFX_FILL_TWOPASS:
         glide_table.fnEmitPoly = EmitPoly2pDualTMU;
         glide_table.fnAddVertexVTC = AddVertex2pDualTMU;
         grFogColorValue(hazeColor);
         grHints(GR_HINT_STWHINT, GR_STWHINT_ST_DIFF_TMU1);

         grTexClampMode(1, GR_TEXTURECLAMP_CLAMP, GR_TEXTURECLAMP_CLAMP);
         grColorCombine(GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_LOCAL_ITERATED, GR_COMBINE_OTHER_TEXTURE, FXFALSE);
         grTexCombine(  0, GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            GR_COMBINE_FUNCTION_SCALE_OTHER, GR_COMBINE_FACTOR_LOCAL,
            FXFALSE, FXFALSE ); 
         grTexCombine(  1, GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
            GR_COMBINE_FUNCTION_LOCAL, GR_COMBINE_FACTOR_NONE,
            FXFALSE, FXFALSE ); 
         break;
   }
}

void SetTransparency(GFXSurface* /*io_pSurface*/, Bool enable)
{
//   Surface* pSurface = static_cast<Surface*>(io_pSurface);

   if(enable)
   {
//      if (pSurface->isVoodoo2 == false)
         grTexFilterMode(0, sg_nonblinearFilterMode, sg_nonblinearFilterMode);
      grChromakeyValue(0x00000000);
      grChromakeyMode(GR_CHROMAKEY_ENABLE);
   }
   else
   {
      grChromakeyMode(GR_CHROMAKEY_DISABLE);
//      if (pSurface->isVoodoo2 == false)
         grTexFilterMode(0, sg_bilinearFilterMode, sg_bilinearFilterMode);
   }

}

void SetTextureMap(GFXSurface *, const GFXBitmap *texture)
{
   AssertFatal(hCache && tCache, "Error - surface not locked");
   int longside = max(texture->getWidth(), texture->getHeight());

   float scale = 256.0f / float(longside);

   textureOffset.set(0, 0);
   textureScale.set(scale * texture->getWidth(), scale * texture->getHeight());

   newTexture = texture;
}

}
