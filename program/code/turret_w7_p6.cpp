// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x4461e0 sub_4461e0 (400 B; the name turret_q3.cpp calls it by, GUESS name loadFireNet 0.3; the Turret twin of Vehicle::loadFireAI 0x47c9d8, vehicle_p2a.cpp)).
// Loads the Bayes net named by the string for every mount and binds its state names to the mount record: "Range", "Weapon Lock", "Weapon Ready",
// "Fire" (the slot's floats at +0x10, +0x14, +0x18, +0x1c) and "Turret Lock" (the Turret's float at +0x102c). The strings follow the earlier Turret literals in the retail data (0x6b9964..).
#include "turret_w7_p.h"
#include "BayesNet.h"

// the manager's resource manager (the same inline helper as in vehicle_p2a.cpp)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x4461e0
bool Turret::sub_4461e0(char *name)
{
   ResourceManager *rm = getResourceManager(manager);
   if (rm)
   {
      Resource<BayesNet> res = rm->load(name, true);
      if (res.operator bool())
      {
         bool ok = true;
         for (int i = 0; ok && i < def->mountCount; i++)
         {
            delete slots[i].net;
            slots[i].net = new BayesNetInstance(res);
            ok &= (slots[i].net != 0);
            ok &= slots[i].net->registerStateVariable("Range", &slots[i].readiness);
            ok &= slots[i].net->registerStateVariable("Weapon Lock", &slots[i].cooldownOk);
            ok &= slots[i].net->registerStateVariable("Weapon Ready", &slots[i].ready);
            ok &= slots[i].net->registerStateVariable("Fire", &slots[i].fireProb);
            ok &= slots[i].net->registerStateVariable("Turret Lock", &turretLock);
         }
         return ok;
      }
   }
   return false;
}
