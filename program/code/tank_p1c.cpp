// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42fe64-0x42ff44: inspectWrite). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x42fe64 (vtable slot 12): name, id, position and heading for the inspector
void Tank::inspectWrite(Inspect *insp)
{
   insp->write(0x61a84, (Inspect::IString)getName());
   insp->write(0x61a85, (Int32)getId());
   insp->write(0x61a86, xform.p);
   insp->write(0x61a87, (RealF)tmatHeading(&xform));
   Vehicle::inspectWrite(insp);
}
