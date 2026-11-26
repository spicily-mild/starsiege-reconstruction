// Reconstruction (partial file p5 of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 0x50c7dc-0x50c8bc: read, inspectRead). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.
#include "hudBase_p.h"
#include <string.h>
#include <stdio.h>
#include "editor.strings.h"

namespace SimGui
{

// 0x50c7dc (slot 0)
Persistent::Base::Error HudBaseCtrl::read(StreamIO &sio, int a, int b)
{
   sio.read(&hudInt1e4);
   sio.read(&hudFlag1c8);
   return Parent::read(sio, a, b);
}

// 0x50c850 (slot 11): ids 400046 (meter index, 0..0x11) and 400047 (the draggable flag); GUESS names
void HudBaseCtrl::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(400046, hudInt1e4);
   insp->read(400047, hudFlag1c8);
   if (hudInt1e4 >= 0x12)
      hudInt1e4 = 0;
}

}
