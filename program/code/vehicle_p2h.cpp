// Reconstruction (draft of the head of the Vehicle file B, Starsiege-only; retail 1.000 0x47ae00-0x47c498, 7 functions after the helper set; all names are GUESSES, see vehicle_p.h).
// Swapped parts of it: vehicle_p2ha.cpp (setPilotId, loadAIData: 0x47b0a8-0x47b56c) and vehicle_p2hb.cpp (aiUpdateAim: 0x47bd10-0x47c498).
// NOT swapped: aiTick 0x47b56c (functional: -S identical after normalisation; the only raw difference is the register order of the inline SimEvent constructor,
//   retail zeroes with edx/ecx, ours starts with eax; tried: field assignments vs constructor, event declared first/later, local copy of unk604) and
//   aiAcquireNearby 0x47ba48 (DIFF 90%: retail keeps `r` of the inline side lookup in memory and hoists &o->type into ecx, copies `this` into ebp and the id into
//   a stack temporary for the inline pushAttack; tried 8 spellings of the BitSet32 tests, named locals, early returns and the cpp_permuter (3 rounds: -S 96.4%)).
// Bounds and evidence (veh3, 2026-11-21): file B of the three Vehicle files starts at 0x47ae00 (the previous file ends with the type descriptors 0x47a3d8-0x47ad84, the static
//   constructor/destructor pair at 0x47ad24/0x47ad84 and the four 4-byte inline virtuals 0x47ada0-0x47adb8 (slots 59, 61, 62, 64..66 and 69 of the vtable 0x6c62ec)). Its first
//   0x2a8 bytes are the copy of the helper set (inline destructors/getters of small classes: 0x47ae00 and 0x47ae1c release two Resource members and delete when the flag
//   is set, 0x47af20 is the destructor of a SimMarker-derived object (vtable 0x6c642c, SimCollisionImage at +0x140), 0x47af78 returns 1000000, 0x47afb4.. read floats through
//   pointers, 0x47b080/0x47b08c are RunTimer::reset/getElapsed): not written, the delinker keeps them from retail (as for Tank/Herc). Then setPilotId 0x47b0a8, loadAIData,
//   aiTick, aiAcquireNearby, aiUpdateAim, and the veh2 part vehicle_p2a.cpp from 0x47c498 (aiFire ..). The only data of the head is the unreferenced `.dtb .dtf .sae` literal.
// vehai run 4 (lead, 2026-12-02): aiAcquireNearby two more rounds (12 spellings: getSide through SimObject-style getType() temporaries, `(a = type) & N`,
//   BitSet32(type) & N, (unsigned)type & N, isHostile(unk428, side) without the named locals, a named id for pushAttack; harness and variants
//   recon/notes/permuter/vehai4/): none moves -S from 95.9% (strict 73.2% today: the 4-byte stack temporary that retail gives the pushAttack
//   argument shifts every slot; it read 90.7% before the H-023..H-026 header runs). Retail's side lookup reads `type` through `lea ecx,[esi+0x48]`
//   hoisted once, `mov eax,ecx / mov edx,[eax] / test dh,2` and stores the copy AFTER the test; no spelling gives that. At its stop rule.
//
// FILE B IN RETAIL ADDRESS ORDER (where each function lives; [in] = in the relink, [draft] = written, not swapped, figure = strict try_func):
//   0x47ae00-0x47afb4  four inline members of other classes (two deleting destructors, a type descriptor (data), `return 1000000`) never written
//   0x47afb4-0x47b0a8  helper set                      helperSet_47afb4.cpp   [in]
//   0x47b0a8 setPilotId, 0x47b0bc loadAIData           vehicle_p2ha.cpp       [in]
//   0x47b56c aiTick                                     vehicle_p2h.cpp        [draft] functional (C117)
//   0x47ba48 aiAcquireNearby                            vehicle_p2h.cpp        [draft] 73.2%, -S 95.9%, stop rule
//   0x47bd10 aiUpdateAim (and its helpers)              vehicle_p2hb.cpp       [in]
//   0x47c498 aiFire, aiSetRange, aiSetReady, aiSpreadFire, nextSameType, loadFireAI, loadTargetPartAI, loadManeuverAI, loadRetreatAI
//                                                       vehicle_p2a.cpp        [in]
//   0x47d2c8 aiSetMountInputs                           vehicle_p2i.cpp        [draft] 91.1%, stop rule
//   0x47d8cc aiRangeScale                               vehicle_p2i.cpp        [draft] 58.7% (the older copy in vehicle_p2z.cpp is superseded)
//   0x47d93c aiUpdateTarget                             vehicle_p2z.cpp        [draft] -S 97.0%, stop rule
//   0x47dae4 aiChooseTarget, 0x47e1ac aiChooseTargetPart vehicle_p2j.cpp       [draft] 68.9%, 60.9% (reading run)
//   0x47e534 wrapAngle, 0x47e588 setAimFromVector       vehicle_p2c.cpp        [in]
//   0x47e648 canSee                                     vehicle_p2z.cpp        [draft] functional (98.5%, one cmp's operand order; run 4: 6 more spellings)
//   0x47e744 aiUpdateVisible                            vehicle_p2d.cpp        [in]
//   0x47e7a8 aiChooseManeuver                           vehicle_p2k.cpp        [draft] 83.4% (reading run)
//   0x47efd4 aiEvaluateRetreat, 0x47efe8 aiOutOfAmmo    vehicle_p2e.cpp        [in]
//   0x47f0c4-0x47f110  type descriptor of Vehicle::OrderRetreat (data; blockers.csv)
//   0x47f110 helper set                                 helperSet_47f110.cpp   [in]

