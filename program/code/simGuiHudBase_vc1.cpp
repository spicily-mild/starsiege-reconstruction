// Reconstruction (part vc1 of the HudMapView file, Starsiege-only; retail 1.000 0x50e500-0x50e648: fill the sensor range (+0x3c) and the name (+0x20) of a map icon; 161st run bf_hudbase_a). GUESS names 0.2.
// 0x50e500 (this = the map in eax, unused; edx = Icon *, ecx = the object, stack byte = team): a turret (flags +0x48 bit 0x800000) gets the range of its sensor at +0xea0
// (limited by the float at +0xffc), any other object is cast to Vehicle: the range of its sensor at +0xa64 limited by the pilot's activateDist (+0x9c4 -> +0xfc);
// both times scaled by two constants (0x50e640, 0x50e644); for a vehicle the name (Vehicle::sub_46fca4 with the team) is put in the string table.
#include "code/hudHover_p.h"
#include "vehicle_p.h"
#include "turret_p.h"
#include "sensor.h"
#include "stringTable.h"

namespace SimGui
{

void iconRange(HudMapView *map, HudMapIcon *icon, SimObject *obj, unsigned char team);   // 0x50e500 (GUESS 0.2)

struct RangeSensor : public Sensor { float sub_54d6ac(); };   // 0x54d6ac (the sensor's range, returned in ST0; GUESS 0.2)
struct RangeObj : public SimObject { char pad[0x48 - sizeof(SimObject)]; BitSet32 flags48; };   // +0x48 (the flag word NavTarget calls flags48)
struct RangeTurret : public Turret { float rangeCap() { return *(float *)((char *)this + 0xffc); } };

// 176th, workaround W-070: the file-static is declared extern so this part does not define it; retail keeps it in the file's _DATA at
// 0x6dd775 (mid-dword, after the HudBase vtable block), which no swapped part owns yet; the relink binds the name at its fixup site.
// Make it `static bool mapCheat;` again when the file's data owner goes in. Same code either way.
extern bool mapCheat;   // 0x6dd775 ($Gui::MapCheat, set by 0x50e8ec); was: static bool mapCheat;
static inline float scaleRange(float v) { v *= 0.0001220703125f; v *= 1024.0f; return v; }

void iconRange(HudMapView *map, HudMapIcon *icon, SimObject *obj, unsigned char team)
{
   BitSet32 fl = ((RangeObj *)obj)->flags48;
   if (fl & 0x800000)
   {
      RangeTurret *rt = reinterpret_cast<RangeTurret *>(dynamic_cast<Turret *>(obj));   // retail pushes the Turret descriptor 0x4472f8
      float r = ((RangeSensor *)&rt->sensor)->sub_54d6ac();
      if (r > rt->rangeCap())
         r = rt->rangeCap();
      *(float *)&icon->pad3c = scaleRange(r);
   }
   else
   {
      Vehicle *v = dynamic_cast<Vehicle *>(obj);
      float r = ((RangeSensor *)&v->sensor)->sub_54d6ac();
      if (v->obj9c4 && v->obj9c4->activateDist < r)
         r = v->obj9c4->activateDist;
      *(float *)&icon->pad3c = scaleRange(r);
      const char *nm = (const char *)v->sub_46fca4(mapCheat ? icon->kind : team);
      if (nm)
         icon->visible = (Int32)stringTable.insert(nm, false);
   }
}

}
