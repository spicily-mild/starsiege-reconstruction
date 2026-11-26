// Reconstruction (partial file; retail 1.000 0x439330-0x439368: slot 72 getEyePosition). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x439330 (slot 72, scripting-table name getEyePosition): the second row of the vehicle transform
Point3F Flyer::getEyePosition()
{
   TMat3F *t = &xform;
   Point3F v;
   t->getRow(1, &v);
   return v;
}
