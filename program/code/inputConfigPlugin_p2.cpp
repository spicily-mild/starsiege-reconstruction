// Reconstruction (Starsiege-only; run "inputconfigp" 2026-11-27). The file name is the run's assigned name: this is a PARTIAL file
// (a contiguous run of two functions) of the 1999 file of the system at Vehicle +0x3e4 (vehicle_p.h ProbeA; the tables call it the
// ECM, code_analysis_names "vehicle+0x3E4 ECM", confidence 0.45; the file name is unknown).
// Retail 1.000 _TEXT 0x40e5ac-0x40e630 (the constructor 0x40e5ac and sub_40e5d0, the twin of ToggledSystem::setActive); no data.
// File bounds (evidence from the retail exe): this file runs 0x40e5ac-0x40eabc: after the previous file's type descriptor 0x40e4dc and
// the event-class destructor 0x40e534 (that file's _DATA 0x6b580c-0x6b5840 is the event vtable, whose last slot is 0x40e534), it holds
// the constructor, sub_40e5d0, the 616-byte tick 0x40e630, setData 0x40e898, the record lookup/creation 0x40e8e4 (new 0xc4), the static
// pair 0x40e970/0x40e990 (a Vector at BSS 0x71d81c, a Random at 0x71d82c seeded 0x8377), the communal SimContainer query-list helpers
// 0x40e9a0-0x40ea74 (RVectorAlloc getArray/release/resize) and three inline getters 0x40ea64/0x40ea78/0x40eaa0; 0x40eabc starts the
// ToggledSystem file (inputConfigPlugin_p3.cpp), whose code is a byte twin of this one. Only the first two functions are written here.
// Layout (0x18 B, retail evidence): as ToggledSystem (see inputConfigPlugin_p3.cpp) except the constructor clears +4 before +8.
// sources.py ProbeA: recon/include/vehicle_p.h declares `struct ProbeA` (on +0, q10 +0x10, r14 +0x14, sub_40e5d0(bool, Obj9c8*) that the
// swapped vehicle files call). Re-declared here with the full layout (recon/include may not be edited in this run); same mangled names.
// Every field name is a GUESS (0.2). The reactor calls use shieldState.h's ShieldEffectList::add/remove (one name per address; see p3).

struct Obj9c8;                                   // the vehicle's reactor at Vehicle +0x9c8 (vehicle_p.h name)
class ShieldEffectList                           // as recon/include/shieldState.h declares it (the swapped shieldState_p5 calls 0x54ce24 /
{                                                // 0x54cea4 by these names; GUESS 0.2 there). Vehicle +0x9c8 (vehicle_p.h Obj9c8) is
public:                                          // that registry: the same 0x54cxxx methods; hence the cast below (request: one type)
   void add(float *key, bool *flag, float value, float resource);   // 0x54ce24
   void remove(float *key);                                         // 0x54cea4
};

struct ProbeData                               // GUESS name: a 0xc4-byte record created by 0x40e8e4 (+0 id, +0x24 = 0, +0xb0 = 1)
{
   int   id;                                     // +0
   char  pad04[0xb4 - 4];
   float radius;                                 // +0xb4 (GUESS)
   float strength;                               // +0xb8 (GUESS)
   float energyRate;                             // +0xbc (GUESS: what setActive drains from the reactor)
   char  padc0[0xc4 - 0xc0];
};

struct ProbeA                                    // 0x18 B at Vehicle +0x3e4
{
   bool         active;                          // +0
   bool         ready;                           // +1  (GUESS: set by the reactor attach and to 1 after it)
   float        drain;                           // +4  (GUESS: the reactor's drain handle/value)
   float        timer;                           // +8  (GUESS: accumulated time, 0x40e630)
   int          team;                            // +0xc (GUESS: compared with a vehicle's team in 0x40e630)
   ProbeData *data;                            // +0x10
   int          extra;                           // +0x14 (GUESS)
   ProbeA();
   void sub_40e5d0(bool on, Obj9c8 *reactor);
};

ProbeA::ProbeA()                                 // 0x40e5ac
{
   data = 0;
   extra = 0;
   active = false;
   ready = true;
   drain = 0;
   timer = 0;
   team = 0;
}

void ProbeA::sub_40e5d0(bool on, Obj9c8 *reactor)     // 0x40e5d0 (vehicle_p.h name; GUESS meaning: setActive, 0.5)
{
   if (!reactor)
      active = on;
   else if (active != on && data)
   {
      if (active)
         ((ShieldEffectList *)reactor)->remove(&drain);
      if (on)
      {
         ((ShieldEffectList *)reactor)->add(&drain, &ready, 1e11f, data->energyRate);   // register convention: stack arguments go left to right
         ready = true;
      }
      active = on;
   }
}
