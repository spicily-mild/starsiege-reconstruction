// Reconstruction (draft, hercplugin2 run 2026-11-30): HercPlugin::consoleCallback, retail 1.000 0x4a5268-0x4a8eb0 (15,432 B, 47 cases; the ids
// are the ones HercPlugin::init registers). Cases are written in retail address order (the order of the 1999 source), which is NOT the id order:
// 0x19 0x18 0x17 0x10 0x11 8 0xa 9 0xe 0x14 0x16 0x12 0x13 0x15 0x2e 0x1c 0x1d 0x1a 0x1b 0x1e 0x1f 0x28 0x2b 0x29/2a 0x2c/2d 0x30 0x20 0x21 0x22
// 0x23 0x24 0x25 0x26 0x27 0x32 0x31 0x33 0x34 0x36 0x35 0x37 0x3a 0x38 0x3b (jump table 0x4a52ec, 0x34 entries).
// Calling convention: __fastcall (eax this, edx id, ecx argc, argv on the stack). Managers: SimGame::getManager(2) = the client's (it holds the
// MissionEditor object), getManager(1) = the server's (object names are looked up there).
#include "hercPlugin_p.h"
#include "vehicle_p.h"
#include "simSetIterator.h"
#include <simCameraEvents_p.h>
#include "simCameraOrbit.h"
#include "simCameraEasy_p.h"
#include "SaveGame.h"
#include "missionBriefInfo_p.h"
#include <m_collision.h>
#include "simTerrain.h"
#include <filstrm.h>
#include <simAction.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// PlayerManager.h cannot be included together with vehicle_p.h (both declare Weapon, Vehicle ...): the event is declared here with the
// layout of PlayerManager.h's VehicleCreateRequestEvent (40 B, vtable 0x6b8e04, type 0x44c, inline ctor at 0x41cac8).
class VehicleCreateRequestEvent : public SimEvent
{
public:
   int vehicleId;                        // +0x20
   int sourceId;                         // +0x24
   VehicleCreateRequestEvent(int id = 0) { type = 0x44c; vehicleId = -2; sourceId = id; }
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   DECLARE_PERSISTENT(VehicleCreateRequestEvent);
};

// stub for the dead cast of the prologue (retail RTTI: MissionEditor 2512 B, base SimTreeView; the real class is in no recon header). HEADER REQUEST.
class MissionEditor : public SimObject { public: char padME[2512 - sizeof(SimObject)]; };

// Callees outside this file (retail names from tables/function_names_retail.csv; the owner/order functions are fastcall free functions in
// this reconstruction: their real class is unknown, so they are declared here by address). GUESS names, 0.3.
void parseOrder(CMDConsole *con, int argc, const char *argv[], int flag);       // 0x4a9c2c (HercPlugin::parseOrder in the retail table, size 8116)
void parseTurretOrder(CMDConsole *con, int argc, const char *argv[]);          // 0x446a84 (HercPlugin::parseTurretOrder, 524 B)
// turret_p.h (the real Turret, via StaticShape and Weapon.h) cannot be included together with vehicle_p.h (both declare Weapon, Vehicle, ...):
// a stub class Turret (retail RTTI: Turret 0x1040 B, base StaticShape 0x768 B, descriptor 0x4472f8) stands in as the dynamic_cast target. HEADER REQUEST.
class Turret : public SimNetObject
{
public:
   char padTurret[0x1040 - sizeof(SimNetObject)];
   void addOwnerId(int id);       // 0x446ee4 (GUESS 0.3: setTurretOwner with the slave id, argc != 4)
   void removeOwnerId(int id);    // 0x446ff8 (GUESS 0.3: the same with argc == 4)
};
struct TurretOwnerView_unused
{
   void addOwnerId(int id);       // 0x446ee4 (GUESS 0.3: setTurretOwner with the slave id, argc != 4)
   void removeOwnerId(int id);    // 0x446ff8 (GUESS 0.3: the same with argc == 4)
};
void sub_46cdc0(Vehicle *v);      // 0x46cdc0 (768 B, called by redrop after the id is reset to -2; GUESS)
void sub_47170c(int a);           // 0x47170c (40 B, fov: called with the squad object's +0x58; GUESS)
bool g_boundingBoxOn;             // 0x6c7d70 (case 8's toggle; the file's data starts at 0x6c7d80, so this byte belongs to the file before: GUESS)

