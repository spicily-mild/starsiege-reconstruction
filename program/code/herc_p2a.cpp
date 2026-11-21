// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a1bfc). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a1bfc (vtable slot 71, scripting-table name getMountPosition): the mounts 0, 1, 2 are the shape nodes -7, -8, -1 (Tank: -16, -18, -15)
void Herc::getMountPosition(int mount, Point3F *out)
{
   switch (mount)
   {
   case 2:
      mount = -1;
      break;
   case 0:
      mount = -7;
      break;
   case 1:
      mount = -8;
      break;
   }
   Vehicle::getMountPosition(mount, out);
}
