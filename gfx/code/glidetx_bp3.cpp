// Reconstruction (partial file glidetx_bp3 of glidetx.cpp, back-port of Tribes glidetx.cpp, retail 1.000 0x62a5c0). activate.
#include <stdlib.h>
#include "fn_all.h"
#include "g_pal.h"
#include "g_bitmap.h"
#include "p_txcach.h"

#define __MSC__
#define DYNAHEADER
#include "glide.h"
#include "glidetx.h"
#include "gfxmetrics.h"
#include "g_surfac.h"

int NearestPow(int);
namespace Glide
{
extern TextureCache *tCache;
extern int mipCap;
extern bool allowSubSampling;
extern int subsamp;
extern int startdet;
int CountBits(int in_val);
void TextureCache::activate(GFXSurface *sfc, bool skipPalette)
{
   // check if we need to download a different palette
   if(!skipPalette)
   {
      DWORD palIndex = curEntry->paletteIndex;
      if(palIndex != curPaletteIndex)
      {
         GFXPalette::MultiPalette *mp = sfc->pPalette->findMultiPalette(curEntry->paletteIndex);
         GuTexTable t;

         for(int i = 0; i < 256; i++)
         {
            PALETTEENTRY color = mp->color[i];
            t.palette.data[i] = (UInt32(color.peRed)   << 16) |
                                (UInt32(color.peGreen) << 8 ) |
                                (UInt32(color.peBlue) );
         }
         grTexDownloadTable(0, GR_TEXTABLE_PALETTE, (void *) &t);
         curPaletteIndex = curEntry->paletteIndex;
         GFXMetrics.numPaletteDLs++;
      }
   }

   if(changed)
   {
      GrTexInfo ti;
      ti.smallLod = curEntry->smallLod;
      ti.largeLod = curEntry->largeLod;
      ti.aspectRatio = curEntry->aspectRatio;
      ti.format = curEntry->textureFormat;
      grTexSource(curTMU, curEntry->texAddress, GR_MIPMAPLEVELMASK_BOTH, &ti);
   }
}

}
