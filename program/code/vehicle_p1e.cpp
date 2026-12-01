// Reconstruction (part e of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x4792fc: sub_4792fc .. getDisplayName; a copy of the functions of vehicle_p1.cpp, which holds the
// file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include "staticShape_p.h"          // StaticShape (W-060: was a view struct in vehicle_p.h)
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

// 0x4792fc (GUESS name Vehicle::sub_4792fc): tells the object at +0x604 that it is targeted by this vehicle's team and keeps its answer (a vehicle when it has type bit
// 0x200, a static shape for bit 0x20)
void Vehicle::sub_4792fc()
{
   BitSet32 a = unk604->getType();
   if (a & 0x200)
   {
      Vehicle *o = (Vehicle *)unk604;   // type bit 0x200: a Vehicle (TWO-NAMES fix 2026-11-22: retail calls Vehicle::sub_46fca4)
      o->flag20c = 1;
      unk610 = o->sub_46fca4(unk428);
   }
   BitSet32 b = unk604->getType();
   if (b & 0x20)
   {
      StaticShape *o = (StaticShape *)unk604;   // type bit 0x20: a StaticShape (StaticShape::sub_454a78, staticShape_p1e)
      o->flag363 = 1;
      unk610 = (int)o->sub_454a78(unk428);   // returns the name (staticShape_p2.cpp; W-060: the view returned int)
   }
}

// 0x47936c, 0x479370 (retail names Vehicle::writeRecordedControls / readRecordedControls; empty in the Vehicle base: the Tank and Herc classes override them)
void Vehicle::writeRecordedControls()
{
}

void Vehicle::readRecordedControls(StreamIO *stream)
{
}

// 0x479374 (GUESS name Vehicle::getPrimaryRange): the range of the first weapon's projectile of a vehicle with a smoothing definition, else 0
float Vehicle::getPrimaryRange()
{
   if (def->smooth && weapons)
   {
      Weapon *w = weapons->getWeapon(0);
      if (w)
         return w->projData->range;
   }
   return 0.0f;
}

// 0x4793c4 (GUESS name Vehicle::sub_4793c4): a vehicle whose navigator is in maneuver 7 is put at the navigator's pose
void Vehicle::sub_4793c4()
{
   if (nav && nav->getManeuver() == 7)
      placeAtNavigator();
}

// 0x4793e0 (GUESS name tmatHeading): the heading angle of the first matrix row (0 when it points straight up)
float tmatHeading(TMat3F *tm)
{
   Point3F v;
   tm->getRow(0, &v);
   if (v.x != 0 || v.y != 0)
      return m_atan(v.x, v.y);
   return 0.0f;
}

// 0x479450 (GUESS name quatHeading): the heading of a quaternion
float quatHeading(QuatF *q)
{
   RMat3F m;
   q->makeMatrix(&m);
   return tmatHeading((TMat3F *)&m);
}

// 0x479468 (retail name Vehicle::saveToMemory): stores the vehicle into a 0x200-byte memory stream and returns a heap copy (*mem) and its length (*len)
void Vehicle::saveToMemory(char **mem, int *len)
{
   char buf[512];
   *mem = 0;
   *len = 0;
   MemRWStream ms;
   ms.open(512, buf);
   store(ms, 0);
   *len = ms.getPosition();
   if (*len)
   {
      ms.setPosition(0);
      *mem = new char[*len];
      ms.read(*len, *mem);
   }
   ms.close();
}

// 0x47951c (GUESS name Vehicle::getDisplayName): the display name, made up when there is none
const char *Vehicle::getDisplayName()
{
   if (!strB2c)
      setDisplayName(0);
   return strB2c;
}