// ---- added by hercplugin3 (2026-11-30) ----
// Retail strings and cast descriptors of the cases below were read from the disassembly (recon/program/tools_hercplugin3/strs.py, full.dis).
// case 0x15's shape: vehicle_p.h only has a non-polymorphic StaticShape view, so a local polymorphic stand-in (retail RTTI StaticShape, descriptor
// 0x447380) takes the dynamic_cast. HEADER REQUEST: the real class. GUESS names 0.3.
class StaticShapeCast : public SimNetObject
{
public:
   char padSS[0x362 - sizeof(SimNetObject)];
   bool visible;                      // +0x362 (setShapeVisibility)
   char padSS2[0x768 - 0x363];
};
// case 0x27: the PlayerManager's client list (+0x468) and the event it posts to each (retail vtable 0x6bb210, type 0x475, bool at +0x20; GUESS name 0.1)
struct PlayerRep { int id; };
class PlayerManager : public SimObject
{
public:
   char padPM[0x468 - sizeof(SimObject)];
   Vector<PlayerRep *> clients;       // +0x468 (PlayerManager.h)
};
class CameraLockEvent : public SimEvent
{
public:
   bool lockOn;                       // +0x20
   CameraLockEvent() { type = 0x475; lockOn = false; }
   DECLARE_PERSISTENT(CameraLockEvent);
};
// Damage::dump 0x463648 (esDamage.h): vehicle_p.h's Damage view lacks it (HEADER REQUEST: add `void dump(CMDConsole *, SimManager *);`); a local
// view stands in, so the mangled name is wrong until then.
struct DamageDump { void dump(CMDConsole *, SimManager *); };
// Object 0x289 (find by id) of the squad/scope code: PlayerManager.cpp's twin (hercPlugin_p2.cpp declares it the same way).
class Object289 : public SimObject
{
public:
   static Object289 *find(SimManager *manager) { return (Object289 *) manager->findObject(0x289); }
   void addSquadMember(Vehicle *v, float range = 1.0e31f);   // 0x40c798
};
void postCameraEasyEvent(SimManager *manager, const SimCameraEasyEvent &src);   // 0x4a8eb0 (hercPlugin_p2.cpp)
Vehicle *findGhostPlayer(SimGroup *root);        // 0x478cc4 (vehicle_p1.cpp)
void sub_42d880(SimObject *obj);        // 0x42d880 (56 B, localNavIgnoreObject's callee; GUESS name, 0.1)
// the three global vectors case 0x35 dumps (retail 0x71f860, 0x7208c0, 0x71e064: count at +0, data at +0xc; element types unknown, GUESS 0.1)
struct DumpRowA { int pad0[1]; int id4; int pad8[2]; int tag10; char pad14[0x64 - 0x14]; int i64; };
struct DumpRowB { int id0; int i4; char pad8[0xa0 - 8]; int tagA0; };
struct DumpRowC { int id0; char pad4[0xc]; int i10; char pad14[0xac - 0x14]; int tagAC; };
extern Vector<DumpRowA *> gDumpA;       // 0x71f860
extern Vector<DumpRowB *> gDumpB;       // 0x7208c0
extern Vector<DumpRowC *> gDumpC;       // 0x71e064
extern bool gFlag_74d85c;               // 0x74d85c (the campaign flag, as PlayerManager_p.h)

