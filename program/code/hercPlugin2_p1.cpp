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

