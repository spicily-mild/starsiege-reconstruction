// Reconstruction (part k of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x479898: liveComponent; a copy of the functions of vehicle_p1.cpp, which holds the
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

// 0x479898 (GUESS name Vehicle::liveComponent): the id of the n-th of those components, -1 when there is none
int Vehicle::liveComponent(int n)
{
   int k = 0;
   for (int i = 0; i < list718.size(); i++)
   {
      int comp = list718[i].b;
      if (comp)
         if (obj234.getHealthFraction(i + 0x46) > 0)
         {
            if (k == n)
               return comp;
            k++;
         }
   }
   return -1;
}

