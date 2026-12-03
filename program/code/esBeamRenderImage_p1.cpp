// Reconstruction (partial file p1 of esBeamRenderImage.cpp, retail 1.000 0x491504-0x4916c0: ESBeam resetState and pickMode, 444 B).
// File bounds (decided from the brief's evidence, GUESS 0.5): the 1999 file starts at ESBeamRenderImage::render 0x4909f8 (its first vtable user
// and the first function that is not shared: 0x49045c-0x4908ac are helpers of Tank/Flyer/Projectile pack code and of SimCameraWaypoint, called
// from other files) and ends at 0x494248 (the TaggedClass<ESBeam> block 0x494040-0x494248 closes it, then the 8-byte thunk and the
// ESBeamRenderImage type descriptor at 0x494250 belong to the type-descriptor tail; 0x4943d0 starts a next file). See esBeamRenderImage_p.h.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"
#include "projectile_p.h"   // Projectile::findDef 0x4487dc (R40b, 154th)

// 0x491504 (guess name: resetState, 0.3): the constructor's member initialiser
void ESBeam::resetState()
{
   dataId = -1;
   data = 0;
   f9c = -1;
   origin.set(0, 0, 0);
   pac.set(0, 0, 0);
   pb8.set(0, 0, 0);
   second.set(0, 0, 0);
   pd0.set(0, 0, 0);
   notifyObj = 0;
   fe0 = false;
   fe4 = 0;
   fe8 = 0; fec = 0;
   ff0 = 0; curNode = 0; nextNode = 0; nodeCount = 0; f100 = 0;
   f500 = 0; f504 = 0;
   f508 = false;
   f50c = 1.0f;
   lastTime = 0;
   nodes = 0;
   f518 = 0;
   f51c = false;
   f520 = 0;
   f524 = 1.0f;
   f528 = false;
   target = 0;
   added = false; f545 = false; f546 = false;
   type = 0x400000;
   f50a = false;
   netFlags |= 0x100;
}

// R40b (154th): 0x4487dc is Projectile::findDef (projectile_q1.cpp; one name for every caller, was the free stand-in sub_4487dc)

// 0x491660 (guess name: pickMode, 0.2): on the server side, a record with the flag at +0xa4 sets mode 0x103
void ESBeam::pickMode()
{
   if (data == 0)
      data = (BeamData *) Projectile::findDef(dataId);
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      if (data->f_a4)
      {
         f520 = 0x103;
         f51c = true;
         return;
      }
      f51c = false;
   }
}
