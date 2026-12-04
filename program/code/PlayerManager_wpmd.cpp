// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): PlayerManager::setPlayerVehicle 0x420778 (retail name).
// NOT swapped: compile and per-function diff only. Layout as in PlayerManager_wpma.cpp. Other names are GUESSES (confidence in
// each comment); the Vehicle, Herc and Tank declarations are stubs with only what this function touches (offsets from retail).
#include "simBase.h"
#include "tVector.h"

// reconstruction (retail RTTI: VehicleDefinition 392 B, HercDefinition / TankDefinition 424 B, both derived from it)
class VehicleDefinition
{
public:
   int id;                               // +4 (compared by findVehicleDefinition; GUESS 0.4)
   virtual ~VehicleDefinition();
};
class HercDefinition : public VehicleDefinition {};
class TankDefinition : public VehicleDefinition {};
extern VehicleDefinition *findVehicleDefinition(int id);   // 0x4670c0 (looks the id up in a definition list; GUESS 0.4)

class Vehicle : public SimObject         // retail RTTI: Vehicle (stub)
{
public:
   char pad04c[0x200 - 0x4c];
   int definitionId;                     // +0x200 (GUESS 0.3)
   char pad204[0x314 - 0x204];
   int ownerManagerId;                   // +0x314 (GUESS 0.3)
   void setOwner(int id) { ownerManagerId = id; }   // inline: retail loads the id into eax (GUESS 0.3)
   char pad318[0x430 - 0x318];
   bool unknown430;                      // +0x430
   char pad431[0x9b8 - 0x431];
   bool unknown9b8;                      // +0x9b8
   void setPilotId(int value);           // 0x47b0a8 (was unknown47b0a8 (stand-in), 2026-12-04; vehicle_p2ha.cpp)
   void saveToMemory(char **data, int *size);   // 0x479468 (retail name)
};
class Herc : public Vehicle              // retail RTTI: Herc 3360 B (stub)
{
public:
   char padHerc[3360 - 0x9bc];               // the stub ends at 0x9b9, padded to 0x9bc
   Herc(int definitionId, int unknown);  // 0x49adf4
};
class Tank : public Vehicle              // retail RTTI: Tank 3312 B (stub)
{
public:
   char padTank[3312 - 0x9bc];
   Tank(int definitionId, int unknown);  // 0x42edd4
};
extern Vehicle *loadVehicleFromMemory(int size, const void *data);           // 0x467da0 (retail name)
extern void configureVehicle(SimManager *manager, Vehicle *vehicle, bool flag);   // 0x4eedb4 (GuiVehCustController file; GUESS 0.2)

class PlayerSelectVehicleEvent : public SimEvent
{
public:
   char pad[0x2c - sizeof(SimEvent)];
   PlayerSelectVehicleEvent(int destManagerId, int vehicle, const void *data, int size);   // 0x4212c8
};

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   struct PlayerRep
   {
      int id;                            // +0
      char pad04[0xc0 - 0x04];
      int vehicleDefinition;             // +0xc0 (GUESS 0.4)
      char padC4[0xdc - 0xc4];
      int vehicleDataSize;               // +0xdc (GUESS 0.5)
      char *vehicleData;                 // +0xe0 (GUESS 0.5: the saved vehicle, sent in PlayerSelectVehicleEvent)
   };
   char pad4c[0x468 - 0x4c];
   Vector<PlayerRep *> clients;          // +0x468

   PlayerRep *findClient(int id);        // 0x41d760
   void wait_420640(int id);             // 0x420640 (PlayerManager_wpmt.cpp)
   void setPlayerVehicle(const void *data, int size, int playerId);   // 0x420778 (retail name; parameters GUESS)
};

bool factoryVehOnly = false;             // 0x6b76bc: ESCSDelegate::onAdd sets it from $server::FactoryVehOnly (name GUESS 0.6)

// reconstruction (retail 1.000, 0x420778, 620 B; retail name). Keeps a player's saved vehicle: on the server with
// $server::FactoryVehOnly set it builds the vehicle (Herc or Tank by its definition) and saves it again, else it copies the data; then the
// server sends it to every client.
void PlayerManager::setPlayerVehicle(const void *data, int size, int playerId)
{
   PlayerRep *pr = findClient(playerId);
   if (!pr)
      return;
   pr->vehicleDataSize = 0;
   delete [] pr->vehicleData;
   pr->vehicleData = NULL;
   if (size)
   {
      Vehicle *vehicle = loadVehicleFromMemory(size, data);
      if (vehicle)
      {
         pr->vehicleDefinition = vehicle->definitionId;
         delete vehicle;
         vehicle = NULL;
         if (manager->isServer() && factoryVehOnly)
         {
            VehicleDefinition *def = findVehicleDefinition(pr->vehicleDefinition);
            HercDefinition *herc = dynamic_cast<HercDefinition *>(def);
            TankDefinition *tank = dynamic_cast<TankDefinition *>(def);
            if (herc)
               vehicle = new Herc(herc->id, 0);
            else if (tank)
               vehicle = new Tank(tank->id, 0);
            if (vehicle)
            {
               int newSize;
               vehicle->unknown430 = true;
               vehicle->unknown9b8 = true;
               vehicle->setPilotId(-1);
               vehicle->setOwner(manager->getId());
               manager->addObject(vehicle);
               configureVehicle(manager, vehicle, true);
               vehicle->saveToMemory(&pr->vehicleData, &newSize);
               pr->vehicleDataSize = newSize;
               manager->deleteObject(vehicle);
            }
         }
         else
         {
            pr->vehicleDataSize = size;
            pr->vehicleData = new char[size];
            memcpy(pr->vehicleData, data, size);
         }
      }
   }
   if (manager->isServer())
   {
      for (int i = 0; i < clients.size(); i++)
      {
         PlayerRep *dest = clients[i];
         PlayerSelectVehicleEvent *ev = new PlayerSelectVehicleEvent(dest->id, pr->id, pr->vehicleData, pr->vehicleDataSize);
         manager->postCurrentEvent(ev);
      }
   }
   else
      wait_420640(pr->id);
}
