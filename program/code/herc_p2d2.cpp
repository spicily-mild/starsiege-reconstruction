// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a3354). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a3354 (GUESS 0.2; Tank twin 0x431414): the image flag at +0x224 is set while a point (the camera?) is within 1 unit (squared distance
// < 1.0) of the eye
void Herc::sub_4a3354(ShapeHdr2 *o)
{
   Point3F *p = &o->p4->pos98;
   Point3F *q = &xform2.p;
   if ((p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y) + (p->z - q->z) * (p->z - q->z) < 1.0f)
      image->flag224 = 1;
   else
      image->flag224 = 0;
}
