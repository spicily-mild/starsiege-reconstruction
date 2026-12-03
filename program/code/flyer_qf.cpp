// Reconstruction (partial file of the Flyer; retail 1.000 0x4381cc-0x438348: inspectRead). Twin of Tank::inspectRead 0x42fce8 (tank_p1.cpp) with the
// base call first. Names are GUESSES (see flyer_q.h).
#include "code/flyer_q.h"

// 0x4381cc (vtable slot 11): the inspector changed name, id, position or heading: move the vehicle there
void Flyer::inspectRead(Inspect *insp)
{
   Vehicle::inspectRead(insp);
   char name[Inspect::MAX_STRING_LEN + 1];
   Int32 id;
   Point3F pos(0, 0, 0);
   RealF heading;
   insp->read(0x61a84, name);
   insp->read(0x61a85, id);
   insp->read(0x61a86, pos);
   insp->read(0x61a87, heading);
   SimObjectTransformEvent ev(TMat3F(EulerF(0, 0, heading), pos));
   processEvent(&ev);
}
