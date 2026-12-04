// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x439854: a distance test for the render query). Names are GUESSES (see flyer_ub.h).
#include "code/flyer_ub.h"

// stand-in (GUESS 0.1) for the object the render query (0x4386e4 reads it at +0x40c of its own argument) passes: a pointer at +4 to a record whose
// Point3F at +0x98 is a position
struct FlyerViewInfo { char pad[0x98]; Point3F pos; };
struct FlyerViewRef { int pad0; FlyerViewInfo *info; };

// 0x439854 (GUESS 0.2: flags the image record (+0x598) when the viewer position is within 1.0 of the second transform's translation, +0x4d4)
void Flyer::sub_439854(FlyerViewRef *v)
{
   const Point3F *a = &v->info->pos;
   const Point3F *b = &xform2.p;
   if ((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z) < 1.0f)
      image->flag224 = 1;
   else
      image->flag224 = 0;
}
