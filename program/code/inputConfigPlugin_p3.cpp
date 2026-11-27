// Reconstruction (Starsiege-only; run "inputconfigp" 2026-11-27). The file name is the run's assigned name: this is a PARTIAL file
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
// re-declared here with the full layout because recon/include may not be edited in this run; the mangled names are the same.
// Names: ToggledSystem, setActive are the tables' names (confidence 0.45); every field name is a GUESS (0.2).
// The reactor calls use recon/include/shieldState.h's ShieldEffectList::add/remove (0x54ce24/0x54cea4), the names the swapped
// shieldState_p5 calls, so each address keeps one name (Weapon_c.cpp's unswapped reactorAttach/reactorDetach are the same functions).

struct Obj9c8;                                   // the vehicle's reactor at Vehicle +0x9c8 (vehicle_p.h name)
class ShieldEffectList                           // as recon/include/shieldState.h declares it (the swapped shieldState_p5 calls 0x54ce24 /
{                                                // 0x54cea4 by these names; GUESS 0.2 there). Vehicle +0x9c8 (vehicle_p.h Obj9c8) is
public:                                          // that registry: the same 0x54cxxx methods; hence the cast below (request: one type)
   void add(float *key, bool *flag, float value, float resource);   // 0x54ce24
   void remove(float *key);                                         // 0x54cea4
};

struct ToggledData                               // GUESS name: a 0xc4-byte record created by 0x40edf4 (+0 id, +0x24 = 0, +0xb0 = 1)
{
   int   id;                                     // +0
   char  pad04[0xb4 - 4];
   float radius;                                 // +0xb4 (GUESS)
   float strength;                               // +0xb8 (GUESS)
   float energyRate;                             // +0xbc (GUESS: what setActive drains from the reactor)
   char  padc0[0xc4 - 0xc0];
};

struct ToggledSystem                             // 0x18 B at Vehicle +0x3fc
{
   bool         active;                          // +0
   bool         ready;                           // +1  (GUESS: set by the reactor attach and to 1 after it)
   float        drain;                           // +4  (GUESS: the reactor's drain handle/value)
   float        timer;                           // +8  (GUESS: accumulated time, 0x40eb40)
   int          team;                            // +0xc (GUESS: compared with a vehicle's team in 0x40eb40)
   ToggledData *data;                            // +0x10
   int          extra;                           // +0x14 (GUESS)
   ToggledSystem();
   void setActive(bool on, Obj9c8 *reactor);
};

ToggledSystem::ToggledSystem()                   // 0x40eabc
{
   data = 0;
   extra = 0;
   active = false;
   ready = true;
   timer = 0;
   drain = 0;
   team = 0;
}

void ToggledSystem::setActive(bool on, Obj9c8 *reactor)     // 0x40eae0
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
