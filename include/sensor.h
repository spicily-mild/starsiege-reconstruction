// Reconstruction (retail 1.000), Starsiege-only: Sensor, the vehicle's sensor object (Vehicle +0xa64, Turret +0xea0). Not a 1999 header:
// the 1999 file is unknown. The class NAME is verified from retail RTTI (tpid 0x407e64 "Sensor", 68 B = 0x44, no vtable; tpid 0x407c68
// "Vector<Sensor::Blip>", 16 B = the contact list at +0x24, so Blip is a nested class). Unrelated to the Tribes/fork Sensor (a StaticBase).
// Layout evidence: constructor 0x54d550 (builds +0x10 with 0x55dd74/0x55dd84, the Vector at +0x24 with 0x47a4ec growth 5; stores
// +0 = 0, +4 = 0, +8 = 1.0, +0xc = 1.0, byte +0x20 = 0, byte +0x34 = 0, +0x38 = +0x3c = 0); setter 0x54d5bc (+4 = on, clears the contact
// count +0x24, byte +0x20 = 1, calls 0x54de90); getter 0x54d5d0 (+4). The Turret constructor 0x442b45 builds it at +0xea0 and the next
// member at +0xee4 (lead's retail read, 2026-11-24, workarounds.csv W-004). Member names other than the class and Blip are GUESSES.
// was struct Part60 (vehicle_p.h, 0x5c B: it also held the two members that follow it in Vehicle, C44 at +0x44 and a PartBC at +0x4c)
// and the turret_p.h stand-in of the same name (0x94 B of padding): placeholder_names.csv.
#ifndef _SENSOR_H_
#define _SENSOR_H_
#include <bitset.h>
#include <m_point.h>

class Vehicle;

class Sensor
{
public:
   // one contact (0x20 B; was struct SensorEntry, veh8 GUESS 0.3 for the members)
   struct Blip { char pad00[0x10]; BitSet32 type; /* +0x10 */ int id; /* +0x14 the object id */ unsigned char team; /* +0x18 */ char pad19[0x20 - 0x19]; };
   // Vector<Sensor::Blip> (retail RTTI) with the plain Vector layout (count, max, block, array at +0xc); kept a constructor-less stand-in
   // (was struct SensorList) so that the classes that embed Sensor stay as trivial as the matched code needs (workarounds.csv W-015)
   struct BlipList { int count; int max; void *block; Blip *array; Blip *begin() { return array; } Blip *end() { return array + count; } int size() { return count; } };

   char     pad00[8];
   float    sensorRange;          // +8 (Vehicle +0xa6c; veh8 GUESS 0.3: clamped to 0.01..1 when read from $hudPref::sensorRange)
   char     pad0c[0x24 - 0xc];
   BlipList contacts;             // +0x24 (Vehicle +0xa88; Turret +0xec4)
   char     queryCopy;            // +0x34 (Turret +0xed4: Turret slot 66 0x443441 copies its +0x360 here after calling 0x54d5bc; GUESS name 0.2)
   char     pad35[0x44 - 0x35];

   int  sub_54d5d0();                                             // 0x54d5d0 (the value at +4: sensor active)
   void sub_54d5bc(int on);                                       // 0x54d5bc (veh8 GUESS 0.2: the setter of sub_54d5d0's value)
   void sub_54de0c(int a, int b);                                 // 0x54de0c
   void sub_54d938(Vehicle *v, char zero, Point3F pos, float dt); // 0x54d938 (veh3 GUESS 0.2; the position is passed by value, then the step time)
};
typedef Sensor::Blip     SensorEntry;   // the old names, kept for the vehicle files' loops
typedef Sensor::BlipList SensorList;

#endif
