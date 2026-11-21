// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49ba00-0x49bae0: inspectWrite). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>

// 0x49ba00 (vtable slot 12, retail name Herc::inspectWrite): name, id, position and heading for the inspector
void Herc::inspectWrite(Inspect *insp)
{
   insp->write(0x61a84, (Inspect::IString)getName());
   insp->write(0x61a85, (Int32)getId());
   insp->write(0x61a86, xform.p);
   insp->write(0x61a87, (RealF)tmatHeading(&xform));
   Vehicle::inspectWrite(insp);
}
