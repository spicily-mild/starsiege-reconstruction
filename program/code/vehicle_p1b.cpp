// Reconstruction (part b of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x4780c4: unmountComponent; a copy of the functions of vehicle_p1.cpp, which holds the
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

// 0x4780c4 (GUESS name Vehicle::unmountComponent): removes the component of a slot
void Vehicle::unmountComponent(int slot)
{
   if (list718[slot].b)
   {
      CompRec *c = findComponent(list718[slot].b);
      initComponentState(c->typeMask, 0, 0);
      obj234.sub_463164(slot + 0x46);
      list718[slot].b = 0;
      slotCopy[slot] = 0;
      updateComponentMask();
      recalcMass();
   }
}

