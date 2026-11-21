// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49b774-0x49b884: onRemove, onAdd, onDeleteNotify). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>

// 0x49b774 (vtable slot 14; a function start the function list misses, inside 0x49b5ec): the object at +0xb34 goes with the vehicle
void Herc::onRemove()
{
   Vehicle::onRemove();
   if (unkB34)
   {
      manager->deleteObject(unkB34);
      unkB34 = 0;
   }
}

// 0x49b79c (vtable slot 13): the base adds the object; on a client it gets its collision record
bool Herc::onAdd()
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

// 0x49b86c (vtable slot 18): the object in the sound/anim slot at +0xb34 is going away
void Herc::onDeleteNotify(SimObject *obj)
{
   if (obj == unkB34)
      unkB34 = 0;
   Vehicle::onDeleteNotify(obj);
}
