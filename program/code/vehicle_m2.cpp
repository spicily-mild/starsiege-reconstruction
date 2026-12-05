// Reconstruction (draft of the part of the Vehicle file A between 0x4701c4 and 0x4728fc, Starsiege-only; retail 1.000 0x4701c4-0x4728fc; matcher veh7, 2026-11-21). All names are
// GUESSES (see vehicle_p.h, vehicle_m.h and vehicle_m2.h). Reconstruction, not recovered source. Swapped parts (copies of the exact functions): vehicle_m2a (0x47170c), m2b (0x471ee4),
// m2c (0x4721e4), m2d (0x471390). Full report: recon/notes/reports/veh7_2026-11-21.md.
//
// Bounds. The range holds no file boundary: no static ctor/dtor pair, no block of type descriptors, no helper-set copy, no Vector template group of its own; every function uses Vehicle
// members or is called only from Vehicle functions (0x4688fc, the node of a part, has 7 callers in the file). The type descriptors the dynamic_casts of 0x470218, 0x471f70, 0x4721e4
// and 0x4704a4 name (0x47a2e4 ObjectInstance, 0x47a320 PluginObjectInstance, 0x47a37c ShapeObjectInstance) lie in the code segment after the file's last function (code ends 0x47a19c):
// they belong to the end block of file A, so the range is inside it (0x4679ec-0x47ae00, veh4's bounds). The float constants after 0x470218 (0x4704a0, 0.5), 0x471520
// (0x471704/0x471708, 0 and 1), 0x471734 (0x47184c/0x471850, 4/3 and 0), 0x471f70 (0x4721e0, 0.5), 0x472394 (0x472680/0x472684, 0 and 1) and 0x472724 (0x4728f8, 1) are part of those
// functions. Literals: 0x471520 owns "cockpit_" (0x6c5fd9), "head0" (0x6c5fe2) and "head " (0x6c5fe8), 0x472724 owns "PlayerSquad\\Player" (0x6c5fee): they start/end mid-dword, so these two
// functions cannot be swapped even when exact (the pool before 0x6c5fd9 and after 0x6c6000 belongs to the neighbouring functions).
//
// Functions (address, size, guessed name, verdict; -S = funcdiff -S similarity):
//  0x4701c4   84 B  sub_4701c4: DIFF (97.1%: only `mov al,1` where retail has `mov eax,1` in the inline ok() of Ref424; the permuter's inline_var of the call result gave the rest)
//  0x470218  652 B  Vehicle::getMountPosition (slot 71): DIFF 65% (the inline random `getInt(max)` keeps its parameter in a stack slot, a 12-byte larger frame)
//  0x4704a4 1008 B  sub_4704a4: NOT WRITTEN (the server fires the weapons set in the fired mask, a client only plays them: canFire 0x4952d4, sub_499204, fire 0x495354, forceTrigger 0x495520, fireGroup 0x49557c)
//  0x470894 2812 B  sub_470894: NOT WRITTEN (the per-step control/fire update of the controlled vehicle: object 0x800, timers, WeaponArray::getCurrentWeapon, integer division by 2000)
//  0x471390  400 B  sub_471390: EXACT (vehicle_m2d)
//  0x471520  492 B  Vehicle::initShapeNodes (slot 60): DIFF (-S 90.2%: `first` lives in ebp and the node in a stack slot in retail, the reverse here); owns literals
//  0x47170c   40 B  sub_47170c: EXACT (vehicle_m2a)
//  0x471734  288 B  sub_471734: EXACT (vehicle_m2a)
//  0x471854 1680 B  sub_471854: NOT WRITTEN (the damage event handler of a vehicle: event 0x433 style, calls sub_4740c8 of veh6)
//  0x471ee4   12 B  sub_471ee4: EXACT (vehicle_m2b)
//  0x471ef0  128 B  sub_471ef0: DIFF (-S 98.0%: retail pushes the 5th argument before the constant 0)
//  0x471f70  628 B  sub_471f70: DIFF (-S 99.6%: `this` in esi and the part number in ebx in retail, the reverse here)
//  0x4721e4  344 B  sub_4721e4: EXACT (vehicle_m2c)
//  0x47233c   44 B  sub_47233c: EXACT (vehicle_m2c)
//  0x472368   44 B  sub_472368: EXACT (vehicle_m2c)
//  0x472394  756 B  sub_472394: DIFF (-S 78.7%: retail spills `this` to [ebp-4], keeps `whole` in ebx and the resource manager in edi)
//  0x472688  156 B  sub_472688: DIFF (-S 98.1%: `this` in esi and the loop counter in ebx in retail, the reverse here)
//  0x472724  472 B  sub_472724: DIFF (-S 95.2% over its 467 bytes: the manager copy in esi where retail reloads [ebx+0x44], one register order in the channel event); owns a literal
#include "vehicle_m2.h"
#include "PlayerManager.h"
#include "vehicleRenderImage_p.h"   // VehicleRenderImage (clearSkin 0x4831bc, clearSkinned 0x482b60; was HercImage::sub_4831bc/sub_482b60, 2026-12-04)
#include "simAction.h"   // SimActionHandler::pop 0x58b2f8 (was Obj1Sink::sub_58b2f8, 2026-12-04)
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

