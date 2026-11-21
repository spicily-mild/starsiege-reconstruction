// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x431414-0x431480: sub_431414). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x431414 (GUESS 0.2): the image flag at +0x224 is set while a point (the camera?) is within 1 unit (squared distance < 1.0) of the eye
void Tank::sub_431414(ShapeHdr2 *o)
{
   Point3F *p = &o->p4->pos98;
   Point3F *q = &xform2.p;
   if ((p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y) + (p->z - q->z) * (p->z - q->z) < 1.0f)
      image->flag224 = 1;
   else
      image->flag224 = 0;
}
