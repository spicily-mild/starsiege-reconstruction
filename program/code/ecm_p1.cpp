// Reconstruction (Starsiege-only; run "inputconfigp" 2026-11-27). The file name is the run's assigned name: this is a PARTIAL file
// File name ecm_p1.cpp: GUESS (0.3), after code_analysis_names "vehicle+0x3E4 ECM" (sources.py ProbeA / ToggledSystem); was inputConfigPlugin_p2.cpp (the run's assigned name, 2026-11-27).
// (a contiguous run of two functions) of the 1999 file of the system at Vehicle +0x3e4 (vehicle_p.h ProbeA; the tables call it the
// ECM, code_analysis_names "vehicle+0x3E4 ECM", confidence 0.45; the file name is unknown).
// Retail 1.000 _TEXT 0x40e5ac-0x40e630 (the constructor 0x40e5ac and sub_40e5d0, the twin of ToggledSystem::setActive); no data.
// File bounds (evidence from the retail exe): this file runs 0x40e5ac-0x40eabc: after the previous file's type descriptor 0x40e4dc and
// the event-class destructor 0x40e534 (that file's _DATA 0x6b580c-0x6b5840 is the event vtable, whose last slot is 0x40e534), it holds
// the constructor, sub_40e5d0, the 616-byte tick 0x40e630, setData 0x40e898, the record lookup/creation 0x40e8e4 (new 0xc4), the static
// pair 0x40e970/0x40e990 (a Vector at BSS 0x71d81c, a Random at 0x71d82c seeded 0x8377), the communal SimContainer query-list helpers
// 0x40e9a0-0x40ea5c (RVectorAlloc getArray/release/resize); the three inline getters 0x40ea60/0x40ea78/0x40eaa0 are the "A D E" chain
// that opens the ToggledSystem file (2026-11-28: read as its head, thermalDiffuser_p1.cpp), so this file runs 0x40e550-0x40ea60 (the
// ToggledSystem file's code is a byte twin of this one). Only the first two functions are written here.
// Layout (0x18 B, retail evidence): as ToggledSystem (see thermalDiffuser_p1.cpp) except the constructor clears +4 before +8.
// sources.py ProbeA: recon/include/vehicle_p.h declares `struct ProbeA` (on +0, q10 +0x10, r14 +0x14, sub_40e5d0(bool, Obj9c8*) that the
// swapped vehicle files call). The full layout is in vehicle_p.h now (2026-11-27).
// Every field name is a GUESS (0.2). The reactor calls use shieldState.h's ShieldEffectList::add/remove (one name per address; see p3).

#include "vehicle_p.h"                           // ProbeA / ToggledSystem / ShieldEffectList (Obj9c8): the layouts are there now (2026-11-27)
#include <timer.h>
#include "taggedClassESDestroyEvent_p.h"

// 2026-11-28: the file opens with the short header helper chain "A D E" at 0x40e550-0x40e5ac (92 B: the probe of +0 -> +0x154, then the
// pair on && +0x14->+0x1c > 0 / +0x10 ? +0x10->+0xc0 : 0, the same bytes as the full set's A D E; D and E read exactly this
// class's fields r14/q10, so they are probably its inline getters). Retail places it directly before the constructor, as the
// 114 full sets open their files (helperSet.inl, HELPERSET_ADE; workaround W-054). This moves the file's start from 0x40e5ac.
#define HELPERSET_ADE
namespace hs40e550 {
#include "helperSet.inl"
}
#undef HELPERSET_ADE

ProbeA::ProbeA()                                 // 0x40e5ac
{
   q10 = 0;
   r14 = 0;
   this->on = false;
   ready = true;
   drain = 0;
   timer = 0;
   owner = 0;
}

void ProbeA::sub_40e5d0(bool on, Obj9c8 *reactor)     // 0x40e5d0 (vehicle_p.h name; GUESS meaning: setActive, 0.5)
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