inline Obj1Sink *getSink(SimManager *m) { return (Obj1Sink *)m->findObject(1); }

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

inline bool noObjects(TS::ShapeInstance::NodeInstance *n) { return n->fObjectList.size() == 0; }   // inline in retail (the sete/test pair)
// W-008: the helper hdrShape (a cast of hdr590 to the Shape stand-in) is gone: hdr590 is a Resource<TS::Shape> (0x615ddc TS::Shape::findNode)

// 0x4701c4 (GUESS 0.2)
// vehm round: only `mov al,1` vs retail `mov eax,1` left; tried a local int/char/short/unsigned ok() helper and ternary/&& forms (no change or worse)
void Vehicle::sub_4701c4()
{
   if (ref424.ok())
   {
      ((SimActionHandler *)getSink(manager))->pop(this, (SimActionMap *)ref424.val());   // was Obj1Sink::sub_58b2f8(this, int) (stand-in), 2026-12-04: SimActionHandler::pop 0x58b2f8
   }
}

// 0x47170c (GUESS 0.2): sets the goal of the smoothed level at +0x434 and starts the ramp
void Vehicle::sub_47170c(float goal)
{
   levelGoal = goal;
   levelRamp = 1;
   levelTime = manager->getCurrentTime();
}

// 0x471734 (GUESS 0.2): steps the smoothed level toward its goal (4/3 of the elapsed time per step) and returns it; it never falls below the value of the +0xaf8 object
float Vehicle::sub_471734()
{
   float t = manager->getCurrentTime();
   float v = obj0af8.sub_40e028();
   if (levelNow < v)
      levelNow = v;
   if (levelRamp)
   {
      if (levelGoal < v)
         levelGoal = v;
      float dt = t - levelTime;
      float diff = levelGoal - levelNow;
      float step = 1.3333334f * dt;
      if (diff > 0.0f)
      {
         if (diff > step)
            levelNow += step;
         else
         {
            levelNow = levelGoal;
            levelRamp = 0;
         }
      }
      else
      {
         if (-step > diff)
            levelNow -= step;
         else
         {
            levelNow = levelGoal;
            levelRamp = 0;
         }
      }
   }
   levelTime = t;
   return levelNow;
}

// 0x471ee4 (GUESS 0.2): the handler of the regen event (part number at +0x20)
bool Vehicle::sub_471ee4(const SimEvent *ev)
{
   sub_472688(((const ESRegenEvent *)ev)->part);
   return true;
}

// 0x471ef0 (GUESS 0.2): the list of part ids at +0x66c is released: every part of it is put back on (sub_472394 with a zero offset), then the block is freed
void Vehicle::sub_471ef0()
{
   if (list66c != 0)
   {
      int n = list66c[0];
      for (int i = 0; i < n; i++)
      {
         int id = list66c[1 + i];
         sub_472394(id, Point3F(0, 0, 0), Point3F(0, 0, 0), 0);
      }
      delete list66c;
      list66c = 0;
   }
}

// 0x47233c (veh6 name: called by 0x473b44; GUESS 0.2: the part is taken off the shape)
void Vehicle::sub_47233c(int part)
{
   if (def->f180 != 0 && mode == 0)
   {
      TS::ShapeInstance::NodeInstance *n = sub_4688fc(part, -1);
      TS::PartInstance::pullOff(n, false);
   }
}

// 0x472368 (veh6 name: called by 0x473f88; GUESS 0.2: the part is put back on the shape)
void Vehicle::sub_472368(int part)
{
   if (def->f180 != 0 && mode == 0)
   {
      TS::ShapeInstance::NodeInstance *n = sub_4688fc(part, -1);
      TS::PartInstance::putOn(n, false);
   }
}

