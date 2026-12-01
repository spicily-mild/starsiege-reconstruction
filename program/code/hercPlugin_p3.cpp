// Reconstruction (draft, hercplugin2 run 2026-11-30): HercPlugin::consoleCallback, retail 1.000 0x4a5268-0x4a8eb0 (15,432 B, 47 cases; the ids
// are the ones HercPlugin::init registers). Cases are written in retail address order (the order of the 1999 source), which is NOT the id order:
// 0x19 0x18 0x17 0x10 0x11 8 0xa 9 0xe 0x14 0x16 0x12 0x13 0x15 0x2e 0x1c 0x1d 0x1a 0x1b 0x1e 0x1f 0x28 0x2b 0x29/2a 0x2c/2d 0x30 0x20 0x21 0x22
// 0x23 0x24 0x25 0x26 0x27 0x32 0x31 0x33 0x34 0x36 0x35 0x37 0x3a 0x38 0x3b (jump table 0x4a52ec, 0x34 entries).
// Calling convention: __fastcall (eax this, edx id, ecx argc, argv on the stack). Managers: SimGame::getManager(2) = the client's (it holds the
// MissionEditor object), getManager(1) = the server's (object names are looked up there).
#include "hercPlugin_p.h"
#include "vehicle_p.h"
#include "simSetIterator.h"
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
            if (!slaveObj)
               console->printf(avar("SetHercOwner: Herc not found %s", argv[1]));
            else
            {
               SimSet *slaveSet = dynamic_cast<SimSet *>(slaveObj);
               Vehicle *slave = dynamic_cast<Vehicle *>(slaveObj);
               SimSet *ownerSet = 0;
               Vehicle *owner = 0;
               bool add = argc != 4;
               SimObject *ownerObj = 0;
               if (stricmp(argv[2], "0"))
                  ownerObj = serverManager->findObject(argv[2]);
               if (ownerObj)
               {
                  ownerSet = dynamic_cast<SimSet *>(ownerObj);
                  owner = dynamic_cast<Vehicle *>(ownerObj);
               }
               if (!slaveSet)
               {
                  if (!ownerSet)
                  {
                     if (!owner)
                        slave->addIgnoredId(0);
                     else if (add)
                        slave->addIgnoredId(owner->getId());
                     else
                        slave->removeIgnoredId(owner->getId());
                  }
                  else
                  {
                     for (SimSet::iterator i = ownerSet->begin(); i != ownerSet->end(); i++)
                        if (add)
                           slave->addIgnoredId((*i)->getId());
                        else
                           slave->removeIgnoredId((*i)->getId());
                  }
               }
               else
               {
                  for (SimSet::iterator s = slaveSet->begin(); s != slaveSet->end(); s++)
                  {
                     if (!ownerSet)
                     {
                        Vehicle *sv = dynamic_cast<Vehicle *>(*s);
                        if (!owner)
                        {
                           if (sv)
                              sv->addIgnoredId(0);
                        }
                        else if (sv)
                        {
                           if (add)
                              sv->addIgnoredId(owner->getId());
                           else
                              sv->removeIgnoredId(owner->getId());
                        }
                     }
                     else
                     {
                        for (SimSet::iterator o = ownerSet->begin(); o != ownerSet->end(); o++)
                        {
                           Vehicle *sv = dynamic_cast<Vehicle *>(*s);
                           if (sv)
                           {
                              if (add)
                                 sv->addIgnoredId((*o)->getId());
                              else
                                 sv->removeIgnoredId((*o)->getId());
                           }
                        }
                     }
                  }
               }
            }
         }
         else
            console->printf("SetHercOwner(%%slaveId, %%ownerId); // id's may be group's");
         break;
      case 0x17:   // setTurretOwner(slaveId, ownerId): the slave is a turret (or a set of them), the owner a vehicle (or a set)
         if (argc >= 3)
         {
            SimObject *slaveObj = serverManager->findObject(argv[1]);
            if (!slaveObj)
               console->printf(avar("SetTurretOwner: Herc not found %s", argv[1]));
            else
            {
               SimSet *slaveSet = dynamic_cast<SimSet *>(slaveObj);
               Turret *slave = dynamic_cast<Turret *>(slaveObj);
               SimSet *ownerSet = 0;
               Vehicle *owner = 0;
               bool add = argc != 4;
               SimObject *ownerObj = 0;
               if (stricmp(argv[2], "0"))
                  ownerObj = serverManager->findObject(argv[2]);
               if (ownerObj)
               {
                  ownerSet = dynamic_cast<SimSet *>(ownerObj);
                  owner = dynamic_cast<Vehicle *>(ownerObj);
               }
               if (!slaveSet)
               {
                  if (!ownerSet)
                  {
                     if (!owner)
                        slave->addOwnerId(0);
                     else if (add)
                        slave->addOwnerId(owner->getId());
                     else
                        slave->removeOwnerId(owner->getId());
                  }
                  else
                  {
                     for (SimSet::iterator i = ownerSet->begin(); i != ownerSet->end(); i++)
                        if (add)
                           slave->addOwnerId((*i)->getId());
                        else
                           slave->removeOwnerId((*i)->getId());
                  }
               }
               else
               {
                  for (SimSet::iterator s = slaveSet->begin(); s != slaveSet->end(); s++)
                  {
                     if (!ownerSet)
                     {
                        Turret *sv = dynamic_cast<Turret *>(*s);
                        if (!owner)
                        {
                           if (sv)
                              sv->addOwnerId(0);
                        }
                        else if (sv)
                        {
                           if (add)
                              sv->addOwnerId(owner->getId());
                           else
                              sv->removeOwnerId(owner->getId());
                        }
                     }
                     else
                     {
                        for (SimSet::iterator o = ownerSet->begin(); o != ownerSet->end(); o++)
                        {
                           Turret *sv = dynamic_cast<Turret *>(*s);
                           if (sv)
                           {
                              if (add)
                                 sv->addOwnerId((*o)->getId());
                              else
                                 sv->removeOwnerId((*o)->getId());
                           }
                        }
                     }
                  }
               }
            }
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
   }
   return 0;
}
