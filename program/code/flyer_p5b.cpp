// Reconstruction (partial file of the middle of the Flyer sources, Starsiege-only; retail 1.000 0x43ae28-0x43b080: slot 59, slot 71, sub_43aff8,
// sub_43b020, slot 53 addForce, then the 2.5f literal). Twin of the Tank partial file tank_p2f.cpp (retail 0x43296c-0x432ae0, same order):
// the bodies are copied from it and adapted (Flyer's slot 59 clears 13 table entries and uses 0x32/0x24 instead of 0xd/0x23). All names are
// GUESSES (see flyer_p.h and tank_p.h).
#include "flyer_p.h"
#include <string.h>

// retail 0x71e4b4 (startup anchor INIT 20, the static of the Flyer file that starts at 0x43b080; GUESS name 0.2, twin of tankDamageLists 0x71e494)
extern Vector<int> flyerDamageLists;

// 0x43ae28 (vtable slot 59, GUESS 0.3; twin of Tank 0x43296c): build the damage lookup of the vehicle, clear 13 of its entries, and fill the
// global list once with one entry per slot
void Flyer::vfunc59()
{
   buildDamageLookup(0x24, 0x32, true);
   unk67c[0x2a - unk660] = 0;
   unk67c[0x2c - unk660] = 0;
   unk67c[0x2b - unk660] = 0;
   unk67c[0x2d - unk660] = 0;
   unk67c[0x26 - unk660] = 0;
   unk67c[0x28 - unk660] = 0;
   unk67c[0x27 - unk660] = 0;
   unk67c[0x29 - unk660] = 0;
   unk67c[0x2e - unk660] = 0;
   unk67c[0x30 - unk660] = 0;
   unk67c[0x2f - unk660] = 0;
   unk67c[0x31 - unk660] = 0;
   unk67c[0x32 - unk660] = 0;
   unk668 = &flyerDamageLists;
   if (flyerDamageLists.empty())
   {
      for (int i = 0; i < unk664; i++)
      {
         int z = 0;
         flyerDamageLists.push_back(z);
      }
   }
}

// 0x43afd0 (vtable slot 71, getMountPosition; twin of Tank 0x432a30): the weapon mounts 0, 1, 2 are the shape nodes -39, -41, -38
void Flyer::getMountPosition(int mount, Point3F *out)
{
   switch (mount)
   {
   case 2:
      mount = -38;
      break;
   case 0:
      mount = -39;
      break;
   case 1:
      mount = -41;
      break;
   }
   Vehicle::getMountPosition(mount, out);
}

// 0x43aff8 (GUESS 0.1; nothing calls it): hand out the vehicle transform, lifted by the definition's height
bool Flyer::sub_43aff8(SimImageTransformQuery *q)
{
   q->transform = xform;
   q->transform.p.z += def->pos48.z;
   return true;
}

// 0x43b020 (processQuery case 0x495)
bool Flyer::sub_43b020(SimQuery *q)
{
   sub_46cd58(q);
   return true;
}

// 0x43b028 (SimMovement vtable slot 53, addForce): forces of kind 1 are strengthened by 2.5
bool Flyer::addForce(int ftype, const Point3F &vector, bool ignoreMass)
{
   Point3F v = vector;
   if (ftype == 1)
   {
      v.x = 2.5f * v.x;
      v.y = 2.5f * v.y;
      v.z = 2.5f * v.z;
   }
   return SimMovement::addForce(ftype, v, ignoreMass);
}