// 0x472688 (GUESS 0.2): a regenerated part: all its detail nodes and the part itself are put back on
void Vehicle::sub_472688(int part)
{
   if (def->f180 != 0 && mode == 0)
   {
      int i;
      int n = obj594->getShape().fDetails.size() - 2;
      for (i = 0; i < n; i++)
      {
         TS::ShapeInstance::NodeInstance *node = sub_4688fc(part, i);
         if (node)
            TS::PartInstance::putOn(node, false);
      }
      sub_472368(part);
      obj594->clearThreadOptimizations();   // +0x44 fThreadList.forceListDirty = 1 (esShapeInstance.h)
      if (isFlag5d4_20())
         ((VehicleRenderImage *)image)->clearSkinned();   // was image->sub_482b60() (stand-in), 2026-12-04
   }
}

// 0x472724 (veh5 GUESS 0.1, veh7 GUESS 0.3: setMode-like): the vehicle is set to mode `newMode` (1 on destruction) and loses its type bits; the player's squad is told after a second, a client posts a channel event
// vehm round: 95.2%, xt now matches (cast target PlayerManager 0x425458, was NetStats stand-in); left: dynamic_cast operand lives in esi here, eax in retail; ChannelEvent address.set has ce/this swapped (edx/eax); tried direct-arg cast, postEvent(ce,1), temp time, SimAddress assign
void Vehicle::sub_472724(int newMode)
{
   mode = newMode;
   type = 0x4000;
   unk4f0 = 0;
   if (obj9c4)
      obj9c4->flag10 = 0;
   if (hudExtra && unk9bc == -1)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager && !flags5d8.test(1))
         pilotGlobal->flag10 = 0;
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (hudExtra && this == (Vehicle *)manager->findObject("PlayerSquad\\Player"))
      {
         SimMessageEvent::post(dynamic_cast<PlayerManager *>(SimGame::get()->getManager(SimGame::CLIENT)->findObject(0x273)), manager->getCurrentTime() + 1.0f, 0xc);
      }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      ChannelEvent *ce = new ChannelEvent;
      ce->channelId = 0x6f158;   // was senderId (stand-in field name, 2026-12-04)
      ce->command = 2;   // was kind (stand-in field name, 2026-12-04)
      ce->flags |= 1;
      ce->flags |= 8;
      ce->time = manager->getCurrentTime();
      ce->address.set(0x287, 0);
      manager->postEvent(ce, true);
   }
}

// 0x471520 (vtable slot 60, retail name Vehicle::initShapeNodes): the base set-up of the shape nodes: the node transform of the secondary view is reset, the eye offset is taken
// from the definition, the nodes "cockpit", "cockpit1", ... are listed (the literal "cockpit_" is patched in place, as retail does, like Tank's "head "), the first of them
// is the camera node (else "head0"), and the "head"/"head0"/... nodes are listed
void Vehicle::initShapeNodes()
{
   xform2.identity();
   aimVec.set(0, 0, 0);
   eyePos = def->eyeOffset;
   char *name = "cockpit_";
   name[7] = 0;
   int node;
   int first = -1;
   while ((node = hdr590->findNode(name)) != -1)
   {
      if (first == -1)
         first = node;
      if (image)
         image->cockpitNodes.push_back(node);
      if (name[7] == 0)
         name[7] = '1';
      else
         name[7]++;
   }
   if (first != -1)
   {
      nodeIndex = first;
      if (image)
         image->unk2e0 = vfunc61();
   }
   else
   {
      nodeIndex = hdr590->findNode("head0");
      if (image)
         image->unk2e0 = -1;
   }
   if (image)
   {
      char *hn = "head ";
      hn[4] = '0';
      while ((node = hdr590->findNode(hn)) != -1)
      {
         image->headNodes.push_back(node);
         hn[4]++;
      }
   }
   controlled = false;
   lastPos = obj594->xformAt(nodeIndex).p;
}

// 0x471390 (GUESS 0.3): looks along the eye direction (2000 units, first with the mask 0x12002 and mode 3, then mode 2) and makes the first object of the class bit 0x10000 that the line hits
// the target of the vehicle (none when there is no such object)
void Vehicle::sub_471390()
{
   SimContainer *root = (SimContainer *)manager->findObject(7);
   SimContainerQuery query;
   query.id = getId();
   query.type = -1;
   query.mask = 0x12002;
   TMat3F eye;
   getEyeTransform(&eye);
   query.box.fMin = eye.p;
   m_mul(Point3F(0, 2000.0f, 0), eye, &query.box.fMax);
   SimCollisionInfo info;
   if (root->findLOS(query, &info, 3))
   {
      BitSet32 t = info.object->getType();
      if (t & 0x10000)
      {
         setTarget(info.object);
         return;
      }
   }
   query.box.fMin = eye.p;
   m_mul(Point3F(0, 2000.0f, 0), eye, &query.box.fMax);
   if (root->findLOS(query, &info, 2))
   {
      BitSet32 t = info.object->getType();
      if (t & 0x10000)
      {
         setTarget(info.object);
         return;
      }
   }
   setTarget(0);
}

