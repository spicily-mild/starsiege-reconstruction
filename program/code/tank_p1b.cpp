// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42fbb4-0x42fce8: setPowered, onAdd, onDeleteNotify, onRemove). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x42fbb4 (vtable slot 57, retail name Tank::setPowered)
void Tank::setPowered(bool on)
{
   Vehicle::setPowered(on);
   if (manager)
   {
      if (manager != SimGame::get()->getManager(SimGame::SERVER))
      {
         if (on)
            soundStart();
         else
            soundStop();
      }
   }
}

// 0x42fbfc (vtable slot 13): the base adds the object; on a client it gets its collision record
bool Tank::onAdd()
{
   if (!Vehicle::onAdd())
      return false;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && image == 0)
   {
      image = new HercImage;
      image->xform.identity();
      image->unk234 = 0;
   }
   if (vehicleId > 0)
      setVehicleType(vehicleId);
   return true;
}

// 0x42fccc (vtable slot 18)
void Tank::onDeleteNotify(SimObject *obj)
{
   Vehicle::onDeleteNotify(obj);
}

// 0x42fcd4 (vtable slot 14)
void Tank::onRemove()
{
   Vehicle::onRemove();
   soundStop();
}
