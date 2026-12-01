// Reconstruction (private shared header; not a 1999 header; headers owner, 2026-11-29). The component definition records of the vehicle
// subsystems (MountableDefinition and its subclasses) and the armor object at Vehicle +0xaa8, which both vehicle_p.h (C44) and esDamage.h
// (DamageSink) name: one declaration here, included by both (vehicle_p.h and esDamage.h cannot be included together).
// Evidence for the class names (1.004 RTTI, confidence 0.8 for the 1.000 file; the records gained a vtable in 1.004, +8 B each, so the
// retail sizes are the 1.004 sizes minus 8; tables/class_diff_retail_1004.csv, tables/ctor_dtor_candidates.csv):
//   1.004 constructor order Armor 0x40ee0c, Booster 0x40f1f4, Computer 0x40f828, Capacitor 0x40fd48, ECM 0x41034c, ThermalDiffuser 0x4109d8,
//   RepairMod 0x410e08, Cloak 0x411868, Engine 0x411c9c is the retail file order 0x40d560 (armor, new 0x160), 0x40da9c (new 0xc4), 0x40ded8
//   (new 0xcc), 0x40e1bc (new 0xc0), 0x40e5ac (ECM, new 0xc4), 0x40eabc (thermal diffuser, new 0xc4), 0x40eec8 (new 0xbc, the repair code
//   that clears damageLastRepairRest), 0x40f734 (cloak), 0x40fae8 (engine: mass); sizes 360/204/212/200/204/204/196 - 8 = every retail new().
// Layouts from the overlays of the runs vehsys40d5, ecmthermal, filec40eec8 (2026-11-29): recon/include/vehsys40d5_p.h, ecmthermal_p.h,
// filec40eec8_p.h. Field names are GUESSES (0.1-0.3) unless noted. Retail inline constructor of every record: +0x24 = 0, +0xb0 = 1 only.
#ifndef _MOUNTABLE_P_H_
#define _MOUNTABLE_P_H_

// Fields +0x4..+0xac (headers, 2026-11-30, requests H-001/H-002): the writers are the data-script commands of DatPlugin::consoleCallback
// 0x41092c (sources.py MountableDefinition/CompRec: no Tribes, fork or debug-build class; the 1.004 RTTI name only). new<Type>(id, ...)
// stores +0 id and +4 the component type mask (case 0x49 newEngine: `rec[1] = 4`); <type>Info1 (cases 0x47/0x4a/0x4d/0x51/0x54/0x5c/0x62/
// 0x66: 7 or 8 arguments) stores +0xa8, +0xac, the four bitmap names at +0x25/+0x45/+0x65/+0x85 and, with 8 arguments, +0x20; <type>Info2
// (cases 0x48/0x4b/0x4e/0x52/0x55/0x5d/0x63/0x67: 7 arguments) stores +0x10, +0x14 (C 1, H 2, X 4, A 7), +0x18, +0x1c, +8 (S 0, M 1,
// L 2, X 3, else 4 and a message) and +0xc. Member names = the column names of the 1999 data scripts (datEngine.cs: "ShortName_tag
// LongName_tag SmallBmp SmallDisBmp LargeBmp LargeDisBMP" / "Tech Level, Tech Base, Combat Value, Mass, Mountpoint Size, Damage"),
// spelled as C++ members: confidence 0.6 for those. vehicle_p.h CompRec (veh4 view of the record that findComponent 0x4192a8 returns:
// +4 typeMask, +8 size, +0x10 i10, +0x18 f18, +0x1c f1c, +0x24 b24, +0xac f0ac) is this class (one list 0x71e064 holds both; now a typedef).
struct MountableDefinition                 // 0xb4 B in retail (188 - 8; 1.004 RTTI name)
{
   int id;                               // +0 (what the lists are searched by)
   unsigned type;                        // +4 the component type mask of compType's table (0x4192dc replaces a record of the same id only when
                                         //    this matches; vehicle mountComponent 0x478128 tests it against the slot's mask). GUESS name 0.4 (no
                                         //    1999 name: the table's literal "Mountable type %s not found"); was CompRec::typeMask
   int mountSize;                        // +8 "Mountpoint Size" (0 S .. 3 X; mountComponent: <= the slot's limit; was CompRec::size)
   float damage;                         // +0xc "Damage" (the hit points of the part, Damage::addPart's health; was f0c)
   int techLevel;                        // +0x10 "Tech Level" (was CompRec::i10)
   int techBase;                         // +0x14 "Tech Base" (C 1, H 2, X 4, A 7; was kind, TeamRec::kind (veh6): 1 or 2 for the computer at
                                         //    Vehicle +0xafc shifts the message ids by 200)
   float combatValue;                    // +0x18 "Combat Value" (was CompRec::f18)
   float mass;                           // +0x1c "Mass" (was CompRec::f1c)
   int specTag;                          // +0x20 the 8th argument of <type>Info1 (datEngine.cs: IDCSPEC_ENG_*; no column name; GUESS name 0.4), else 0
   char f24;                             // +0x24 (the constructor stores 0; vehicle_p0.cpp: when set, the mass is a fraction of the chassis'
                                         //    limit; was CompRec::b24)
   char smallBmp[32];                    // +0x25 "SmallBmp"
   char smallDisBmp[32];                 // +0x45 "SmallDisBmp"
   char largeBmp[32];                    // +0x65 "LargeBmp"
   char largeDisBmp[32];                 // +0x85 "LargeDisBMP"
   char pada5[0xa8 - 0xa5];
   int shortNameTag;                     // +0xa8 "ShortName_tag"
   int longNameTag;                      // +0xac "LongName_tag" (mountComponent passes it to Damage::addPart as the tag; was CompRec::f0ac)
   char fb0;                             // +0xb0 (the constructor stores 1; esCSDelegate.cpp calls it `allowed`)
   char padb1[0xb4 - 0xb1];
   MountableDefinition() { f24 = 0; fb0 = 1; }
};
typedef char MountableDefinition_size_check[sizeof(MountableDefinition) == 0xb4 ? 1 : -1];

