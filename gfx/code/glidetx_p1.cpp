// Reconstruction (partial file p1 of glidetx.cpp, retail 1.000 0x62976c-0x62977c). CountBits.
// Data (mipCap, allowSubSampling, subsamp, startdet) stays delinked: extern block.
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
int CountBits(int in_val)
{
	int ret = 0;
	while(in_val)
	{
		ret++;
		in_val >>= 1;		
	}
	return ret;
}


}
