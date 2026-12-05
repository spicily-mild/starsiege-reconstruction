// Reconstruction (Starsiege-only; retail 1.000 0x42e070, 236 B): the half-extent of the hull's first part: asks the first object of the first
// node of the shape instance (obj594) for its box (a virtual of ObjectInstance, slot 14 = getBox(ShapeInstance*, Box3F&)), scales the extent by 0.5
// and keeps at least 0.5 per axis. Names GUESSES (0.2). Bounds/evidence: tank_w7.cpp's first comment (not yet written).
#include "tank_w7_p.h"

Point3F *W7Tank::halfExtent(Point3F *out)
{
   Box3F box;
   ESShapeInstance *o = obj594;
   TSShapeInstance::NodeInstance *ni = o->getNode(0);
   ni->fObjectList[0]->getBox(o, box);
   Point3F e = box.fMax;
   e -= box.fMin;
   e.x = 0.5f * e.x; e.y = 0.5f * e.y; e.z = 0.5f * e.z;
   if (e.x < 0.5f) e.x = 0.5f;
   if (e.y < 0.5f) e.y = 0.5f;
   if (e.z < 0.5f) e.z = 0.5f;
   *out = e;
   return out;
}