struct ArmorLimit { float a; float b; int id; };   // 12 B entries at ArmorDefinition +0xd8, 10 of them (vehsys40d5)
struct ArmorDefinition : MountableDefinition     // 0x160 B (new 0x160 in 0x40d9d8; was ArmorRec, vehsys40d5_p.h)
{
   float f0b4, f0b8, f0bc, f0c0, f0c4, f0c8, f0cc, f0d0, f0d4;   // +0xb4..+0xd4 (the lookup of 0x40d7ec reads 0xb4 0xb8 0xc0 0xc4 0xcc 0xd0)
   ArmorLimit limits[10];                // +0xd8
   int   limitCount;                     // +0x150
   float f154;                           // +0x154 (the inline 0x466f1c; was C44::rec->v)
   float shiftRate;                      // +0x158 (0x40d570: the second move)
   float fillRate;                       // +0x15c (0x40d570: the first move)
};
typedef char ArmorDefinition_size_check[sizeof(ArmorDefinition) == 0x160 ? 1 : -1];

struct BoosterDefinition : MountableDefinition   // 0xc4 B (new 0xc4 in 0x40dc44; was ToggleRec; component types 0x10000 / 0x40000)
{
   float f0b4;                           // +0xb4 (0x40daf8: the factor while on)
   float capacity;                       // +0xb8 (the start energy; 0x40db2c divides by it)
   float drain;                          // +0xbc (per second while on; 0x40dacc: the energy needed to switch on)
   float resource;                       // +0xc0 (passed to the registry add)
};
typedef char BoosterDefinition_size_check[sizeof(BoosterDefinition) == 0xc4 ? 1 : -1];
BoosterDefinition *findBoosterDefinition(int id);            // 0x40dc44 (GUESS 0.2: lookup, else create and append; was findToggleRec)

