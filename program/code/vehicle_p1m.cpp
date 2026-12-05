// Reconstruction (part m of the Vehicle file A tail, Starsiege-only; retail 1.000 0x4798f4-0x4799f8: aiArtilleryFired, aiArtilleryFire; a copy of the functions of
// vehicle_p1.cpp, which holds the file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simPreLoadManager.h"

// 0x4798f4 (GUESS name Vehicle::aiArtilleryFired): tells the scripts that the vehicle's target (as object id) fired artillery: "ArtilleryFired" with the target and the shell
void Vehicle::aiArtilleryFired(int shell)
{
   char a[32];
   char b[32];
   itoa(unk604->getId(), a, 10);
   itoa(shell, b, 10);
   executeVehicleScript(this, 5, &scr36c, idString, "ArtilleryFired", a, b);
}

// 0x479954 (retail name Vehicle::aiArtilleryFire in the header, send_ArtilleryOutOfAmmo in the tables): true when the "ArtilleryOutOfAmmo" event was or is now sent: sent
// once, when no weapon that uses ammunition has any left
bool Vehicle::aiArtilleryFire()
{
   if (outOfAmmoSent)
      return true;
   bool empty = true;
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w && w->data->useAmmo && w->ammo > 0)
      {
         empty = false;
         break;
      }
   }
   if (empty)
   {
      outOfAmmoSent = 1;
      executeVehicleScript(this, 3, &scr36c, idString, "ArtilleryOutOfAmmo");
      return true;
   }
   return false;
}
