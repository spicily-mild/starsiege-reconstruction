// Reconstruction (hercplugin4 run, 2026-12-01): the order commands of the 1999 HercPlugin file, retail 1.000 0x4a9b58-0x4abbe0:
// orderIdFromName (0x4a9b58, 52 B), findSquadMateVehicle (0x4a9b8c, 160 B) and parseOrder (0x4a9c2c, 8116 B, the "order" / "orderSquadMate"
// console commands' worker, called by consoleCallback cases 0x10 and 0x11). All names are GUESSES except parseOrder/findSquadMateVehicle
// (carried names, confidence 0.8 / 0.5).
//
// Bounds and evidence (the 1999 file is the HercPlugin file; this is its second code stretch, not a file of its own):
//  - 0x4a99b4-0x4a9b58 are three swapped helper files (helperSet_4a99b4, chatHelpers_4a9ae4); this stretch starts at 0x4a9b58 with the
//    order-name lookup over the 17-entry table at 0x6c924c (name pointer + order mask) and ends where vehicleOrders_p1 (0x4abbe0) starts.
//  - Data: the table 0x6c924c-0x6c92d4 (8 B entries), then the order names 0x6c92e8-0x6c9380, "PlayerSquad\\player" 0x6c9380, "0", "low",
//    "medium", "high", "true", "on", "set" 0x6c9393-0x6c93b1 (the last four are the unreferenced tail of the 1999 literal pool: strcmp operands of the
//    attack/formation parsing, see below), then "parseOrder: unknown order: %s" 0x6c93b1-0x6c93cf. "Att%i" at 0x6c93cf belongs to the next file.
//  - parseOrder: argv[1] = object name (looked up in the server manager 1), argv[2] = order name, argc = 4/5/6; param flag = the orderSquadMate form
//    (target names are squad mate indices). Each order builds an IssueOrderEvent (type 0x464, retail 52 B) as a stack temporary and sends it to the
//    target (vtable slot 8, processEvent) or, when the target is a group (dynamic_cast SimSet), to every member (SimSetIterator).
//    The inline event-posting helpers copy their arguments to locals (Borland inline-argument copies): one helper per argument set seen.
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "simSetIterator.h"
#include "console.h"
#include "vehicle_p.h"
#include "netGhostManager.h"
#include "BayesNet.h"
#include "SaveGame.h"   // gSaveGame.flag16f0 at 0x74d85c (a game is loaded; as vehicle_m3d.cpp)
#include <stdlib.h>
#include <string.h>

// Opaque chain behind Vehicle::recHost (+0x2f8): *(host + 0x4c) holds, at +0x9e0, the client's GhostManager (retail 0x4a9bf5: mov ecx,[eax+0x2f8];
// mov eax,[ecx+0x4c]; mov eax,[eax+0x9e0]). GUESS 0.2.
struct RecordHostSub { char pad[0x9e0]; Net::GhostManager *ghostManager; };
struct RecordHost { char pad[0x4c]; RecordHostSub *sub; };


extern unsigned char hostileMask[];   // 0x71e074 (one name hostileMask, other files)
// 0x7208f0 (count) / 0x7208fc (array): vehicleOrders.h's zoneTable of 0xc0-byte entries (name first; the formation/rotation names the order command looks up)
struct ManeuverZone { char name[0x20]; char rest[0xc0 - 0x20]; };
extern Vector<ManeuverZone> zoneTable;

struct OrderName { const char *name; int order; };
// 0x6c924c (GUESS name orderNames, 0.4): 17 entries, name -> IssueOrderEvent::order mask
OrderName orderNames[17] = {
   { "Clear", 0x1 }, { "Attack", 0x2 }, { "Guard", 0x4 }, { "Formation", 0x8 }, { "Speed", 0x10 }, { "Retreat", 0x20 },
   { "Rotation", 0x40 }, { "MakeLeader", 0x4000000 }, { "HoldFire", 0x8000000 }, { "HoldPosition", 0x10000000 },
   { "Cloak", 0x20000000 }, { "UseActiveRadar", 0x40000000 }, { "ShutDown", 0x80000000 }, { "Height", 0x80 },
   { "FlyThrough", 0x100 }, { "ZigZag", 0x200 }, { "Acknowledge", 0x400 }
};

// 0x4a9b58 (GUESS name 0.4; eax = name)
int orderFromName(const char *name)
{
   for (int i = 0; i < 17; i++)
      if (stricmp(orderNames[i].name, name) == 0)
         return orderNames[i].order;
   return -1;
}

// 0x4a9b8c (carried name findSquadMateVehicle, 0.5; eax = ghost index)
Vehicle *findSquadMateVehicle(int index)
{
   if (index == -1 || !gSaveGame.flag16f0)
      return 0;
   SimManager *server = SimGame::get()->getManager(SimGame::SERVER);
   if (!server)
      return 0;
   Vehicle *player = dynamic_cast<Vehicle *>(server->findObject("PlayerSquad\\player"));
   if (!player)
      return 0;
   Vehicle *v = (Vehicle *) player->recHost->sub->ghostManager->resolveGhostParent(index);
   if (!v || v->isRemoved())
      return 0;
   return (Vehicle *) v;
}