// GUESS 0.3 (HercPlugin round 3, 131st; no such class in recon, Tribes, forks or the debug build): an inline set iterator of a lost 1999 header; retail re-tests the end at every `*i` (0x4a554e)
struct SetIter
{
   SimSet *set;
   SimObject **ptr;
   SetIter(SimSet *s) : set(s), ptr(s->begin()) {}
   SimObject *operator*() { return ptr == set->end() ? 0 : *ptr; }
   void operator++(int) { ptr++; }
};
const char *HercPlugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])
{
   SimManager *clientManager = SimGame::get()->getManager(SimGame::CLIENT);
   SimManager *serverManager = SimGame::get()->getManager(SimGame::SERVER);
   SimObject *editorObj = clientManager->findObject("MissionEditor");
   if (editorObj)
      MissionEditor *editor = dynamic_cast<MissionEditor *>(editorObj);   // retail: the result is unused (descriptor 0x4a8fb4)
   switch (id)
   {
      case 0x19:
         if (argc == 3)
         {
            int pilotId = atoi(argv[2]);
            SimObject *obj = serverManager->findObject(argv[1]);
            if (obj)
            {
               SimSet *set = dynamic_cast<SimSet *>(obj);
               Vehicle *veh = dynamic_cast<Vehicle *>(obj);
               if (!set)
               {
                  if (veh)
                     veh->setPilotId(pilotId);
               }
               else
               {
                  for (SimSetIterator itr(set); *itr; ++itr)
                  {
                     SimObject *member = *itr;
                     veh = dynamic_cast<Vehicle *>(member);
                     if (veh)
                        veh->setPilotId(pilotId);
                  }
               }
            }
         }
         else
            console->printf("SetPilotId( vehicleId, pilotId );");
         break;
      case 0x18:   // setHercOwner(slaveId, ownerId): slave and owner may each be a set of vehicles
         if (argc >= 3)
         {
            SimObject *slaveObj = serverManager->findObject(argv[1]);
            if (slaveObj)
            {
               SimSet *slaveSet = dynamic_cast<SimSet *>(slaveObj);
               Vehicle *slave = dynamic_cast<Vehicle *>(slaveObj);
               SimSet *ownerSet = 0;
               Vehicle *owner = 0;
               bool remove = argc == 4;   // retail sete (0x4a55db, 0x4a5b9c): the flag is argc == 4, tested positive first
               SimObject *ownerObj = 0;
               if (stricmp(argv[2], "0"))
                  ownerObj = serverManager->findObject(argv[2]);
               if (ownerObj)
               {
                  ownerSet = dynamic_cast<SimSet *>(ownerObj);
                  owner = dynamic_cast<Vehicle *>(ownerObj);
               }
               if (slaveSet)
               {
                  for (SetIter s(slaveSet); *s; s++)
                  {
                     if (ownerSet)
                     {
                        for (SetIter o(ownerSet); *o; o++)
                        {
                           Vehicle *sv = dynamic_cast<Vehicle *>(*s);
                           if (sv)
                           {
                              if (remove)
                                 sv->removeIgnoredId((*o)->getId());
                              else
                                 sv->addIgnoredId((*o)->getId());
                           }
                        }
                     }
                     else if (owner)
                     {
                        Vehicle *sv = dynamic_cast<Vehicle *>(*s);
                        if (sv)
                        {
                           if (remove)
                              sv->removeIgnoredId(owner->getId());
                           else
                              sv->addIgnoredId(owner->getId());
                        }
                     }
                     else
                     {
                        Vehicle *sv = dynamic_cast<Vehicle *>(*s);
                        if (sv)
                           sv->addIgnoredId(0);
                     }
                  }
               }
               else if (ownerSet)
               {
                  for (SetIter o(ownerSet); *o; o++)
                     if (remove)
                        slave->removeIgnoredId((*o)->getId());
                     else
                        slave->addIgnoredId((*o)->getId());
               }
               else if (owner)
               {
                  if (remove)
                     slave->removeIgnoredId(owner->getId());
                  else
                     slave->addIgnoredId(owner->getId());
               }
               else
                  slave->addIgnoredId(0);
            }
            else
               console->printf(avar("SetHercOwner: Herc not found %s", argv[1]));
         }
         else
            console->printf("SetHercOwner(%%slaveId, %%ownerId); // id's may be group's");
         break;
      case 0x17:   // setTurretOwner(slaveId, ownerId): the slave is a turret (or a set of them), the owner a vehicle (or a set)
         if (argc >= 3)
         {
            SimObject *slaveObj = serverManager->findObject(argv[1]);
            if (slaveObj)
            {
               SimSet *slaveSet = dynamic_cast<SimSet *>(slaveObj);
               Turret *slave = dynamic_cast<Turret *>(slaveObj);
               SimSet *ownerSet = 0;
               Vehicle *owner = 0;
               bool remove = argc == 4;   // retail sete (0x4a55db, 0x4a5b9c): the flag is argc == 4, tested positive first
               SimObject *ownerObj = 0;
               if (stricmp(argv[2], "0"))
                  ownerObj = serverManager->findObject(argv[2]);
               if (ownerObj)
               {
                  ownerSet = dynamic_cast<SimSet *>(ownerObj);
                  owner = dynamic_cast<Vehicle *>(ownerObj);
               }
               if (slaveSet)
               {
                  for (SetIter s(slaveSet); *s; s++)
                  {
                     if (ownerSet)
                     {
                        for (SetIter o(ownerSet); *o; o++)
                        {
                           Turret *sv = dynamic_cast<Turret *>(*s);
                           if (sv)
                           {
                              if (remove)
                                 sv->addOwnerId((*o)->getId());
                              else
                                 sv->removeOwnerId((*o)->getId());
                           }
                        }
                     }
                     else if (owner)
                     {
                        Turret *sv = dynamic_cast<Turret *>(*s);
                        if (sv)
                        {
                           if (remove)
                              sv->addOwnerId(owner->getId());
                           else
                              sv->removeOwnerId(owner->getId());
                        }
                     }
                     else
                     {
                        Turret *sv = dynamic_cast<Turret *>(*s);
                        if (sv)
                           sv->addOwnerId(0);
                     }
                  }
               }
               else if (ownerSet)
               {
                  for (SetIter o(ownerSet); *o; o++)
                     if (remove)
                        slave->addOwnerId((*o)->getId());
                     else
                        slave->removeOwnerId((*o)->getId());
               }
               else if (owner)
               {
                  if (remove)
                     slave->addOwnerId(owner->getId());
                  else
                     slave->removeOwnerId(owner->getId());
               }
               else
                  slave->addOwnerId(0);
            }
            else
               console->printf(avar("SetTurretOwner: Herc not found %s", argv[1]));
         }
         else
            console->printf("SetTurretOwner(%slaveId,%ownerId); // id's may be group's");
         break;
      case 0x10:
         if (argc < 3)
            con->printf(avar("Order: too few arguments.  Order( obj, order, [params] );"));
         else
         {
            SimObject *obj = serverManager->findObject(argv[1]);
            if (!obj)
               con->printf("parseOrder: unable to locate primary object %s", argv[1]);
            else if (dynamic_cast<Turret *>(obj))
               parseTurretOrder(con, argc, argv);
            else
               parseOrder(con, argc, argv, 0);
         }
         break;
      case 0x11:
         if (argc < 3)
            con->printf(avar("Order: too few arguments.  Order( obj, order, [params] );"));
         else
         {
            SimObject *obj = serverManager->findObject(argv[1]);
            if (!obj)
               con->printf("parseOrder: unable to locate primary object %s", argv[1]);
            else if (dynamic_cast<Turret *>(obj))
               parseTurretOrder(con, argc, argv);
            else
               parseOrder(con, argc, argv, 0);
         }
         break;
      case 8:
         g_boundingBoxOn = !g_boundingBoxOn;
         Console->evaluate("SimShape::toggleBoundingBox();", false, 0, 0);
         break;
      case 0xa:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            SimObject *obj = manager->findObject(argv[1]);
            Vehicle *veh = dynamic_cast<Vehicle *>(obj);
            if (!veh)
               con->printf("redrop: unable to find vehicle \"%s\"", argv[1]);
            else
            {
               veh->unk42c = -2;
               sub_46cdc0(veh);
            }
         }
         else
            con->printf("redrop: only in the server");
         break;
      case 9:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            con->printf("drop: only works on a client");
         else if (argc == 1 || argc == 2)
         {
            VehicleCreateRequestEvent *ev = new VehicleCreateRequestEvent(manager->getId());
            ev->time = 0;
            ev->address.set(0x273);
            manager->postEvent(ev);
         }
         else
            con->printf("drop [dropPointNo]");
         break;
      case 0xe:
         if (argc == 2)
         {
            if ((float) atof(argv[1]) != 0.0f)   // retail 0x4a8ea0 holds the constant compared against
            {
               SimObject *squad = manager->findObject("squad");
               sub_47170c(*(int *) ((char *) squad + 0x58));
            }
         }
         else
            con->printf("fov radians");
         break;
      case 0x14:
         if (argc < 3)
         {
            console->printf("setVehicleSpecialIdentity id on/off [Yellow/B/R/P]");
            return 0;
         }
         else
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
            if (!veh)
            {
               console->printf("setVehicleSpecialIdentity: %d not found", atoi(argv[1]));
               return 0;
            }
            char on = argv[2][0];
            if (on == 'f' || on == 'F' || on == '0')
            {
               veh->sub_478d0c(0, 0);
               return 0;
            }
            int color = 0;
            if (argc == 4)
            {
               char c = argv[3][0];
               if (c < 'c')
               {
                  if (c == 'b' || c == 'B')
                     color = 1;
                  else if (c == 'P')
                     color = 3;
                  else if (c == 'R')
                     color = 2;
               }
               else if (c == 'p')
                  color = 3;
               else if (c == 'r')
                  color = 2;
            }
            veh->sub_478d0c(1, color);
         }
         break;
      case 0x16:
         if (argc < 3)
            console->printf("addVehicleMass id metricTons");
         else
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
            if (!veh)
               console->printf("addVehicleMass: %d not found", atoi(argv[1]));
            else
            {
               veh->baseMass420 += (float) atof(argv[2]);
               veh->recalcMass();
            }
         }
         break;
      case 0x12:
         if (argc < 2)
            console->printf("getVehicleName id");
         else
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
            if (veh)
            {
               const char *name = SimTagDictionary::getString(manager, veh->def->nameTag);
               if (name)
                  strcpy(retBuf, name);
               else
                  strcpy(retBuf, "none");
               return retBuf;
            }
            console->printf("getVehicleName: %d not found", atoi(argv[1]));
         }
         break;
      case 0x13:
         if (argc < 2)
            console->printf("getVehicleMass id");
         else
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(atoi(argv[1])));
            if (veh)
            {
               sprintf(retBuf, "%f", findVehicleDefinition(veh->vehicleId)->massLimit5c - veh->mass414);
               return retBuf;
            }
            console->printf("getVehicleMass: %d not found", atoi(argv[1]));
         }
         break;
      case 0x15:
         if (argc < 3)
            console->printf("setShapeVisibility id t/f");
         else
         {
            StaticShapeCast *shape = dynamic_cast<StaticShapeCast *>(manager->findObject(atoi(argv[1])));
            if (!shape)
               console->printf("setShapeVisibility: %s not found", argv[1]);
            else
            {
               char c = argv[2][0];
               if (c == 'f' || c == 'F' || c == '0')
               {
                  shape->visible = false;
                  shape->setMaskBits(0x80);
               }
               else
               {
                  shape->visible = true;
                  shape->setMaskBits(0x80);
               }
            }
         }
         break;
      case 0x2e:   // orbitPlayer(dist, az, inc): retail has no break here, the code runs on into case 0x1c (0x4a6cf8)
         if (argc != 4)
         {
            console->printf("orbitPlayer(dist, az, inc)");
            return 0;
         }
         else
         {
            SimCameraOrbit *orbit = (SimCameraOrbit *) manager->findObject("orbitCamera");
            if (!orbit)
            {
               console->printf("can't find orbitCamera");
               return 0;
            }
            SimObject *player = manager->findObject("player");
            if (!player)
            {
               SimGroup *ghosts = (SimGroup *) manager->findObject("GhostGroup");
               if (ghosts)
               {
                  player = ghosts->findObject("player");
                  if (!player)
                  {
                     console->printf("can't find player");
                     return 0;
                  }
               }
            }
            orbit->restoreTarget(player, (float) atof(argv[1]),
                                 tmatHeading((TMat3F *) ((char *) player + 0x94)) + atof(argv[2]) * 0.017453292519943295,
                                 atof(argv[3]) * 0.017453292519943295);
            Console->evaluate("focusCamera(\"orbitCamera\");", true, 0, 0);
         }
      case 0x1c:
         if (argc == 2)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (veh)
            {
               sprintf(retBuf, "%d", veh->getWeaponCount());
               return retBuf;
            }
            Console->printf("vehicle \"%s\" not found", argv[1]);
         }
         else
            Console->printf("getWeaponCount(%objectId)");
         break;
      case 0x1d:
         if (argc == 3)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (veh)
            {
               sprintf(retBuf, "%d", veh->sub_4797e4(atoi(argv[2])));
               return retBuf;
            }
            Console->printf("vehicle \"%s\" not found", argv[1]);
         }
         else
            Console->printf("getWeaponId(%objectId, %weaponIndex)");
         break;
      case 0x1a:
         if (argc == 2)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (veh)
            {
               sprintf(retBuf, "%d", veh->countLiveComponents());
               return retBuf;
            }
            Console->printf("vehicle \"%s\" not found", argv[1]);
         }
         else
            Console->printf("getComponentCount(%objectId)");
         break;
      case 0x1b:
         if (argc == 3)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (veh)
            {
               sprintf(retBuf, "%d", veh->liveComponent(atoi(argv[2])));
               return retBuf;
            }
            Console->printf("vehicle \"%s\" not found", argv[1]);
         }
         else
            Console->printf("getComponentId(%objectId, %componentIndex)");
         break;
      case 0x1e:
         if (!gFlag_74d85c || gSaveGame.campaign->flagfe80)
            Console->printf("componentIsInPlanetInventory: only valid in single player, non-training");
         else if (argc == 2)
         {
            SaveGame::Inventory *inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
            int comp = atoi(argv[1]);
            if (comp)
            {
               if (inv->b[comp] == 0)
                  return "False";
               return "True";
            }
            Console->printf("componentIsInPlanetInventory: \"%s\" bad component id", argv[1]);
         }
         else
            Console->printf("componentIsInPlanetInventory(%componentId)");
         break;
      case 0x1f:
         if (!gFlag_74d85c || gSaveGame.campaign->flagfe80)
            Console->printf("weaponIsInPlanetInventory: only valid in single player, non-training");
         else if (argc == 2)
         {
            SaveGame::Inventory *inv = gSaveGame.campaign->getInventory(gMissionBriefInfo->planet);
            int weap = atoi(argv[1]);
            if (weap)
            {
               if (inv->a[weap] == 0)
                  return "False";
               return "True";
            }
            Console->printf("componentIsInPlanetInventory: \"%s\" bad component id", argv[1]);   // retail 1.000 reuses the component texts
         }
         else
            Console->printf("componentIsInPlanetInventory(%componentId)");
         break;
      case 0x28:   // FreeLookCamera (the retail text of the client-only message), mode 1
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            Console->printf("FreeLookCamera: only on client");
         else
         {
            SimObject *pm = manager->findObject(0x27c);
            SimObject *target = *(SimObject **) ((char *) pm + 0x68);          // GUESS 0.2: the player manager's controlled object
            float angle = 0.5235988f;
            int right = 0;
            if (argc > 1 && (argv[1][0] == 'r' || argv[1][0] == 'R'))
               right = 1;
            if (argc > 2)
               angle = atof(argv[2]) * 0.017453292519943295;
            if (target)
            {
               SimObject *aim = *(SimObject **) ((char *) target + 0x604);   // GUESS 0.2: the target of the controlled vehicle
               SimCameraEasy *cam = (SimCameraEasy *) manager->findObject("easyCamera");
               if (aim && cam)
               {
                  cam->startMode1(target, aim, angle, right);
                  Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
               }
            }
         }
         break;
      case 0x2b:   // retail has no break: the non-server path runs on into 0x29/0x2a (0x4a7363)
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            Console->printf("FreeLookCamera: only on client");
            return 0;
         }
         {
            SimCameraEasy *cam = (SimCameraEasy *) manager->findObject("easyCamera");
            if (cam)
            {
               cam->clearMode();
               Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
            }
         }
      case 0x29:
      case 0x2a:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            Console->printf("TargetPrimaryCamera: only on client");
         else
         {
            SimObject *pm = manager->findObject(0x27c);
            SimObject *target = *(SimObject **) ((char *) pm + 0x68);
            Point3F p;
            p.x = 0;
            p.y = -25.0f;
            p.z = 12.0f;
            if (argc > 1)
               p.y = atof(argv[1]);
            if (argc > 2)
               p.z = atof(argv[2]);
            if (target)
            {
               SimObject *aim = *(SimObject **) ((char *) target + 0x604);
               SimCameraEasy *cam = (SimCameraEasy *) manager->findObject("easyCamera");
               if (aim && cam)
               {
                  if (id == 0x29)
                     cam->startMode2(target, aim, &p);
                  else
                     cam->startMode3(target, aim, &p);
                  Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
               }
            }
         }
         break;
      case 0x2c:
      case 0x2d:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            Console->printf("FlybyCamera: only on client");
         else
         {
            SimObject *pm = manager->findObject(0x27c);
            SimObject *target = *(SimObject **) ((char *) pm + 0x68);
            Point3F pa(0, 0, 5.0f);
            Point3F pb(-6.0f, 40.0f, 2.0f);
            if (argc > 0 && argc != 1)
               pa.z = atof(argv[1]);
            if (argc > 2)
               pb.x = atof(argv[2]);
            if (argc > 3)
               pb.y = atof(argv[3]);
            if (argc > 4)
               pb.z = atof(argv[4]);
            SimCameraEasy *cam = (SimCameraEasy *) manager->findObject("easyCamera");
            if (target && cam)
            {
               if (id == 0x2c)
                  cam->startMode4(target, &pa, &pb);
               else
                  cam->startMode5(target, &pa, &pb);
               Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
            }
         }
         break;
      case 0x30:
         if (argc < 2)
            Console->printf("forceScope(%%object, [%timeoutTime])");
         else
         {
            SimNetObject *veh = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
            if (!veh)
               Console->printf("forceScope: can't find \"%s\"", argv[1]);
            else if (argc < 3)
               Object289::find(manager)->addSquadMember((Vehicle *) veh);
            else
               Object289::find(manager)->addSquadMember((Vehicle *) veh, (float) atof(argv[2]));
         }
         break;
      case 0x20:
         if (argc == 3)
         {
            SimNetObject *obj = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
            if (!obj)
               Console->printf("setVehicleRadarVisible: can't find \"%s\"", argv[1]);
            else
            {
               bool on = true;
               if (argv[2][0] == 'f' || argv[2][0] == 'F' || argv[2][0] == '0')
                  on = false;
               if (*(unsigned *) ((char *) obj + 0x48) & 0x200)
                  *(unsigned *) ((char *) obj + 0x5d4) = (on ? 2 : 0) | (*(unsigned *) ((char *) obj + 0x5d4) & ~2u);
            }
         }
         else
            Console->printf("setVehicleRadarVisible(%%object, true | false)");
         break;
      case 0x21:   // setCombatCamera(object0, object1, L | R, angle): SimCameraEasyEvent mode 1
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc == 5)
            {
               SimNetObject *o0 = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
               if (!o0)
                  Console->printf("setCombatCamera: \"%s\" is non-existent or non-net object", argv[1]);
               else
               {
                  SimNetObject *o1 = dynamic_cast<SimNetObject *>(manager->findObject(argv[2]));
                  if (!o1)
                     Console->printf("setCombatCamera: \"%s\" is non-existent or non-net object", argv[2]);
                  else
                  {
                     SimCameraEasyEvent ev;
                     ev.mode = 1;
                     ev.obj1 = o0;
                     ev.obj2 = o1;
                     ev.e4 = 0;
                     if (argv[3][0] == 'r' || argv[3][0] == 'R')
                        ev.e4 = 1;
                     ev.e8 = atof(argv[4]) * 0.017453292519943295;
                     postCameraEasyEvent(manager, ev);
                  }
               }
            }
            else
               Console->printf("setCombatCamera(object0, object1, L | R, angle");
         }
         else
            Console->printf("setCombatCamera: only on server");
         break;
      case 0x22:   // setDominantCamera(object0, object1, [ x, y, z ]): mode 2
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc < 3)
               Console->printf("setDominantCamera(object0, object1, [ x, y, z ]");
            else
            {
               SimNetObject *o0 = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
               if (!o0)
                  Console->printf("setDominantCamera: \"%s\" is non-existent or non-net object", argv[1]);
               else
               {
                  SimNetObject *o1 = dynamic_cast<SimNetObject *>(manager->findObject(argv[2]));
                  if (!o1)
                     Console->printf("setDominantCamera: \"%s\" is non-existent or non-net object", argv[2]);
                  else
                  {
                     SimCameraEasyEvent ev;
                     ev.mode = 2;
                     ev.obj1 = o0;
                     ev.obj2 = o1;
                     ev.pa.x = 0.0f;
                     ev.pa.y = -25.0f;
                     ev.pa.z = 12.0f;
                     if (argc > 3)
                        ev.pa.x = atof(argv[3]);
                     if (argc > 4)
                        ev.pa.y = atof(argv[4]);
                     if (argc > 5)
                        ev.pa.z = atof(argv[5]);
                     postCameraEasyEvent(manager, ev);
                  }
               }
            }
         }
         else
            Console->printf("setDominantCamera: only on server");
         break;
      case 0x23:   // setFlybyCamera(object, [ cameraOffsetX, Y, Z, objectOffsetX, Y, Z]): mode 4
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc < 2)
               Console->printf("setFlybyCamera(object, [ cameraOffsetX, Y, Z, objectOffsetX, Y, Z]");
            else
            {
               SimNetObject *o0 = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
               if (!o0)
                  Console->printf("setFlybyCamera: \"%s\" is non-existent or non-net object", argv[1]);
               else
               {
                  SimCameraEasyEvent ev;
                  ev.mode = 4;
                  ev.obj1 = o0;
                  ev.pb.x = -6.0f;
                  ev.pb.y = 40.0f;
                  ev.pb.z = 2.0f;
                  ev.pa.x = 0.0f;
                  ev.pa.y = 0.0f;
                  ev.pa.z = 5.0f;
                  if (argc > 2)
                     ev.pb.x = atof(argv[2]);
                  if (argc > 3)
                     ev.pb.y = atof(argv[3]);
                  if (argc > 4)
                     ev.pb.z = atof(argv[4]);
                  if (argc > 5)
                     ev.pa.x = atof(argv[5]);
                  if (argc > 6)
                     ev.pa.y = atof(argv[6]);
                  if (argc > 7)
                     ev.pa.z = atof(argv[7]);
                  postCameraEasyEvent(manager, ev);
               }
            }
         }
         else
            Console->printf("setFlybyCamera: only on server");
         break;
      case 0x24:   // setTowerCamera(object, cameraPositionX, Y, Z, [ objectOffsetX, Y, Z]): mode 5
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc < 5)
               Console->printf("setTowerCamera(object, cameraPositionX, Y, Z, [ objectOffsetX, Y, Z]");
            else
            {
               SimNetObject *o0 = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
               if (!o0)
                  Console->printf("setTowerCamera: \"%s\" is non-existent or non-net object", argv[1]);
               else
               {
                  SimCameraEasyEvent ev;
                  ev.mode = 5;
                  ev.obj1 = o0;
                  float x = atof(argv[2]);
                  float y = atof(argv[3]);
                  float z = atof(argv[4]);
                  ev.pb.x = x;
                  ev.pb.y = y;
                  ev.pb.z = z;
                  ev.pa.x = 0.0f;
                  ev.pa.y = 0.0f;
                  ev.pa.z = 5.0f;
                  if (argc > 5)
                     ev.pa.x = atof(argv[5]);
                  if (argc > 6)
                     ev.pa.y = atof(argv[6]);
                  if (argc > 7)
                     ev.pa.z = atof(argv[7]);
                  postCameraEasyEvent(manager, ev);
               }
            }
         }
         else
            Console->printf("setTowerCamera: only on server");
         break;
      case 0x25:   // setPlayerCamera: mode 6
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            SimCameraEasyEvent ev;
            ev.mode = 6;
            postCameraEasyEvent(manager, ev);
         }
         else
            Console->printf("setPlayerCamera: only on server");
         break;
      case 0x26:   // setOrbitCamera(object, [ distance, azimuthDegrees, incidenceDegrees ])
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc < 2)
               Console->printf("setOrbitCamera(object, [ distance, azimuthDegrees, incidenceDegrees ]) ");
            else
            {
               SimCameraOrbitEvent *ev = new SimCameraOrbitEvent;
               ev->obj = dynamic_cast<SimNetObject *>(manager->findObject(argv[1]));
               if (!ev->obj)
                  Console->printf("setOrbitCamera: \"%s\" is non-existent or non-net object", argv[1]);
               else
               {
                  if (argc < 3)
                     ev->p.x = 20.0f;
                  else
                     ev->p.x = atof(argv[2]);
                  if (argc < 4)
                     ev->p.y = 3.1415927f;
                  else
                     ev->p.y = atof(argv[3]) * 0.017453292519943295;
                  if (argc < 5)
                     ev->p.z = 0.349066f;
                  else
                     ev->p.z = atof(argv[4]) * 0.017453292519943295;
                  Object289::find(manager)->addSquadMember((Vehicle *) ev->obj);
                  ev->time = manager->getCurrentTime() + 0.25f;
                  ev->address.set(0x273);
                  manager->postEvent(ev);
               }
            }
         }
         else
            Console->printf("setOrbitCamera: only on server");
         break;
      case 0x27:   // cameraLockFocus(on)
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc < 2)
               Console->printf("cameraLockFocus(on);");
            else
            {
               bool on = true;
               if (argv[1][0] == 'f' || argv[1][0] == 'F' || argv[1][0] == '0')
                  on = false;
               PlayerManager *pm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
               for (PlayerRep **it = pm->clients.begin(); it != pm->clients.end(); it++)
               {
                  CameraLockEvent *ev = new CameraLockEvent;
                  ev->lockOn = on;
                  ev->flags |= 1;
                  ev->flags |= 8;
                  ev->address.set(0x275, (*it)->id);
                  manager->postEvent(ev);
               }
            }
         }
         else
            Console->printf("cameraLockFocus: only on server");
         break;
      case 0x32:   // dumpDamage(%vehicle)
         if (argc == 2)
         {
            SimObject *obj = manager->findObject(argv[1]);
            if (obj)
            {
               unsigned f = *(unsigned *) ((char *) obj + 0x48);
               if (f & 0x200)
               {
                  ((DamageDump *) ((char *) obj + 0x234))->dump(Console, obj->getManager());
                  return 0;
               }
            }
            Console->printf("dumpDamage(): \"%s\" is dead or doesn't exist", argv[1]);
         }
         else
            Console->printf("dumpDamage(%%vehicle)");
         break;
      case 0x31:   // getTargetId(%vehicle)
         if (argc == 2)
         {
            SimObject *obj = manager->findObject(argv[1]);
            if (obj)
            {
               unsigned f = *(unsigned *) ((char *) obj + 0x48);
               if (f & 0x200)
               {
                  char *target = *(char **) ((char *) obj + 0x604);
                  if (target)
                     sprintf(retBuf, "%d", *(int *) (target + 0x3c));
                  else
                     retBuf[0] = 0;
                  return retBuf;
               }
            }
            Console->printf("getTargetId(): \"%s\" is dead or doesn't exist", argv[1]);
         }
         else
            Console->printf("getTargetId(%%vehicle)");
         break;
      case 0x33:   // getTerrainHeight(x, y)
         sprintf(retBuf, "-999");
         if (argc == 3)
         {
            SimTerrain *terrain = (SimTerrain *) manager->findObject(8);
            Point2F pos;
            pos.x = atof(argv[1]);
            pos.y = atof(argv[2]);
            CollisionSurface info;
            if (terrain && terrain->getSurfaceInfo(pos, &info))
               sprintf(retBuf, "%f", info.position.z);
         }
         else
            Console->printf("getTerrainHeight(x, y) returns a negative value if no terrain at x,y");
         return retBuf;
      case 0x34:
         if (gFlag_74d85c)
         {
            Vehicle *player = findGhostPlayer(SimGame::get()->getManager(SimGame::CLIENT));
            if (player)
            {
               SimActionEvent ev;
               ev.action = 0x7a18e;
               player->baseActionEvent(&ev);
            }
         }
         break;
      case 0x36:   // cloneVehicle(%id), returns id of clone
         if (argc == 2)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (!veh)
               Console->printf("cloneVehicle(): unable to find \"%s\"", argv[1]);
            else
            {
               char tmpName[16];
               strcpy(tmpName, "temp\\temp.veh");
               Persistent::Base::Error err = veh->fileStore(tmpName, 0);
               if (err == 0)
               {
                  Persistent::Base *loaded = Persistent::Base::fileLoad(tmpName, &err);
                  if (err == 0)
                  {
                     Vehicle *clone = dynamic_cast<Vehicle *>(loaded);
                     if (clone)
                     {
                        WeaponList sel = veh->weapons->sel;    // the 13-byte selection copied (rep movsd + movsb)
                        clone->weapons->setSelection(&sel);
                        manager->addObject(clone);
                        sprintf(retBuf, "%d", clone->getId());
                        return retBuf;
                     }
                     Console->printf("cloneVehicle: \"%s\": ERROR CONSTRUCTING", argv[1]);
                  }
                  else
                     Console->printf("cloneVehicle: \"%s\": ERROR READING", argv[1]);
               }
               else
                  Console->printf("cloneVehicle: \"%s\": ERROR WRITING", argv[1]);
            }
         }
         else
            Console->printf("cloneVehicle(%%id), returns id of clone");
         break;
      case 0x35:   // dataDump([fileName])
      {
         char fname[16];
         if (argc < 2)
            strcpy(fname, "dataDump.txt");
         else
            strcpy(fname, argv[1]);
         FileWStream fs(fname, true);
         if (fs.getStatus() == 0)
         {
            char line[0x200];
            int lines = 1;
            sprintf(line, "Id\tDescription\tTech Level\r\n");
            fs.write(strlen(line), line);
            for (int i = 0; i < gDumpA.size(); i++, lines++)
            {
               sprintf(line, "v.%d\t%s\t%d\r\n", gDumpA[i]->id4, SimTagDictionary::getString(manager, gDumpA[i]->tag10), gDumpA[i]->i64);
               fs.write(strlen(line), line);
            }
            for (int j = 0; j < gDumpB.size(); j++, lines++)
            {
               sprintf(line, "w.%d\t%s\t%d\r\n", gDumpB[j]->id0, SimTagDictionary::getString(manager, gDumpB[j]->tagA0), gDumpB[j]->i4);
               fs.write(strlen(line), line);
            }
            for (int k = 0; k < gDumpC.size(); k++, lines++)
            {
               sprintf(line, "c.%d\t%s\t%d\r\n", gDumpC[k]->id0, SimTagDictionary::getString(manager, gDumpC[k]->tagAC), gDumpC[k]->i10);
               fs.write(strlen(line), line);
            }
            Console->printf("%s: %d lines", fname, lines);
         }
         else
            Console->printf("error opening \"%s\"", fname);
      }
         break;
      case 0x37:   // localNavIgnoreObject(%object)
         if (!gFlag_74d85c)
            Console->printf("ERROR --- localNavIgnoreObject: single player only");
         else if (argc == 2)
         {
            SimObject *obj = manager->findObject(argv[1]);
            if (!obj)
               Console->printf("ERROR --- localNavIgnoreObject: \"%s\" not found", argv[1]);
            else
               sub_42d880(obj);
         }
         else
            Console->printf("localNavIgnoreObject(%object);");
         break;
      case 0x3a:   // getVehicleTechBase(%vehicleId)
         if (argc == 2)
         {
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            retBuf[0] = 'O';
            retBuf[1] = 0;
            if (veh && *(char **) ((char *) veh + 0x204))
            {
               switch (*(int *) (*(char **) ((char *) veh + 0x204) + 8))
               {
                  case 1: retBuf[0] = 'C'; break;
                  case 2: retBuf[0] = 'H'; break;
                  case 4: retBuf[0] = 'M'; break;
                  case 7: retBuf[0] = 'A'; break;
               }
            }
            return retBuf;
         }
         Console->printf("getVehicleTechBase(%vehicleId)");
         break;
      case 0x38:   // localNavIgnoreEverything(%object, t/f)
         if (!gFlag_74d85c)
            Console->printf("ERROR --- localNavIgnoreEverything: single player only");
         else if (argc == 3)
         {
            SimObject *obj = manager->findObject(argv[1]);
            Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
            if (!veh)
               Console->printf("ERROR --- localNavIgnoreEverything: no vehicle \"%s\" found", argv[1]);
            else if (*(char **) ((char *) veh + 0x2f4))
            {
               char c = argv[2][0];
               if (c == 'f' || c == 'F' || c == '0')
                  *(*(char **) ((char *) veh + 0x2f4) + 8) = 0;
               else
                  *(*(char **) ((char *) veh + 0x2f4) + 8) = 1;
               sub_42d880(obj);
            }
         }
         else
            Console->printf("localNavIgnoreEverything(%object, t/f); causes %object to ignore all obsticles");
         break;
      case 0x3b:   // violate(%vehicle)
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (argc == 2)
            {
               SimObject *obj = manager->findObject(argv[1]);
               Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(argv[1]));
               if (!veh)
                  Console->printf("ERROR --- VIOLATE only works on vehicles");
               else
                  ((Vehicle *) obj)->clearAmmo(0, 0);   // retail passes only `this` (eax) = the first findObject result; the (int,int) of vehicle_p.h is a guess
            }
            else
               Console->printf("violate(%vehicle); causes %vehicle to shutdown, lose ammo, and other bad stuff");
         }
         else
            Console->printf("violate must be called from server");
         break;
   }
   return 0;
}
