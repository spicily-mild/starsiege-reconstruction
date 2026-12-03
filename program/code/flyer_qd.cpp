// Reconstruction (partial file of the Flyer; retail 1.000 0x438348-0x438428: inspectWrite). Twin of Tank::inspectWrite 0x42fe64 (tank_p1c.cpp)
// with the base call first. Names are GUESSES (see flyer_q.h).
#include "flyer_p.h"   // was code/flyer_q.h (merged into flyer_p.h, 154th R10)

// 0x438348 (vtable slot 12): the base inspector, then name, id, position and heading
void Flyer::inspectWrite(Inspect *insp)
{
   Vehicle::inspectWrite(insp);
   insp->write(0x61a84, (Inspect::IString)getName());
   insp->write(0x61a85, (Int32)getId());
   insp->write(0x61a86, xform.p);
   insp->write(0x61a87, (RealF)tmatHeading(&xform));
}
