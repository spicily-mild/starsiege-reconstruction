// Reconstruction (part j of the Vehicle file B, Starsiege-only; retail 1.000 0x47dae4-0x47e4f4: aiChooseTarget and aiChooseTargetPart; both functions EXACT (vehaip2j, 2026-12-03; swap line `recon/program/code/vehicle_p2j.cpp 47dae4`, preflight PASS); all names GUESSES, see vehicle_p.h).
// vehaip2j (2026-12-03) findings, all measured: the contacts reference is declared first (kept in a stack slot); `Point3F tf; m.getRow(1,&tf); tf.z=0` (inline row copy) gives retail's copy+zero;
//   a Point3F r(0,0,0) holds the two dot results of aiChooseTargetPart; locals in retail order toBlip, aheadW, eye, ahead; `ahead.set(0,dist,0)`; a named float for the dot product d;
//   `RMat3F(getRotation())` as a temporary argument; `x -= 2.0f` (const-first fsubr); flags750 bit 0x10000000 (byte +0x753); the term-4 lines are nested ifs (a flat && chain reloads unk604/obj9c4).
// Evidence (vehai2, 2026-12-02): sources.py found no Tribes relative (Tribes' Vehicle has no AI). The ten score terms and their constants are those of
//   docs/SCRIPT_FACTS_FROM_RECON.md section 13; literals 0.95 and 0.01 (doubles), 0.35 (double), 1.0f 2.0f 3.0f 1.5f 0.5f 4.0f, 2^-32 (the random fraction).
//   Header changes (layout-neutral, listed in the report): Obj9c4 skill/activateDist/deactivateBuff named (vehicle_p.h), Sensor::Blip x/y/z, dist, score named (sensor.h).
#include "vehicle_p.h"
#include "vehicle_m3.h"
#include "Weapon.h"
#include "BayesNet.h"
#include <m_mul.h>
#include <m_dot.h>
#include <m_point.h>
#include <math.h>
#include <stdlib.h>

WeaponArray *targetWeapons(SimObject *obj);   // 0x4bd058 (esShapeInstance2_p1.cpp declares it int-returning; the value is the WeaponArray of the object or 0)
int zoneClassOf(SimObject *obj);              // 0x4bcff4 (GUESS: how many vehicles already target this object, see term 4)
void sub_4bd0d0(SimObject *o, Point3F *out);  // 0x4bd0d0 (the position of an object)

