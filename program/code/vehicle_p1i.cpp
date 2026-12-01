// Reconstruction (part i of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x47a090: clearAmmo; a copy of the functions of vehicle_p1.cpp, which holds the
// file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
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

// the vehicle lab compares limits rounded to a tenth (GUESS name; the constants 0.05, 10 and 0.1 are in retail's code segment after each function). Retail
// shows it as a macro: an inline function copies a float argument taken through a call result into a stack temporary, retail's code does not.
#define tenth(x) ((int)(((x) + 0.05f) * 10.0f) * 0.1L)
WeaponData *sub_49839c(int id);            // 0x49839c (GUESS 0.3: the weapon data of a weapon id)
CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)
const char *componentTypeLabel(unsigned mask);   // 0x419278 (compType_p1.cpp; was int sub_419278(int mask, float a, float b, float c): retail reads only eax, the three floats are the stack arguments of Damage::addPart; headers H-003 2026-11-30)

// 0x47a090 (GUESS name Vehicle::clearAmmo): sets the ammunition of every weapon (+0x1a0, +0x1a8) to 0, resets the +0xa04 object and the +0x9c8 object, and on the
// server queues an update
void Vehicle::clearAmmo(int a, int b)
{
   if (weapons)
   {
      for (int i = 0; i < weapons->mounts.size(); i++)
      {
         Weapon *w = weapons->getWeapon(i);
         if (w)
         {
            w->ammo = 0;
            w->charge = 0;   // (was ammo1a8, W-060)
         }
      }
   }
   if (sub0a04.ref.p)
      sub0a04.setLevel(0.0f);
   if (obj9c8.ref)
      obj9c8.sub_54cabc(0.0f);
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_46d208(0x18);
}

