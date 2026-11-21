// Reconstruction (part f of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x479640: sub_479640 .. sub_4797e4; a copy of the functions of vehicle_p1.cpp, which holds the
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
int sub_419278(int mask, float a, float b, float c);   // 0x419278 (GUESS 0.1; the stack arguments of a fastcall are pushed left to right, so the order is the reverse of the decompilation)

// 0x479640 (GUESS name Vehicle::sub_479640): starts an animation thread of the shape instance for `id` (played forward or backward) unless one runs for it; the
// server marks the vehicle for a net update
void Vehicle::sub_479640(int id, char forward)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      setMaskBits(0x10000000);
   int i;
   PairA *p;
   for (i = 0, p = list5a0.address(); i < list5a0.size(); i++, p++)
      if (id == p->id)
         return;
   PairA e;
   e.id = id;
   e.p = (SeqThread *)((TS::ShapeInstance *)obj594)->CreateThread();
   ((TS::ShapeInstance::Thread *)e.p)->SetSequence(id, 0.0f, true);
   float dir = forward ? 1.0f : -1.0f;
   e.p->f18 = dir;      // Thread::fTimeScale (private in the Tribes header, set inline in retail)
   list5a0.push_back(e);
}

// 0x479718 (GUESS name Vehicle::sub_479718): ends the thread of `id`
void Vehicle::sub_479718(int id)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      setMaskBits(0x10000000);
   for (int i = 0; i < list5a0.size(); i++)
      if (id == list5a0[i].id)
      {
         ((TS::ShapeInstance *)obj594)->DestroyThread((TS::ShapeInstance::Thread *)list5a0[i].p);
         list5a0.erase(&list5a0[i]);
         return;
      }
}

// 0x4797c4 (GUESS name Vehicle::getWeaponCount)
int Vehicle::getWeaponCount()
{
   return weapons ? weapons->getCount() : 0;
}

// 0x4797e4 (GUESS name Vehicle::sub_4797e4): the type id of the n-th mounted weapon (the mounts without one are skipped), -1 when there is none
int Vehicle::sub_4797e4(int n)
{
   int count = weapons->mounts.size();
   int k = 0;
   for (int i = 0; i < count; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         if (k == n)
            return w->typeId;
         k++;
      }
   }
   return -1;
}

