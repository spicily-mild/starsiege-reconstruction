// Reconstruction (Starsiege-only; run "inputconfigp" 2026-11-27). The file name is the run's assigned name: this is a PARTIAL file
// File name thermalDiffuser_p1.cpp: GUESS (0.3), after code_analysis_names "vehicle+0x3FC (thermal diffuser)" (sources.py ToggledSystem); was inputConfigPlugin_p3.cpp (the run's assigned name, 2026-11-27).
// (a contiguous run of two functions) of the 1999 ToggledSystem file (its name is unknown; GUESS "toggledSystem.cpp", confidence 0.2).
// Retail 1.000 _TEXT 0x40eabc-0x40eb40 (the constructor 0x40eabc and ToggledSystem::setActive 0x40eae0); no data (the 1e11 limit is
// an immediate push).
// The 0xc4-byte records are MountableDefinition-shaped (recon/include/shieldState.h: new(0xc4), +0x24 = 0, +0xb0 = 1, the 1.004 RTTI
// names ShieldDefinition etc.); this system's definition class name in 1.004 was not checked (report).
// File bounds (evidence from the retail exe): the ToggledSystem file runs 0x40eabc-0x40eec8: it starts after the ProbeA file's last inline
// getter 0x40eaa0 (that file, 0x40e5ac-0x40eabc, ends with its static pair 0x40e970/0x40e990 and the communal SimContainer query-list
// helpers 0x40e9a0-0x40ea74, which 0x40eb40 here reuses) and ends with its own static pair 0x40ee80/0x40eea0 (a Vector of 0xc4-byte
// records at BSS 0x71dc28, a Random at 0x71dc38 seeded 0x8377); 0x40eec8 starts the next file (another 0x14-byte system, 0x40f000).
// The rest of the file (0x40eb40 the 616-byte tick, 0x40eda8 setData, 0x40edf4 the record lookup/creation, the static pair) is NOT
// written here (see the run report).
// Layout of ToggledSystem (0x18 B, Vehicle +0x3fc; retail evidence): the constructor 0x40eabc clears +0x10, +0x14, +0, sets +1 = 1, clears
// +8, +4, +0xc; setActive tests +0 against the argument, reads the record +0x10 (its +0xbc is the energy rate passed to the reactor), passes
// &+4 and &+1 to the reactor attach 0x54ce24 and &+4 to the detach 0x54cea4; 0x40eb40 adds the time step to the float +8 and compares
// a vehicle's team with +0xc; 0x40eda8 sets +0x10 = the record found by id and +0x14 = its second argument.
// sources.py ToggledSystem: recon/include/vehicle_p.h declares `struct ToggledSystem` (on +0, q10 +0x10, r14 +0x14, setActive(bool, Obj9c8*),
// the name and signature the swapped vehicle files call; retail RTTI-less name from code_analysis_names, confidence 45). The struct is
// declared with the full layout in vehicle_p.h (2026-11-27).
// Names: ToggledSystem, setActive are the tables' names (confidence 0.45); every field name is a GUESS (0.2).
// The reactor calls use recon/include/shieldState.h's ShieldEffectList::add/remove (0x54ce24/0x54cea4), the names the swapped
// shieldState_p5 calls, so each address keeps one name (Weapon_c.cpp's unswapped reactorAttach/reactorDetach are the same functions).

#include "vehicle_p.h"                           // ProbeA / ToggledSystem / ShieldEffectList (Obj9c8): the layouts are there now (2026-11-27)
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"

// 2026-11-28: the file opens with the short header helper chain "A D E" at 0x40ea60-0x40eabc (92 B: the probe of +0 -> +0x154, then the
// pair on && +0x14->+0x1c > 0 / +0x10 ? +0x10->+0xc0 : 0, the same bytes as the full set's A D E; D and E read exactly this
// class's fields r14/q10, so they are probably its inline getters). Retail places it directly before the constructor, as the
// 114 full sets open their files (helperSet.inl, HELPERSET_ADE; workaround W-054). This moves the file's start from 0x40eabc.
#define HELPERSET_ADE
namespace hs40ea60 {
#include "helperSet.inl"
}
#undef HELPERSET_ADE

ToggledSystem::ToggledSystem()                   // 0x40eabc
{
   q10 = 0;
   r14 = 0;
   this->on = false;
   ready = true;
   timer = 0;
   drain = 0;
   owner = 0;
}

void ToggledSystem::setActive(bool on, Obj9c8 *reactor)     // 0x40eae0
{
   if (!reactor)
      this->on = on;
   else if (this->on != on && q10)
   {
      if (this->on)
         reactor->remove(&drain);
      if (on)
      {
         reactor->add(&drain, &ready, 1e11f, q10->energyRate);   // register convention: stack arguments go left to right
         ready = true;
      }
      this->on = on;
   }
}
