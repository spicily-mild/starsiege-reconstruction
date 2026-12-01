// Reconstruction (part c of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x47826c: sub_47826c; a copy of the functions of vehicle_p1.cpp, which holds the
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

// 0x47826c (GUESS 0.2): unmounts the mounted components whose damage-system record (twelve of them, from 0x46) is spent: not destroyed-bit flags 0x34, flag byte +0x20 set
void Vehicle::sub_47826c()
{
   for (int i = 0; i < 12; i++)
   {
      unsigned char *r = obj234.getPart(i + 0x46);
      if (r && r[0x20] && !(r[0] & 0x34))
         unmountComponent(i);
   }
}

