// Reconstruction (part k of the Vehicle file B, Starsiege-only; retail 1.000 0x47e7a8-0x47efa8: aiChooseManeuver; NOT swapped; all names GUESSES, see vehicle_p.h).
// Evidence (vehai3, 2026-12-02): sources.py found no Tribes relative (Tribes' Vehicle has no AI; the brief's "Tribes relatives" is a false lead). The inputs are the states
//   loadManeuverAI (vehicle_p2a.cpp, exact) binds; the evidence formulas are those of docs/AI_BAYES_NETS.md ("Maneuver evidence", 1.004 0x4804F8), checked here against the
//   retail 1.000 code. Literals (pool 0x47efa8): 10.0f, 0.1L (long double), 1.0f, 0.67f, 3.0f, 0.5f, 0.33f, 6.0f, 0.0f; -1000.0f; cos(0.384).
//   How it decides: every input is a probability written straight into the net's state variables (this vehicle's pilot: skill, aggressiveness; its own ammunition and
//   reactor charge; the time since it was hit; the target's weapons, damage, bearing and number of attackers; whether the target is among those who target this
//   vehicle), the net is evaluated, and the outputs circle, flank, snipe, ram, straffe are compared; straightstop wins only by a strictly higher output and does not raise the bar.
// vehaip2k 2026-12-03 (strict try_func.py): 83.4% -> 99.6% with the shared header as it is, SAME-SHAPE 100% with ONE header change (HEADER REQUEST, vehicle_p.h:527):
//   `int isVehicleType() { BitSet32 a = type; return a.test(0x200); }` instead of the bool form (retail tests the result as an int: setne cl; and ecx,1; test ecx,ecx).
//   What moved it: fwd filled member by member (no Point3F ctor temp); `Navigator *nv` local (the inline's this spill); no named doubles/floats for cos/range (the
//   8-byte temp is shared); cos(0.38397244f) (retail pushes the float 0x3ec49809 widened: 22 degrees, GUESS); rv declared before the rot temporary, rot as RMat3F(eye) in the m_mul call;
//   comparisons written `ai_x > best` (permuter swap_cmp); int result declared after ai_fitLo; unk604 used instead of the local t2 (lea vs mov+add of the +0x48 base adjust).
#include "vehicle_p.h"
#include "Weapon.h"
#include "BayesNet.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>
#include <math.h>
#include <stdlib.h>
namespace hs47afb4 { struct HsRunTimer { Timer t; bool started; HsRunTimer(); void reset(); double getElapsed(); }; }   // helperSet_47afb4.cpp (workaround W-054: the helper copy of Vehicle file B)

WeaponArray *targetWeapons(SimObject *obj);   // 0x4bd058 (as vehicle_p2j.cpp)
float targetHealth(SimObject *obj);           // 0x4bd1e4 (esShapeInstance2_p2.cpp: the damage fraction of a Vehicle)