// 0x471f70 (GUESS 0.3, `sub_471f70` of the header): the position of the part `part` of the shape: the centre of the bounding box of the node's first object plus the object's offset, carried
// through the node's transform; with `zero` (the shape's own frame, GUESS name) it is returned as it is, else carried through the vehicle's transform
void Vehicle::sub_471f70(int part, Point3F *out, char shapeFrame)
{
   if (def->f180 != 0)
   {
      ESShapeInstance *si;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         si = sub518.img48->shape48;
      else
         si = image->unk234;
      si->animateDetail(si->collDetail);
      TS::ShapeInstance::NodeInstance *node = sub_4688fc(part, -1);
      Point3F w;
      if (node == 0 || node->fObjectList.empty())
      {
         if (node == 0)
            out->set(0, 0, 0);
         else
         {
            w = node->fpTransform->p;
            if (shapeFrame)
               *out = w;
            else
               m_mul(w, xform, out);
         }
      }
      else
      {
         TS::ShapeInstance::ShapeObjectInstance *so = dynamic_cast<TS::ShapeInstance::ShapeObjectInstance *>(node->fObjectList[0]);
         TS::ShapeInstance::PluginObjectInstance *po;
         Box3F box;
         const Point3F *off;
         if (so)
         {
            so->getBox((TS::ShapeInstance *)si, box);
            off = &so->fObject.fObjectOffset;
         }
         else
         {
            po = dynamic_cast<TS::ShapeInstance::PluginObjectInstance *>(node->fObjectList[0]);
            if (po == 0)
            {
               out->set(0, 0, 0);
               return;
            }
            TS::ShapeInstance *item = (TS::ShapeInstance *)po->fpItem;
            item->getNode(0)->fObjectList[0]->getBox(item, box);
            off = &po->fObjectOffset.p;
         }
         Point3F c(box.fMin.x + box.fMax.x, box.fMin.y + box.fMax.y, box.fMin.z + box.fMax.z);
         c *= 0.5f;
         c += *off;
         m_mul(c, *node->fpTransform, &w);
         if (shapeFrame)
            *out = w;
         else
            m_mul(w, xform, out);
      }
   }
}

// 0x4721e4 (GUESS 0.3): the bounding box of the part's first object (unit box when there is none)
void Vehicle::sub_4721e4(int part, Box3F *out)
{
   if (def->f180 != 0)
   {
      ESShapeInstance *si;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         si = sub518.img48->shape48;
      else
         si = image->unk234;
      si->animateDetail(si->collDetail);
      TS::ShapeInstance::NodeInstance *node = sub_4688fc(part, -1);
      if (node == 0 || node->fObjectList.empty())
      {
         out->fMin.set(-1.0f, -1.0f, -1.0f);
         out->fMax.set(1.0f, 1.0f, 1.0f);
      }
      else
      {
         TS::ShapeInstance::ShapeObjectInstance *so = dynamic_cast<TS::ShapeInstance::ShapeObjectInstance *>(node->fObjectList[0]);
         if (so)
            so->getBox((TS::ShapeInstance *)si, *out);
         else
         {
            TS::ShapeInstance::PluginObjectInstance *po = dynamic_cast<TS::ShapeInstance::PluginObjectInstance *>(node->fObjectList[0]);
            if (po)
            {
               TS::ShapeInstance *item = (TS::ShapeInstance *)po->fpItem;
               item->getNode(0)->fObjectList[0]->getBox(item, *out);
            }
            else
            {
               out->fMin.set(-1.0f, -1.0f, -1.0f);
               out->fMax.set(1.0f, 1.0f, 1.0f);
            }
         }
      }
   }
}