struct ComputerDefinition : MountableDefinition  // 0xcc B (new 0xcc in 0x40e0f8; was C0Rec / TeamRec; component type 0x20)
{
   float f0b4, f0b8, f0bc, f0c0, f0c4, f0c8;   // +0xb4..+0xc8 (the four tests 0x40dee4/df28/df6c/dfb0 read 0xc8 0xbc 0xc0 0xc4)
};
typedef char ComputerDefinition_size_check[sizeof(ComputerDefinition) == 0xcc ? 1 : -1];
ComputerDefinition *findComputerDefinition(int id);          // 0x40e0f8 (GUESS 0.2: lookup, else create and append; was findC0Rec)

struct CapacitorDefinition : MountableDefinition // 0xc0 B (new 0xc0 in 0x40e420; was PartRec; component types 0x8000 / 0x100000)
{
   float f0b4;                           // +0xb4 (the cap factor; the start energy)
   float f0b8;                           // +0xb8 (passed to the registry add as the value)
   float f0bc;                           // +0xbc (the overload chance threshold)
};
typedef char CapacitorDefinition_size_check[sizeof(CapacitorDefinition) == 0xc0 ? 1 : -1];
CapacitorDefinition *findCapacitorDefinition(int id);        // 0x40e420 (GUESS 0.2: lookup, else create and append; was findPartRec)

// ECM (Vehicle +0x3e4, ProbeA) and thermal diffuser (+0x3fc, ToggledSystem): two classes of one shape in 1.004 (204 B each)
struct ECMDefinition : MountableDefinition       // 0xc4 B (new 0xc4 in 0x40e8e4; was ProbeData, vehicle_p.h, and EcmRecord, ecmthermal_p.h)
{
   float radius;                         // +0xb4 (the tick: query box half size and the falloff radius)
   float strength;                       // +0xb8 (scales the kill chance)
   float energyRate;                     // +0xbc (what setActive drains from the registry)
   float f;                              // +0xc0 (the inline 0x47f168 reads it, 0 when no record)
};
typedef char ECMDefinition_size_check[sizeof(ECMDefinition) == 0xc4 ? 1 : -1];
struct ThermalDiffuserDefinition : MountableDefinition   // 0xc4 B (new 0xc4 in 0x40edf4)
{
   float radius;                         // +0xb4
   float strength;                       // +0xb8
   float energyRate;                     // +0xbc
   float rating;                       // +0xc0 (was f; newThermal "Rating", GUESS 0.6, H-016; the inline 0x47f1ac)
};
typedef char ThermalDiffuserDefinition_size_check[sizeof(ThermalDiffuserDefinition) == 0xc4 ? 1 : -1];

struct RepairModDefinition : MountableDefinition // 0xbc B (new 0xbc in 0x40f0a0; was AeRec, filec40eec8_p.h; component type 0x1000)
{
   float f0b4;                           // +0xb4 (0x40eedc multiplies it in)
   float f0b8;                           // +0xb8 (passed to the registry add)
};
typedef char RepairModDefinition_size_check[sizeof(RepairModDefinition) == 0xbc ? 1 : -1];
RepairModDefinition *findRepairModDefinition(int id);        // 0x40f0a0 (GUESS 0.2: lookup, else create and append; was findAeRec)

