// Reconstruction (retail 1.000), Starsiege-only: the inspect and net block of the Vehicle file A, 0x46d6c4-0x46eed0 (vehw15, 2026-12-05). All names GUESSES.
// Bounds: file A (0x4679ec ~Vehicle .. 0x4701c4) has no boundary inside 0x46d6c4-0x46f0ac (veh8 report); this file holds the three functions before getUpdatePriority 0x46eed0.
#include "vehicle_w15_p.h"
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
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x46d6c4 (vtable slot 11): the inspector changed the vehicle: skin, pilot, weapons, team, name and the component of every slot
void Vehicle::inspectRead(Inspect *insp)
{
   char name[Inspect::MAX_STRING_LEN + 1];
   Point3F unusedA;
   Point3F unusedPos(0, 0, 0);
   char skin[256];
   obj594->getSkinName(skin);
   if (skin[0])
   {
      insp->read(0x61ab5, name);
      obj594->setSkinPattern((const char *)&def->field14);
      SimManager *mgr = manager;
      ResHolder *rh = (ResHolder *)mgr->findObject(2);
      obj594->loadSkin(name, *(rh ? rh->rm : 0));
      delete [] (char *)name59c;
      if (name[0])
         name59c = strnew(name);
   }
   Bool powered;
   Int32 pilot;
   insp->readIStringPairList(0x1fd11, pilot);
   setPilotId(pilot);
   if (!def->noSim)
   {
      weapons->inspectRead(insp);
      setMaskBits(0x80);
   }
   insp->read(0x61ab8, powered);
   flags5d8.set(0x40, powered);
   setPowered(powered);
   insp->readDivider();
   unk428 = sub_419748(insp);
   char nm[Inspect::MAX_STRING_LEN + 1];
   insp->read(0xf6951, nm);
   delete [] name338;
   name338 = strnew(nm);
   insp->readDivider();
   char dummy[Inspect::MAX_STRING_LEN + 1];
   insp->read(0x61b0d, dummy);
   insp->read(0x61b0c, dummy);
   insp->read(0x61b0e, dummy);
   int i;
   int n;
   VectorPtr<MountableDefinition *> &defs = componentDefs;
   int *counts;
   unsigned short *sp;
   for (i = 0, sp = (unsigned short *)slotCopy, counts = componentInspectCounts; i < list718.size(); i++, sp++, counts++)
   {
      n = *counts;
      Int32 val;
      insp->read(0x61af9 + i, val, n, (Inspect::IStringValPair *)0);
      int cur;
      int s = *sp;
      if (s == 0)
         cur = -1;
      else
         cur = findComponent(s)->longNameTag;
      if (val != cur)
      {
         if (val == -1)
            mountComponent(i, 0);
         else
            for (int j = 0; j < defs.size(); j++)
               if (val == defs[j]->longNameTag)
               {
                  mountComponent(i, defs[j]->id);
                  break;
               }
      }
   }
}

// 0x46dad4 (vtable slot 12): the skin name, the pilot list, weapons, team, name, the mass / turn / weapon-mass readouts and the component list of every slot
void Vehicle::inspectWrite(Inspect *insp)
{
   char skin[256];
   obj594->getSkinName(skin);
   if (skin[0])
   {
      insp->write(0x61ab5, skin);
   }
   if (controlType == 0x800)
   {
      int n = 0;
      Vector<PilotRef> &pl = pilotList;
      Inspect::IStringValPair *list = new Inspect::IStringValPair[pl.size() + 1];
      list[n].string = SimTagDictionary::getString(manager, 0x1fc21);
      list[n].val = -1;
      n++;
      Inspect::IStringValPair *q = &list[n];
      for (int i = 0; i < pl.size(); i++)
      {
         Obj9c4 *p = pl[i].pilot;
         if (p->name)
            q->string = p->name;
         else
            q->string = (const char *)pl[i].a;
         q->val = p->id;
         n++;
         q++;
      }
      insp->writeIStringPairList(0x1fd11, unk9bc, n, list);
      delete [] list;
   }
   if (!def->noSim)
      weapons->inspectWrite(insp);
   Bool powered = flags5d8.test(0x40);
   insp->write(0x61ab8, powered);
   insp->writeDivider();
   sub_4196e4(insp, unk428);
   insp->write(0xf6951, name338);
   insp->writeDivider();
   char buf[256];
   sprintf(buf, "%5.2f  /  %5.2f %s", mass414, findVehicleDefinition(vehicleId)->massLimit5c,
           findVehicleDefinition(vehicleId)->massLimit5c < mass414 ? "<-- TOO MUCH MASS!" : "");
   insp->write(0x61b0d, buf);
   sprintf(buf, "%5.2f  /  %5.2f", engineTurn(obj374) > def->turn7c ? def->turn7c : engineTurn(obj374), def->turn7c);
   insp->write(0x61b0c, buf);
   sprintf(buf, "%5.2f  /  %5.2f", weaponMass(), obj9c8.ref ? ((FloatTarget *)obj9c8.ref)->f0b4 : 0.0f);
   insp->write(0x61b0e, buf);
   int *counts;
   short *sp;
   int i;
   for (i = 0, sp = slotCopy, counts = componentInspectCounts; i < list718.size(); i++, sp++, counts++)
   {
      int cur;
      if (*sp == 0)
         cur = -1;
      else
         cur = findComponent(*sp)->longNameTag;
      bool found = false;
      VectorPtr<MountableDefinition *> &defs = componentDefs;
      Inspect::SimTagValPair *pairs = new Inspect::SimTagValPair[defs.size()];
      pairs[0].tag = 0x1fc21;
      pairs[0].val = -1;
      int n = 1;
      Inspect::SimTagValPair *q = &pairs[1];
      for (int j = 0; j < defs.size(); j++)
      {
         MountableDefinition *d = defs[j];
         SlotDef *sd = list718[i].slot;
         if ((sd->mask & d->type) && d->mountSize <= sd->maxSize)
         {
            int tag = d->longNameTag;
            if (tag == cur)
               found = true;
            q->tag = tag;
            q->val = tag;
            n++;
            q++;
         }
      }
      if (!found && cur != -1)
      {
         pairs[n].tag = cur;
         pairs[n].val = cur;
         n++;
      }
      *counts = n;
      insp->write(0x61af9 + i, cur, n, pairs);
      delete [] pairs;
   }
}