// 0x472394 (GUESS 0.3): a part leaves the shape. Not `whole`: every detail node of the part is taken off the shape. `whole`: the part's tree is broken off into pieces of debris that
// start from the vehicle's transform with its velocity (an impulse from `at` and `vel`), all of them collected in one debris cloud that is added to the manager
void Vehicle::sub_472394(int part, const Point3F &at, const Point3F &vel, char whole)
{
   if (def->f180 != 0 && mode == 0)
   {
      Vector<TS::PartInstance *> parts(5);
      ResourceManager *rm;
      if (whole)
         rm = getResourceManager(manager);
      int n = obj594->getShape().fDetails.size() - 2;
      if (whole)
      {
         ((VehicleRenderImage *)image)->clearSkin();   // was image->sub_4831bc() (stand-in), 2026-12-04
         SimObject *root = manager->findObject(7);
         float light;
         char lit = sub_482b68(&light, &xform, obj594, root);
         for (int i = 0; i < n; i++)
            obj594->animateDetail(i);
         TS::ShapeInstance::NodeInstance *node0 = sub_4688fc(part, 0);
         TS::PartInstance::pullOff((TS::ShapeInstance *)obj594, node0, parts, true, *rm);
         SimPartDebris **list = 0;
         if (parts.size() != 0)
            list = new SimPartDebris *[parts.size()];
         for (int k = 0; k < parts.size(); k++)
         {
            TS::PartInstance *p = parts[k];
            TMat3F tm;
            m_mul(p->fRootDeltaTransform, xform, &tm);
            p->fRootDeltaTransform.identity();
            vehPartInfoA[0].p = 0.0f;
            SimPartDebris *d = new SimPartDebris(p, &vehPartInfoA[0], 1000.0f);
            list[k] = d;
            d->setPosition(tm, true);
            d->setLinearVelocity(getLinearVelocity());
            Point3F pos = at - tm.p;
            d->applyImpulse(pos, vel);
            if (lit)
               d->setLighting(light);
         }
         if (parts.size() != 0)
         {
            SimPartDebrisCloud *cloud = new SimPartDebrisCloud(list, parts.size());
            manager->addObject(cloud);
         }
      }
      else
      {
         for (int i = 0; i < n; i++)
         {
            TS::ShapeInstance::NodeInstance *node = sub_4688fc(part, i);
            if (node)
               TS::PartInstance::pullOff(node, false);
         }
      }
      sub_47233c(part);
   }
}

// 0x470218 (vtable slot 71, scripting-table name getMountPosition): the position of weapon mount `mount`. Mount numbers below zero are parts of the shape (-1 - mount; 4: a random one of the
// parts), 3 is the first weapon mount that carries more than one object; the position is the bounding-box centre of the plugged-in shape of that mount's node, carried through its
// transforms. Everything else (and a vehicle without parts) gives the last position code
void Vehicle::getMountPosition(int mount, Point3F *out)
{
   if (def->f180 == 0 || (mount >= 0 && mount != 3 && mount != 4))
      *out = lastPos;
   else
   {
      if (mount == 4)
         mount = -unk660 - (int)globalRandom.getInt(unk664) - 1;
      if (mount < 0)
         sub_471f70(-1 - mount, out, 1);
      else
      {
         ESShapeInstance *si = obj594;
         TS::ShapeInstance::NodeInstance *obj = 0;
         int cnt = def->numMounts;
         for (int i = 0; i < cnt; i++)
         {
            WeaponMount *rec;
            if (i < weapons->mounts.size())
               rec = &weapons->mounts[i];
            else
               rec = 0;
            if (rec)
            {
               if (rec->node >= 0)
                  obj = si->getNode(rec->node);
               if (obj)
               {
                  if (obj->fObjectList.size() - 1 > 0)
                     break;
                  obj = 0;
               }
            }
         }
         TS::ShapeInstance::PluginObjectInstance *po = 0;
         if (obj)
         {
            si->animateDetail(si->collDetail);
            TS::ObjectInstance **last = &obj->fObjectList.back();
            po = dynamic_cast<TS::ShapeInstance::PluginObjectInstance *>(*last);
         }
         if (obj && po)
         {
            TS::ShapeInstance *item = (TS::ShapeInstance *)po->fpItem;
            Box3F box;
            item->getNode(0)->fObjectList[0]->getBox(item, box);
            Point3F c(box.fMin.x + box.fMax.x, box.fMin.y + box.fMax.y, box.fMin.z + box.fMax.z);
            c *= 0.5f;
            Point3F t1, t2;
            m_mul(c, item->fRootDeltaTransform, &t1);
            m_mul(t1, po->fObjectOffset, &t2);
            m_mul(t2, *obj->fpTransform, out);
         }
         else
            *out = lastPos;
      }
   }
}