// 0x47dae4 (GUESS name Vehicle::aiChooseTarget, 0.3): scores every hostile vehicle or turret contact of the sensor and returns the best (see SCRIPT_FACTS section 13);
// the best score is kept at +0x824 (the current target's score between two calls)
Obj604 *Vehicle::aiChooseTarget()
{
   SensorList &l = sensor.contacts;
   if (obj9c4 == 0)
      return 0;
   float best = -1.0f;
   Obj604 *bestObj = 0;
   if (unk604 && unk604->getType().test(0x10000))
   {
      bestObj = unk604;
      best = targetScore;
      if (unk604->getType().test(0x200) && ((Vehicle *)unk604)->isFleeing())
      {
         best = best * 0.95;
         if (best < 0.01)
         {
            best = -1.0f;
            bestObj = 0;
         }
      }
   }
   else
      targetScore = 0;
   for (SensorEntry *e = l.begin(); e != l.end(); e++)
   {
      if (!e->type.test(0x10000) || !e->type.test(0x800200))
         continue;
      if (!isHostile(unk428, e->team))
         continue;
      if (sub_479fbc(e->id))
         continue;
      if (!(e->dist < obj9c4->activateDist))
      {
         if (unk604 && unk604->getId() == e->id)
         {
            if (!(e->dist < obj9c4->activateDist + obj9c4->deactivateBuff))
               continue;
         }
         else
            continue;
      }
      Obj604 *o = (Obj604 *)manager->findObject(e->id);
      if (!o)
         continue;
      if (o->getType().test(0x200) && ((Vehicle *)o)->isFleeing())
         continue;
      e->score = 0;
      // 1. proximity
      e->score = (1.0f - e->dist / obj9c4->activateDist) * 2.0f + e->score;
      // 2. bearing: the sine of the angle between the line to the contact and the point straight ahead of the eye
      Point3F toBlip;
      Point3F aheadW;
      TMat3F eye;
      Point3F ahead;
      getEyeTransform(&eye);
      toBlip = *(Point3F *)&e->x;   // HEADER REQUEST (sensor.h): Blip x,y,z as one Point3F pos; the struct copy matches, the three-float ctor does not (vehaip2j)
      toBlip -= eye.p;
      ahead.set(0, e->dist, 0);
      m_mul(ahead, eye, &aheadW);
      aheadW -= eye.p;
      float d = m_dot(toBlip, aheadW);
      float c = d / (toBlip.len() * aheadW.len());
      float off = m_sqrt(1.0f - c * c) * e->dist;
      e->score = (1.0f - off / (e->dist * 0.35)) + e->score;
      // 3. motion (c + |c|, c = the target's velocity rotated by this vehicle's matrix, dotted with the same matrix's forward row)
      Point3F fwd;
      getTransform().getRow(1, &fwd);
      Point3F rv;
      m_mul(o->getLinearVelocity(), RMat3F(getRotation()), &rv);
      float mc = m_dot(fwd, rv);
      float vl = o->getLinearVelocity().len();
      if (vl != 0.0f)
      {
         e->score = mc / vl + e->score;
         e->score = fabs(mc / vl) + e->score;
      }
      // 4. crowding: 1 - n/2 with n the number of vehicles already targeting it (this one, if it is the current target, not counted)
      if (unk604 && unk604->getId() == e->id)
         e->score = (float)(1 - (zoneClassOf(o) - 1) / 2) + e->score;
      else
         e->score = (float)(1 - zoneClassOf(o) / 2) + e->score;
      // 5. weapons
      WeaponArray *wa = targetWeapons(o);
      if (wa)
      {
         if (wa->getCount() == 0)
            e->score -= 2.0f;
         else
            e->score = (float)(wa->getCount() / wa->mounts.size()) + e->score;
      }
      // 6. +1 when the contact is targeting this vehicle (list31c holds the ids of those that do)
      for (int i = 0; i < list31c.size(); i++)
         if (list31c[i].id == e->id)
            e->score = 1.0f + e->score;
      // 7. line of sight from the object's aim point
      Point3F spot;
      sub_4bd0d0(o, &spot);
      if (canSee(&spot, e->id))
      {
         e->score = 3.0f + e->score;
         e->score = 1.5f * e->score;
      }
      else
         e->score -= 2.0f;
      // 8. noise: the weaker the pilot's skill, the more
      float noise = 1.0f - obj9c4->skill;
      e->score = (float)globalRandom.getInt() * 2.3283064e-10f * noise * 2.0f + e->score;
      // 9. +0.5 for the current target
      if (unk604 && unk604->getId() == e->id && unk604->getType().test(0x10000))
         e->score = e->score + 0.5f;
      // 10. HoldPosition: x4 for the object the Navigator points at
      if (flags750.test(0x10000000) && nav->target78 && ((Obj604 *)nav->target78)->getId() == e->id)
         e->score = e->score * 4.0f;
      if (unk604)
         if (unk604->getId() == e->id && best == targetScore)
            best = 0;
      if (e->score > best)
      {
         best = e->score;
         bestObj = o;
      }
   }
   targetScore = best;
   return bestObj;
}

// 0x47e1ac (GUESS name Vehicle::aiChooseTargetPart, 0.4: the scripting project's name): with a Vehicle as target, sets the target-part net's inputs (Veteran/Rookie
// from the pilot's skill, armed/unarmed from the target's weapon count, Left/Right/Straight from the target's bearing) and picks the part to shoot at
void Vehicle::aiChooseTargetPart()
{
   if (netTargetPart == 0)
      return;
   SimMovement *t = dynamic_cast<SimMovement *>((SimObject *)unk604);
   if (t == 0)
      return;
   ai_Veteran = obj9c4->skill;
   ai_Rookie = 1.0f - ai_Veteran;
   WeaponArray *wa = targetWeapons(t);
   if (wa)
      ai_armed = (float)wa->getCount() / wa->mounts.size();
   else
      ai_armed = 0;
   ai_unarmed = 1.0f - ai_armed;
   // d: the unit ground-plane direction from this vehicle to the target; n: its normal turned to the side this vehicle's forward axis points to
   Point3F d = t->getTransform().p;
   d -= getTransform().p;
   d.z = 0;
   d.normalize();
   Point3F n(d.y, -d.x, 0);
   // the target's ground-plane forward axis (unit) and this vehicle's (not normalised)
   const TMat3F &tm = t->getTransform();
   Point3F tf;
   tm.getRow(1, &tf);
   tf.z = 0;
   tf.normalize();
   Point3F mf;
   getTransform().getRow(1, &mf);
   mf.z = 0;
   if (m_dot(mf, n) < 0.0f)
      n *= -1.0f;
   Point3F r(0, 0, 0);
   r.y = m_dot(d, tf);
   r.x = m_dot(n, tf);
   ai_Straight = fabs(r.y);
   if (r.x < 0.0f)
   {
      ai_Left = 0;
      ai_Right = -r.x;
   }
   else
   {
      ai_Right = 0;
      ai_Left = r.x;
   }
   netTargetPart->evaluateNetwork();
   float body = ai_targetBody;
   targetPart = 2;
   if (ai_targetWeapon > body)
      targetPart = 3;
   else if (ai_targetLeftBody > body)
      targetPart = 0;
   else if (ai_targetRightBody > body)
      targetPart = 1;
   else if (ai_targetRandom > body)
      targetPart = 4;
}
