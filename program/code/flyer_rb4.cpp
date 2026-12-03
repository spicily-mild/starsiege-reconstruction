// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x437f0c-0x4381b4 part: initialize slot 67, onAdd slot 13). Names are GUESSES (see flyer_rb.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "code/flyer_rb.h"
#include "simCameraOrbit.h"      // CamAxis

extern void vehicleBaseInit(Vehicle *v);                    // 0x468078 (as tank_p1.cpp)
extern void __cdecl vehicleEvent(Vehicle *v, int kind, const char *a, const char *b);   // 0x47868c
extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0
extern void vehicleServerInit(Vehicle *v);                  // 0x46cdc0

// 0x437f0c (twin of Tank::initialize 0x42f884): the two extra control axes are set up, then the base state is reset
void Flyer::initialize()
{
   type = 0x2030200;
   vehicleBaseInit(this);
   if (axisE)
   {
      ((CamAxis *) axisE)->sub_483a8c(false, 1.0f, 1.0f);
      ((CamAxis *) axisE)->sub_483bd0(true, 2.0f, 0, 0);
      ((CamAxis *) axisE)->sub_483c9c(true, 2.0f, 0, 0);
      ((CamAxis *) axisE)->sub_483b04(true, 8.0f, 0, 0);
   }
   if (axisF)
   {
      ((CamAxis *) axisF)->sub_483a8c(false, 1.0f, 1.0f);
      ((CamAxis *) axisF)->sub_483bd0(true, 2.0f, 0, 0);
      ((CamAxis *) axisF)->sub_483c9c(true, 2.0f, 0, 0);
      ((CamAxis *) axisF)->sub_483b04(true, 8.0f, 0, 0);
   }
   initShapeNodes();
   resetControls();
   sub_43aba8();
   lastStep = manager->getCurrentTime();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (unk42c != -1)
         vehicleServerInit(this);
      sub_4404ac();
      vehicleEvent(this, 2, (const char *) &scr33c, idString);
      vehicleEvent(this, 2, (const char *) &scr344, idString);
   }
   else if (isFlagged())
   {
      SimObject *cam = manager->findObject("orbitCamera");
      if (cam)
         vehicleAttachCamera(cam, this);
   }
   ready = true;
}

// 0x438098 (twin of Tank::onAdd; a client makes the collision image, and a vehicle whose control type is not 0x800 gets two more control axes)
bool Flyer::onAdd()
{
   if (!Vehicle::onAdd())
      return false;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && image == 0)
   {
      image = new HercImage;
      image->xform.identity();
      image->unk234 = 0;
   }
   if (controlType != 0x800)
   {
      axisE = (Axis *) new CamAxis;
      axisF = (Axis *) new CamAxis;
   }
   if (vehicleId > 0)
      setVehicleType(vehicleId);
   return true;
}