// Cloak (Vehicle +0x3ac, CloakState) and engine (+0x374, EngineState): from the overlays CloakRec / EngineRec of the run vehsys40f644
// (vehsys40f644_p.h, removed by headers109 2026-11-29). sources.py CloakDefinition / EngineDefinition / ReactorDefinition: only the 1.004 RTTI
// names and the definition ctors (newCloak 0x411868, newEngine 0x411c9c, newReactor 0x551e64 in 1.004); no Tribes, fork or debug-build class.
struct CloakDefinition : MountableDefinition     // 0xc8 B (new 0xc8 in 0x40fa04; 1.004 208 - 8; was CloakRec; component type 0x40)
{
   float f0b4;                           // +0xb4 (0x40f84c: the mass above which the range grows)
   float f0b8;                           // +0xb8
   float f0bc;                           // +0xbc (setData: 100 / it, or 1e8, into CloakState +0x28)
   float f0c0;                           // +0xc0 (tick: the limit the power ratio is tested against)
   float f0c4;                           // +0xc4 (setData: 100 / it, or 1e8, into CloakState +0x2c)
};
typedef char CloakDefinition_size_check[sizeof(CloakDefinition) == 0xc8 ? 1 : -1];
CloakDefinition *findCloakDefinition(int id);                // 0x40fa04 (GUESS 0.2: lookup, else create and append; was findCloakRec)
struct EngineDefinition : MountableDefinition    // 0xc0 B (new 0xc0 in 0x40fc84; was EngineRec; component type 4)
{
   float f0b4;                           // +0xb4 (0x40fb04: times the VehicleDef's +0x7c)
   float f0b8;                           // +0xb8 (times +0x70 / +0x74, and the last value)
   float f0bc;                           // +0xbc
};
typedef char EngineDefinition_size_check[sizeof(EngineDefinition) == 0xc0 ? 1 : -1];
EngineDefinition *findEngineDefinition(int id);              // 0x40fc84 (GUESS 0.2: lookup, else create and append; was findEngineRec)
// The record of the reactor object at Vehicle +0x9c8 (vehicle_p.h Obj9c8 = ShieldEffectList; its +0 `ref`): 1.004 ReactorDefinition 204 B - 8 = 0xc4
// (GUESS 0.4 for the class: the only definition of that size whose fields the cloak's 0x40f84c (+0xb4) and vehicle_m.h Obj9c8Target (+0xc0) read)
struct ReactorDefinition : MountableDefinition   // 0xc4 B
{
   float output;                       // +0xb4 (was f0b4; newReactor "Output", GUESS 0.6, H-016; 0x40f84c: the base range, times 1.1)
   float battery;                      // +0xb8 (was f0b8; newReactor "Battery", GUESS 0.6, H-016)
   float f0bc;                           // +0xbc
   float meltdown;                     // +0xc0 (was f0c0; newReactor "Meltdown", argv[4] atoi then fild, GUESS 0.6, H-016; vehicle_m.h Obj9c8Target::f0c0: the damage of the destruction blast)
};
typedef char ReactorDefinition_size_check[sizeof(ReactorDefinition) == 0xc4 ? 1 : -1];

// The armor object at Vehicle +0xaa8 (8 B): vehicle_p.h C44 and esDamage.h DamageSink are this class (vehsys40d5: the Damage's sink is
// the object at Vehicle +0xaa8, and DamageSink's `ready` was this record pointer). GUESS name ArmorState (0.3, after shieldState.h
// ShieldModulatorState for the same kind of object at Vehicle +0xa08); was C44 / DamageSink (tables/placeholder_names.csv).
class ESDamage;
struct ArmorState
{
   ArmorDefinition *rec;                 // +0 (ESDamage::computeStates tests it; was DamageSink::ready)
   bool fillOn;                          // +4 (rec->fillRate > 0.0001)
   bool shiftOn;                         // +5 (rec->shiftRate > 0.0001)
   char pad6[2];
   ArmorState();                                             // 0x40d560
   bool  sub_40d570(ESDamage *dm, bool *changed, float dt);  // 0x40d570 (GUESS 0.2: the armor repair/shift tick of Vehicle 0x469938)
   // 0x40d7ec: returns the excess over the cap (st0; was declared void as DamageSink's); parameters as compiled: esDamage_p2.cpp passes
   // (v1, v2, v3, v4, ratio / count, l->amount) for (f, e, d, c, b, a)
   float sub_40d7ec(float *amount, int id, float f, float e, float d, float c, float b, float a);
   void  sub_40d954(int id);                                 // 0x40d954 (veh4 GUESS 0.1: setData, initComponentState case 0x1)
   float sub_466f1c();                                       // 0x466f1c (veh9 GUESS 0.2: rec->f154, 0 when none)
};
typedef char ArmorState_size_check[sizeof(ArmorState) == 8 ? 1 : -1];
ArmorDefinition *findArmorDefinition(int id);                // 0x40d9d8 (GUESS 0.2: lookup, else create and append; was findArmorRec)

#endif
