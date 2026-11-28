// Reconstruction (partial file p10 of esBeamRenderImage.cpp, retail 1.000 0x491394: a 20 B setter of a small helper object). Pass 3 (beam3, 2026-11-27e).
// File bounds: see esBeamRenderImage.cpp. Names are GUESSES (0.2): the object has an int at +4 and a float at +8; the function stores 1.0 when the int is 1, else 0.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

void BeamSwitch::update(TS::Camera *)
{
   switch (kind) {
      default: value = 0.0f; break;
      case 1: value = 1.0f; break;
   }
}
