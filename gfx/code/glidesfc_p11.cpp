// Reconstruction (partial file p11 of glidesfc.cpp, Tribes back-port). Retail 1.000 0x626734-0x626b80: Surface::Surface, getCaps, drawSurfaceToBitmap, init. Data stays delinked (extern block).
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

Surface::Surface()
{
   surfaceType = SURFACE_3DFX;
   functionTable = &glide_table;
   alphaBlend = 0;
   sstWinOpen = false;

   //nearDist = 0.2;
   //farDist  = 20000;
}

DWORD Surface::getCaps()
{
   return GFX_DEVCAP_SUPPORTS_CONST_ALPHA | GFX_DEVCAP_PALETTE_CHANGE_NOFLASH;
}


void Surface::drawSurfaceToBitmap(GFXBitmap *bmp)
{
   if(bmp->getWidth() != surfaceWidth || bmp->getHeight() != surfaceHeight ||
         bmp->bitDepth != 24)
      return;
   GrLfbInfo_t info;
   info.size = sizeof(info);
   
   grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER, 
         GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXTRUE,
         &info);

   int i, j;
   for(j = 0; j < surfaceHeight; j++)
   {
      unsigned short *srcPtr = (unsigned short*)(((char*)info.lfbPtr) + j*info.strideInBytes);
      unsigned char *dstPtr = bmp->getAddress(0, j);
      for(i = 0; i < surfaceWidth; i++)
      {
         unsigned short pix = *srcPtr++;
         *dstPtr++ = (pix & 0x1F) << 3;
         *dstPtr++ = ((pix >> 5) & 0x3F) << 2;
         *dstPtr++ = (pix >> 11) << 3;
      }
   }
   grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER);
}

bool Surface::init(Vector<ResSpecifier>* resVector,
                   bool&                 windowed)
{
   windowed = false;
   resVector->setSize(0);
   static bool in      = FALSE;
   static int  highRes = 0;
   if(!in)
   {
      GrHwConfiguration hwconfig;
      if(!LoadGlide())
         return false;
      grSstQueryBoards(&hwconfig);
      if( hwconfig.num_sst < 1)
         return false;
      else if (hwconfig.num_sst > 1) {
         // Must select the card we're going to use...

         g_useCard = 0;
      } else {
         g_useCard = 0;
      }


      grGlideInit();
      grSstQueryHardware(&hwconfig);

      // Test for high res modes
      if (hwconfig.SSTs[g_useCard].type != GR_SSTTYPE_AT3D) {
         highRes = 0;

         // Both Voodoo and SST96 put the fbRam in the same place, so...
         if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.fbRam >= 4) {
            highRes = 1;   // low bit indicates 800x600

            if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.fbRam >= 8)
               highRes |= 2;
         }
         
         if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.sliDetect == 1) {
            // Test the SLI configuration
            if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.fbRam >= 2) {
               highRes |= 1;
            }
            
            // Second bit indicates 960x720 (1024?)
            if (hwconfig.SSTs[g_useCard].sstBoard.VoodooConfig.fbRam >= 4) {
               highRes |= 2;
            }
         }
      } else {
         AssertWarn(0, "What the heck is an AT3D?");
      }
         
      InitVars();
      in = true;
   }

   resVector->clear();
   resVector->push_back(ResSpecifier(Point2I(512, 384), false));
   resVector->push_back(ResSpecifier(Point2I(640, 400), false));
   resVector->push_back(ResSpecifier(Point2I(640, 480), false));
   if (highRes & 0x1) {
//      resVector->push_back(ResSpecifier(Point2I(856, 480), false));
      resVector->push_back(ResSpecifier(Point2I(800, 600), false));
   }
   if (highRes & 0x2) {
//      resVector->push_back(ResSpecifier(Point2I(960,  720), false));
      resVector->push_back(ResSpecifier(Point2I(1024, 768), false));
   }
   
   // if it's rush/voodoo2, do this:
   //windowed = true;
   
   return in;
}


}