#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_p.h"
#include "SaveGame.h"
#include "simVolume.h"
#include <m_mul.h>
#include <m_dot.h>
#include <string.h>
#include <stdlib.h>

// 0x47b0a8 (GUESS name Vehicle::setPilotId): stores the pilot id and loads the AI data when the vehicle is already in a manager
void Vehicle::setPilotId(int id)
{
   unk9bc = id;
   if (manager)
      loadAIData();
}

// 0x47b0bc (retail name Vehicle::loadAIData): finds the pilot record by id (ids 1..15 in the table, others in the global list; the volume named in
// the record is opened once), sets the reaction timers with random jitter and loads the four AI nets
Obj9c4 *Vehicle::loadAIData()
{
   if (unk9bc == -1 || unk9b8)
      obj9c4 = 0;
   else if (unk9bc != 0 && unk9bc < 16)
   {
      obj9c4 = (Obj9c4 *) gSaveGame.findPilot(unk9bc);   // was pilotTable.find (stand-in; as vehicle_p2ha.cpp)
      if (obj9c4->volName)
      {
         obj9c4->vol = new SimVolume;
         manager->addObject(obj9c4->vol);
         obj9c4->vol->open(obj9c4->volName);
      }
   }
   else
   {
      Vector<PilotRef> *list = &pilotList;
      for (int i = 0; i < list->size(); i++)
      {
         Obj9c4 *p = (*list)[i].pilot;
         if (p->id == unk9bc)
         {
            obj9c4 = p;
            break;
         }
      }
   }
   Obj9c4 *pilot = obj9c4;
   if (pilot)
   {
      aiTimer[0].set(globalRandom.getFloat(0.9f, 1.1f) * pilot->f104, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[1].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f108, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[2].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f10c, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[3].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f110, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[4].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f114, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[5].set(0.3f, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[6].set(globalRandom.getFloat(0.9f, 1.1f) * 15.0f, true, globalRandom.getFloat(0.0f, 1.0f));
      loadFireAI(def->fireNet);
      loadTargetPartAI(def->targetPartNet);
      loadManeuverAI(def->maneuverNet);
      loadRetreatAI(def->retreatNet);
      if (weapons)
         weapons->updateEffects(obj9c4->f0f4);
   }
   return obj9c4;
}

// 186th round: strict DIFF 98.3%; C137-style block-local pointers (unk604, flags5d8, aiTimer, event order) 94.7-98.0%, none moved it; stop rule.
// 0x47b56c (GUESS name Vehicle::aiTick): the per-step AI of a server-side AI vehicle (called from Tank/Herc::tick with the step time): a target that is not a
// player is dropped, the reaction timers run, and every elapsed one calls its AI step; plus the voice lines when there is (not) a target for a while
void Vehicle::aiTick(float dt)
{
   if (unk6b4810 != 0.0f)
   if (flags5d8.test(1))
   if (obj9c4)
   if (mode == 0)
   if (missionStarted)
   if (!unk6c5b04)
   if (!flags750.test(0x80000000))
   {
      if (unk604 && !unk604->getType().test(0x10000))
      {
         flags5d8.clear(0x80);
         IssueOrderEvent ev;
         ev.playSound = true;
         ev.order = ORD_Attack;
         ev.targetId = 0;
         ev.param = 0;
         ev.speed = 0;
         processEvent(&ev);
      }
      aiTimer[0].update(dt);
      aiTimer[1].update(dt);
      aiTimer[2].update(dt);
      aiTimer[3].update(dt);
      aiTimer[6].update(dt);
      if (aiTimer[5].update(dt))
         aiAcquireNearby();
      if (timer8e8.getElapsed() < 10.0f)
      {
         nav->sub_42d834(true);
         if (flags714 & 0x100000)
         {
            if (sub0a04.getTargetF() != 0.0f && sub0a04.f20 / sub0a04.getTargetF() < 0.1)
            {
               part0ac0.sub_40e204(&sub0a04.f20, this, sub0a04.getTargetF(), SimGame::get()->getManager(SimGame::SERVER) == manager);
               sub0a04.f3c = 1;
            }
         }
      }
      else
         nav->sub_42d834(ai_zigzag > 0.5f);
      sensor.sub_54d938(this, 0, getTransform().p, dt);
      if (flags5d8.test(0x20))
      {
         if (aiTimer[0])
            aiUpdateTarget();
      }
      if (unk604 && flags5d8.test(0x10))
      {
         if (aiTimer[3])
            aiUpdateVisible();
         if (aiTimer[1])
         {
            aiChooseTargetPart();
            aiUpdateAim();
         }
         if (aiTimer[2])
            aiFire();
         if (aiTimer[6])
            aiUpdateManeuver();
      }
      if (timer94c.getElapsed() > f96c && unk604 == 0 && timer8e8.getElapsed() > 60.0f)
      {
         if (unk6c5b12)
            playOrderSound(0x25, 4, 0.6f, 0, 0);
         timer94c.reset();
      }
      if (timer94c.getElapsed() > f970 && unk604)
      {
         if (unk6c5b12)
         {
            if (!playOrderSound(0x16, 4, 0.6f, 0, 0))
               if (!playOrderSound(0x2b, 1, 0.6f, 0, 0))
                  if (!playOrderSound(0x12, 2, 0.6f, 0, 0))
                     playOrderSound(6, 2, 0.6f, 0, 0);
         }
         timer94c.reset();
      }
      if (unk604 == 0 && orders.size() != 0 && orders.last()->type == ORD_Attack)
         popOrder();
   }
}

// inline in retail (GUESS name): the side bits `b` are hostile to the side `a` (neither may be 0)
inline bool isHostile(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// 0x47ba48 (GUESS name Vehicle::aiAcquireNearby): a vehicle without a target (and not holding fire) looks at the objects within 40 units; the first hostile
// one that is not ignored becomes an attack order (announced to the scripts), and the sound 0x16 is played
void Vehicle::aiAcquireNearby()
{
   if (unk604 == 0 && !flags750.test(0x10000000))
   {
      SimContainerQuery query;
      query.id = 0;
      query.type = -1;
      query.mask = 0x21400100;
      query.detail = 0;
      query.box.fMin = getTransform().p;
      Point3F d(40.0f, 40.0f, 40.0f);
      query.box.fMin -= d;
      query.box.fMax = getTransform().p;
      query.box.fMax += d;
      SimContainerList list;
      ((SimContainer *)manager->findObject(7))->findIntersections(query, &list);
      for (SimContainer **it = list.begin(); it != list.end(); it++)
      {
         Obj604 *o = (Obj604 *)manager->findObject(((Vehicle *)*it)->id21c);
         if (o && o != (Obj604 *)this)
         {
            char otherSide = o->getSide();
            char mySide = unk428;
            if (isHostile(mySide, otherSide) && unk604 == 0 && !sub_479fbc(o->getId()) && !flags750.test(0x10000000) && !aiOutOfAmmo())
            {
               pushAttack(o->getId());
               char buf[8];
               itoa(o->getId(), buf, 10);
               executeVehicleScript(this, 3, scriptA, idString, buf);
               timer8e8.reset();
               playOrderSound(0x16, 4, 0.6f, 0, 0);
               break;
            }
         }
      }
   }
}

// 0x47bd10 (GUESS name Vehicle::aiUpdateAim): every mount's weapon looks for an aim point on the target; the mean of the found points (or the target's position) is
// turned into the vehicle's local frame (relative to the aim node), normalised, and the resulting direction (as Euler angles) goes to the aim vector (slots 70 and 69)
void Vehicle::aiUpdateAim()
{
   aimCenter.set(0, 0, 0);
   int count = 0;
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         MountAI *m = &mountAI[i];
         m->hasAim = w->sub_499204(this, unk604, &m->target, 0, targetPart);
         if (m->hasAim)
         {
            aimCenter += m->target;
            count++;
         }
         else if (def->smooth)
         {
            SimMessageEvent *ev = new SimMessageEvent;
            ev->message = 0x13;
            ev->address.set(this);
            manager->postCurrentEvent(ev);
         }
      }
   }
   if (count != 0)
      aimCenter /= (float)count;
   else
      aimCenter = unk604->getTransform().p;
   Point3F c2;
   Point3F rel;
   Point3F c1;
   if (getType() & 0x200000)
   {
      Point3F rel0;
      m_mul(aimCenter, getInvTransform(), &rel0);
      TMat3F node = obj594->xformAt(nodeIndex);
      node.inverse();
      m_mul(rel0, node, &rel);
   }
   else
   {
      m_mul(aimCenter, getInvTransform(), &rel);
      rel -= obj594->xformAt(nodeIndex).p;
   }
   rel.normalize();
   m_cross(Point3F(1, 0, 0), rel, &c1);
   c1.normalize();
   m_cross(rel, c1, &c2);
   RMat3F rm;
   rm.flags = -1;
   rm.setRow(0, c2);
   rm.setRow(1, rel);
   rm.setRow(2, c1);
   EulerF e;
   rm.angles(&e);
   setAimFromVector((Point3F *)&e);
   updateAimVector();
   setMaskBits(0x20);
}