// 0x47e7a8 (GUESS name Vehicle::aiChooseManeuver, 0.4: the scripting project's name; vehicleOrders.h calls it chooseManeuver): returns 0 without a pilot (+0x9c4),
// else the id of the maneuver with the highest output of the maneuver net (6 circle, 5 flank, 2 snipe, 3 ram, 4 straffe, 1 straight in)
int Vehicle::aiChooseManeuver()
{
   if (obj9c4 == 0)
      return 0;
   // TFYes/TFNo ("taking fire"): 1 - t/10 for the t seconds since the vehicle was hit (the timer at +0x8e8), 0 after 10 s
   float t = ((hs47afb4::HsRunTimer *)&timer8e8)->getElapsed();   // W-054: this file's own copy of the timer helper, defined in helperSet_47afb4.cpp under its namespace (was timer8e8.getElapsed(): unresolved in the relink)
   ai_TFYes = 0;
   if (t < 10.0f)
      ai_TFYes = 1.0f - 0.1L * t;
   ai_TFNo = 1.0f - ai_TFYes;
   // Veteran/Rookie from the pilot's skill, AgrHi/AgrLo from its aggressiveness
   ai_Veteran = obj9c4->skill;
   ai_Rookie = 1.0f - ai_Veteran;
   ai_AgrHi = obj9c4->aggressiveness;
   ai_AgrLo = 1.0f - ai_AgrHi;
   // imArmed/imUnarmed (for the retreat net): ammunition fraction or reactor charge of each own mount, weighted by (mounts in use / mount slots) / slots; not clamped
   ai_imArmed = 0;
   if (weapons)
   {
      float f = (float)weapons->getCount() / weapons->mounts.size();
      for (int i = 0; i < weapons->mounts.size(); i++)
      {
         Weapon *w = weapons->getWeapon(i);
         if (w != 0 && w->data->useAmmo != 0)
            ai_imArmed = (float)w->ammo * f / w->maxAmmo + ai_imArmed;
         else if (w)
            ai_imArmed = w->getChargeFraction() * f + ai_imArmed;
      }
   }
   ai_imUnarmed = 1.0f - ai_imArmed;
   if (unk604)
   {
      Obj604 *target = unk604;
      // armed/unarmed: the same sum over the target's mounts with the integer weight 1 / slots (0 for two or more slots: retail's quirk, kept)
      ai_armed = 0;
      WeaponArray *wa = targetWeapons(target);
      if (wa)
      {
         float n = 1 / wa->mounts.size();
         for (int i = 0; i < wa->mounts.size(); i++)
         {
            Weapon *w = wa->getWeapon(i);
            if (w)
            {
               if (w->data->useAmmo != 0)
                  ai_armed = (float)w->ammo * n / w->maxAmmo + ai_armed;
               else
                  ai_armed = w->getChargeFraction() * n + ai_armed;
            }
         }
      }
      ai_unarmed = 1.0f - ai_armed;
      // DmgHi/DmgMed/DmgLo: piecewise ramps of the target's damage d (breakpoints 0.33, 0.5, 0.67); the 0.33..0.5 branch reads DmgLo's old value (a slip in retail)
      float d = 1.0f - targetHealth(target);
      if (d >= 0.67f)
      {
         ai_DmgHi = (d - 0.67f) * 3.0f * 0.5f + 0.5f;
         ai_DmgMed = (1.0f - ai_DmgHi) * 0.67f;
         ai_DmgLo = 1.0f - ai_DmgMed;
      }
      else if (d <= 0.33f)
      {
         d = 1.0f - d;
         ai_DmgLo = (d - 0.67f) * 3.0f * 0.5f + 0.5f;
         ai_DmgMed = (1.0f - ai_DmgLo) * 0.67f;
         ai_DmgHi = 1.0f - ai_DmgMed;
      }
      else if (d >= 0.5f)
      {
         ai_DmgMed = (0.5f - d) * 6.0f * 0.5f + 0.5f;
         ai_DmgLo = (1.0f - ai_DmgMed) * 0.67f;
         ai_DmgHi = 1.0f - ai_DmgLo;
      }
      else
      {
         ai_DmgMed = (1.0f - (d - 0.5f) * 6.0f) * 0.5f + 0.5f;
         ai_DmgHi = (1.0f - ai_DmgMed) * 0.67f;
         ai_DmgLo = 1.0f - ai_DmgLo;
      }
      // Targetuers1/2/n: one-hot on the zone class (how many attack this vehicle)
      int z = getZoneClass();
      ai_Targetuers1 = (z == 0) ? 1.0f : 0.0f;
      ai_Targetuers2 = (z == 1) ? 1.0f : 0.0f;
      ai_Targetuersn = (z > 1) ? 1.0f : 0.0f;
      // Frontal/Behind: the target's velocity turned by this vehicle's eye rotation, dotted with this vehicle's forward axis (row 1 of its rotation, retail +0xa4), over the velocity's length
      Point3F fwd;
      TMat3F eye;
      getEyeTransform(&eye);
      const RMat3F &my = getRotation();
      fwd.x = my.m[1][0];
      fwd.y = my.m[1][1];
      fwd.z = my.m[1][2];
      Point3F rv;
      m_mul(target->getLinearVelocity(), RMat3F(eye), &rv);
      float dot = m_dot(fwd, rv);
      float len = target->getLinearVelocity().len();
      if (len != 0.0f)
      {
         if (-dot > 0.0f)
         {
            ai_Frontal = -dot / len;
            ai_Behind = 1.0f - ai_Frontal;
         }
         else
         {
            ai_Behind = dot / len;
            ai_Frontal = 1.0f - ai_Behind;
         }
         ai_Detected = ai_Frontal * 0.5f;
      }
   }
   // TrgtYes/TrgtNo: the target is one of those in the list at +0x31c (the vehicles that target this one)
   ai_TrgtYes = 0;
   for (int i = 0; i < list31c.size() && ai_TrgtYes == 0 && unk604; i++)
   {
      if (unk604 && unk604->getId() == list31c[i].id)
         ai_TrgtYes = 1.0f;
   }
   ai_TrgtNo = 1.0f - ai_TrgtYes;
   ai_Detected = ai_TrgtYes * 0.5f + ai_Detected;
   ai_Undetected = 1.0f - ai_Detected;
   netManeuver->evaluateNetwork();
   // fitHi/fitLo are written after the evaluation, so the net sees the previous tick's value
   ai_fitHi = targetHealth(this);
   ai_fitLo = 1.0f - ai_fitHi;
   int result = 1;
   float best = -1.0f;
   if (unk604 && !unk604->isVehicleType())
      ai_ram = -1000.0f;
   if (unk604 && unk604->isVehicleType() && flags5d8.test(0x80))
   {
      Navigator *nv = ((Vehicle *)unk604)->nav;
      if (nv->getManeuver() != 2)
      {
         if (((const Point3F *)((Vehicle *)unk604)->vfunc63())->z < cos(0.38397244f))
            ai_snipe = 3.0f * ai_snipe;
      }
   }
   if (weapons)
   {
      if (weapons->getMaxRange() < aiRangeScale(unk604))
         ai_snipe = -1000.0f;
   }
   if (ai_circle > best)
   {
      best = ai_circle;
      result = 6;
   }
   if (ai_flank > best)
   {
      best = ai_flank;
      result = 5;
   }
   if (ai_snipe > best)
   {
      best = ai_snipe;
      result = 2;
   }
   if (ai_ram > best)
   {
      best = ai_ram;
      result = 3;
   }
   if (ai_straffe > best)
   {
      best = ai_straffe;
      result = 4;
   }
   if (ai_straightstop > best)
      result = 1;
   if (ai_imUnarmed == 1.0f)
      result = 3;
   if (def->smooth)
   {
      result = 2;
      ai_zigzag = 0;
   }
   nav->sub_42d834(ai_zigzag > 0.5f);
   return result;
}
