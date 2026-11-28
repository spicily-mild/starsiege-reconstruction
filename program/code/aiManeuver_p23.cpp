// Reconstruction (partial file p23 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a0f4. GUESS name 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence. Constants: 0x42a1d8 = 0.01f, 0x42a1dc = 1.0f.
// sources.py HercDefinition: PlayerManager.cpp has the retail RTTI facts (VehicleDefinition 392 B, HercDefinition 424 B): see aiManeuver_p.h.
#include "aiManeuver_p.h"

// 0x42a0f4 (GUESS 0.2: attach to a vehicle (+0xc), note +0x10 and the flag +0x14, and derive six limits (+0x18..+0x30) from the Herc definition
// of the vehicle (others: defaults), then a speed ratio (+0x38), the definition's +0x78 (+0x3c) and their product (+0x40))
void Navigator::sub_42a0f4(Vehicle *v, bool b, int x)
{
   vehicle = v;
   unk10 = x;
   unk14 = b;
   VehicleDefinition *def = vehicle->def;
   HercDefinition *herc = dynamic_cast<HercDefinition *>(def);
   if (herc)
   {
      float s = herc->f7c;
      f18 = (herc->f18c - 0.01f) / s;
      f1c = (herc->f190 - 0.01f) / s;
      f20 = 1.0f;
      f28 = -1.0f;
      f2c = -1.0f;
      f30 = -1.0f;
   }
   else
   {
      f18 = 0.35f;
      f1c = 0.7f;
      f20 = 1.0f;
      f28 = -0.35f;
      f2c = -0.7f;
      f30 = -1.0f;
   }
   f24 = 1.0f;
   f34 = -1.0f;
   f38 = 1.0f / def->f7c;
   f3c = def->f78;
   f40 = f3c * f38;
}