// inline in retail (copies both arguments to locals; as esNavMarker_p2b.cpp navAllied, GUESS name 0.3): both are teams and the first one's hostile set holds the second
inline bool navAllied(unsigned char a, unsigned char b)
{
   if (!a || !b)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// inline in retail (wrapper of atoi that copies its argument: GUESS name 0.2)
inline int toInt(const char *s) { return atoi(s); }

// The order event posts (inline in retail, one per argument set: Borland copies the arguments to locals; GUESS names 0.2).
// Event layout: +0x20 playSound, +0x24 order, +0x28 targetId, +0x2c param, +0x30 speed (vehicleOrders.h).
inline void issue3(bool flag, SimObject *obj, int order)
{
   IssueOrderEvent ev;
   ev.playSound = flag; ev.order = order; ev.targetId = 0; ev.param = 0; ev.speed = 0;
   obj->processEvent(&ev);
}
inline void issueId(bool flag, SimObject *obj, int order, int id)
{
   IssueOrderEvent ev;
   ev.playSound = flag; ev.order = order; ev.targetId = id; ev.param = 0; ev.speed = 0;
   obj->processEvent(&ev);
}
inline void issueParam(bool flag, SimObject *obj, int order, void *param)
{
   IssueOrderEvent ev;
   ev.playSound = flag; ev.order = order; ev.targetId = 0; ev.param = param; ev.speed = 0;
   obj->processEvent(&ev);
}
inline void issueIdParam(bool flag, SimObject *obj, int order, int id, int param)
{
   IssueOrderEvent ev;
   ev.playSound = flag; ev.order = order; ev.targetId = id; ev.param = (void *) param; ev.speed = 0;
   obj->processEvent(&ev);
}
inline void issueSpeed(SimObject *obj, int order, int a, int speed)
{
   IssueOrderEvent ev;
   ev.playSound = false; ev.order = order; ev.targetId = a; ev.param = 0; ev.speed = speed;
   obj->processEvent(&ev);
}
inline void issueHeight(SimObject *obj, int order, int a, int p, int q)
{
   IssueOrderEvent ev;
   ev.playSound = false; ev.order = order; ev.targetId = a; ev.param = (void *) p; ev.speed = q;
   obj->processEvent(&ev);
}

// 0x4a9c2c (carried name HercPlugin::parseOrder 0.8; consoleCallback cases 0x10 "order" and 0x11 "orderSquadMate"; fastcall con, argc, argv, then flag)
void parseOrder(CMDConsole *con, int argc, const char *argv[], bool flag)
{
   SimManager *server = SimGame::get()->getManager(SimGame::SERVER);
   SimObject *target = server->findObject(argv[1]);
   if (!target)
      return;
   if (target == server)
      return;
   int order = orderFromName(argv[2]);
   switch (order)
   {
      case 1:   // Clear
      {
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issue3(flag, *it, order);
            return;
         }
         issue3(flag, target, order);
         return;
      }
      case 2:   // Attack
      {
         SimObject *victim = 0;
         bool none = false;
         if (flag)
         {
            victim = findSquadMateVehicle(toInt(argv[3]));
            if (victim)
            {
               Vehicle *vv = dynamic_cast<Vehicle *>(victim);
               if (vv)
               {
                  if (!navAllied(((Vehicle *) target)->unk428, vv->unk428))
                  {
                     ((Vehicle *) target)->playOrderSound(0x24, 2, 1.0f, 2.0f, 0);
                     return;
                  }
               }
               ((Vehicle *) target)->playOrderSound(6, 2, 1.0f, 2.0f, 0);
            }
            else
               ((Vehicle *) target)->playOrderSound(0x24, 2, 1.0f, 2.0f, 0);
         }
         else
         {
            if (strcmp(argv[3], "0") == 0)
               none = true;
            else
               victim = server->findObject(argv[3]);
         }
         if (target == victim && target->getGroup() != victim)
            return;
         if (!victim && !none)
            return;
         SimSet *attackers = dynamic_cast<SimSet *>(target);
         SimSet *victims = dynamic_cast<SimSet *>(victim);
         if (attackers)
         {
            for (SimSetIterator it(attackers); *it; ++it)
            {
               if (victims)
               {
                  for (SimSet::iterator p = victims->end() - 1; p != victims->begin() - 1; p--)
                     issueId(flag, *it, order, (*p)->getId());
               }
               else
               {
                  int vid;
                  if (none)
                     vid = 0;
                  else
                     vid = victim->getId();
                  issueId(flag, *it, order, vid);
               }
            }
            return;
         }
         if (victims)
         {
            for (SimSet::iterator p = victims->end() - 1; p != victims->begin() - 1; p--)
               issueId(flag, target, order, (*p)->getId());
            return;
         }
         issueId(flag, target, order, none ? 0 : victim->getId());
         return;
      }
      case 4:   // Guard
      {
         if (argc == 6)
         {
            float x = atof(argv[3]);
            float y = atof(argv[4]);
            float z = atof(argv[5]);
            Point3F p(x, y, z);
            SimSet *grp = dynamic_cast<SimSet *>(target);
            if (grp)
            {
            for (SimSetIterator it(grp); *it; ++it)
               issueParam(flag, *it, order, &p);
               return;
            }
            issueParam(flag, target, order, &p);
            return;
         }
         SimObject *other;
         if (!flag)
            other = server->findObject(argv[3]);
         else
            other = findSquadMateVehicle(toInt(argv[3]));
         if (other == target && target->getGroup() != other)
            return;
         if (!other)
            return;
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issueId(flag, *it, order, other->getId());
            return;
         }
         issueId(flag, target, order, other->getId());
         return;
      }
      case 8:   // Formation
      {
         SimObject *poster = target;
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
            Vehicle *leader = dynamic_cast<Vehicle *>(*grp->begin());
            if (leader)
               poster = leader;
         }
         int idx = -1;
         if (argc < 4)
         {
            issue3(flag, poster, order);
            return;
         }
         for (int i = 0; i < zoneTable.size(); i++)
         {
            if (stricmp(argv[3], zoneTable[i].name) == 0)
            {
               idx = i;
               break;
            }
         }
         if (idx == -1)
            return;
         if (argc == 5)
         {
            SimObject *o = server->findObject(argv[4]);
            issueIdParam(flag, poster, order, o->getId(), idx);
            return;
         }
         issueIdParam(flag, poster, order, poster->getId(), idx);
         return;
      }
      case 0x40:   // Rotation
      {
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
            Vehicle *leader = dynamic_cast<Vehicle *>(*grp->begin());
            if (leader)
               target = leader;
         }
         int idx;
         for (int i = 0; i < zoneTable.size(); i++)
            if (stricmp(argv[3], zoneTable[i].name) == 0)
               idx = i;
         if (argc == 5)
         {
            SimObject *o = server->findObject(argv[4]);
            issueIdParam(flag, target, order, o->getId(), idx);
            return;
         }
         issueIdParam(flag, target, order, target->getId(), idx);
         return;
      }
      case 0x10:   // Speed
      {
         int speed = 0;
         if (stricmp(argv[3], "low") == 0)
            speed = 0;
         else if (stricmp(argv[3], "medium") == 0)
            speed = 1;
         else if (stricmp(argv[3], "high") == 0)
            speed = 2;
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issueSpeed(*it, order, flag, speed);
            return;
         }
         issueSpeed(target, order, flag, speed);
         return;
      }
      case 0x80:   // Height
      {
         if (argc != 5)
            return;
         int h1 = toInt(argv[3]);
         int h2 = toInt(argv[4]);
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issueHeight(*it, order, flag, h1, h2);
            return;
         }
         issueHeight(target, order, flag, h1, h2);
         return;
      }
      case 0x100:   // FlyThrough
      {
         if (argc != 4)
            return;
         char c = argv[3][0];
         bool on = c == '1' || c == 't' || c == 'T';
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issueSpeed(*it, order, flag, on);
            return;
         }
         issueSpeed(target, order, flag, on);
         return;
      }
      case 0x20:   // Retreat
      {
         if (argc < 4)
         {
            issue3(flag, target, order);
            return;
         }
         SimObject *refuge = server->findObject(argv[3]);
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (grp)
         {
         for (SimSetIterator it(grp); *it; ++it)
            issueId(flag, *it, order, refuge ? refuge->getId() : 0);
            return;
         }
         issueId(flag, target, order, refuge ? refuge->getId() : 0);
         return;
      }
      case 0x80000000:   // ShutDown
      case 0x8000000:    // HoldFire
      case 0x200:        // ZigZag
      case 0x400:        // Acknowledge
      case 0x4000000:    // MakeLeader
      case 0x10000000:   // HoldPosition
      case 0x20000000:   // Cloak
      case 0x40000000:   // UseActiveRadar
      {
         unsigned t = stricmp(argv[3], "true") == 0;
         t |= stricmp(argv[3], "on") == 0;
         int r3 = stricmp(argv[3], "set");
         bool val = t != 0 || r3 == 0;
         SimSet *grp = dynamic_cast<SimSet *>(target);
         if (!grp)
         {
            issueParam(flag, target, order, (void *) val);
         }
         else
         {
            for (SimSetIterator it(grp); *it; ++it)
               issueParam(flag, *it, order, (void *) val);
         }
         return;
      }
      default:
         con->printf("parseOrder: unknown order: %s", argv[2]);
   }
}
