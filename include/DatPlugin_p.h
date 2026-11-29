// Reconstruction (private header of recon/program/code/DatPlugin_p*.cpp; nothing else includes it, esMain_p.h keeps its own pad stand-in
// for esMain's use: both must give RTTI size 0x54). Retail 1.000: class DatPlugin (RTTI 84 B = 0x54, base SimConsolePlugin; vtable 0x6b7028:
// 0 consoleCallback 0x41092c, 1 destructor 0x4188d4, 2 SimConsolePlugin::setManager, 3 init 0x40ff00, 4 startFrame 0x4191fc (empty),
// 5 endFrame 0x419200). The script commands of the data files (datVehicle.cs, datWeapon.cs ... : newHerc, newTank, newWeapon, ...).
// Member names are GUESSES (0.3): the constructor clears them, consoleCallback fills them with "the definition the next field command
// edits" (evidence: the first writes in consoleCallback, case numbers = the ids init gives addCommand).
#ifndef _DATPLUGIN_P_H_
#define _DATPLUGIN_P_H_

#include "simConsolePlugin.h"
#include <tVector.h>

// The global definition lists ~DatPlugin 0x4188d4 clears (part 2, 2026-11-29). All are defined in other files (retail BSS; a variable's
// mangled name carries no type, so the element types here are stand-ins, GUESS 0.3) except the ones marked "no defining file".
struct ArmorDefinition; struct BoosterDefinition; struct CapacitorDefinition; struct RepairModDefinition; struct EngineDefinition;
struct CloakDefinition; struct EcmRecord; struct ShieldDefinition; struct ShieldModulatorDefinition; struct ShieldAmplifierDefinition;
struct ComponentDefinition { int w[5]; };   // 20 B (the Vector<ComponentDefinition> element)
struct WeaponDefinition { int id; };   // freed with plain operator delete (retail 0x448508): no destructor (stand-in, GUESS)
class ProjDef;   // the class is in projectile_p.h (lead 2026-11-29: was a stand-in `struct ProjDef { int id; }` here, which would clash with it; including projectile_p.h made the object 19 KB and the placement failed). ProjDef has no destructor: `delete` of it is plain operator delete either way
struct HardPointDefinition { int w[3]; };   // 12 B element (retail TD 0x4190a0 "Vector<HardPointDefinition>", Vector<T> dtor 0x418dfc)
// 0x71e4c4 list entries: three strings (+8, +0xc, +0x24, freed with operator delete[] 0x44854c) and a Vector at +0x30 (GUESS 0.2)
struct TurretDefinition { int w0, w4; char *name8; char *nameC; char pad10[0x24 - 0x10]; char *name24; int w28, w2c; Vector<HardPointDefinition> v30; };
// VehicleDefinition 392 B (RTTI), vtable 0x6b7008 (only the destructor 0x418b7c); the members after +0x118 are the four Vectors its
// destructor clears (retail 0x418b7c) and two heap lists of Vector<int>* at +0x180/+0x184. Names GUESS 0.2 (no strings name them).
// Element names are the retail type descriptors of the Vector instances (0x419040-0x4191a8): Vector<MountPointDefinition> (16 B, 0x418ee4),
// Vector<HardPointDefinition> (12 B, 0x418dfc), Vector<ComponentDefinition> (20 B, 0x40dcf0), Vector<ConfigurationDefinition> (12 B, 0x40ddd8);
// their members are unknown (sizes only): stand-ins; member names of the vehicle GUESS 0.4.
struct MountPointDefinition { int w[4]; };
struct ConfigurationDefinition { int w[3]; };
class VehicleDefinition
{
  public:
   virtual ~VehicleDefinition();
   char pad04[0x118 - 4];
   Vector<MountPointDefinition> mounts;    // +0x118 (0x418ee4 dtor)
   Vector<HardPointDefinition> hardPoints;     // +0x128 (0x418dfc dtor)
   Vector<ComponentDefinition> components;       // +0x138 (0x40dcf0 dtor)
   Vector<ConfigurationDefinition> configs;       // +0x148
   char pad158[0x180 - 0x158];
   VectorPtr<Vector<int> *> *listA;   // +0x180 (heap list of Vector<int>*; GUESS 0.2)
   VectorPtr<Vector<int> *> *listB;   // +0x184
};
extern VectorPtr<VehicleDefinition *> vehicleDefs;                  // 0x71f860 (esCSDelegate.cpp)
extern VectorPtr<WeaponDefinition *> weaponDefs;                    // 0x7208c0
extern VectorPtr<ProjDef *> projDefs;   // 0x71e58c. NOTE: projectile_p.h declares it Vector<ProjDef *>; ~DatPlugin matches retail with VectorPtr (datplugin2): a file that includes both headers must settle which
extern VectorPtr<TurretDefinition *> turretDefs;                    // 0x71e4c4 (turret_x3.cpp calls count/array turretDefCount/turretDefArray)
extern VectorPtr<ComponentDefinition *> componentDefs;              // 0x71e064
extern VectorPtr<ShieldDefinition *> shieldDefinitions;             // 0x71f434
extern VectorPtr<ShieldModulatorDefinition *> shieldModulatorDefinitions;  // 0x71f444
extern VectorPtr<ShieldAmplifierDefinition *> shieldAmplifierDefinitions;  // 0x71f454
extern VectorPtr<CapacitorDefinition *> partRecs;                   // 0x71d410
extern VectorPtr<RepairModDefinition *> aeRecs;                     // 0x71e034
extern VectorPtr<BoosterDefinition *> toggleRecs;                   // 0x71d3f0
extern VectorPtr<void *> list74bc4c;                                // 0x74bc4c (GUESS name; no defining file found)
extern Vector<void *> list74b830;                                // 0x74b830 (GUESS name; no defining file found)
extern Vector<void *> list74b840;                                // 0x74b840 (GUESS name; no defining file found)
extern Vector<void *> engineRecs;                    // 0x71e054
extern Vector<void *> cloakRecs;                      // 0x71e044
extern Vector<void *> ecmRecords;                           // 0x71d81c
extern Vector<void *> toggledRecords;                       // 0x71dc28
extern Vector<void *> armorRecs;                      // 0x71d3e0

class DatPlugin : public SimConsolePlugin
{
   typedef SimConsolePlugin Parent;
  public:
   void *curWeapon;        // +0x0c (case 0x37 newWeapon)
   char pad10[0x18 - 0x10];
   void *curHerc;          // +0x18 (case 1 newHerc)
   char pad1c[0x20 - 0x1c];
   void *curFlyer;         // +0x20 (case 0x1e newFlyer)
   void *curSensor;        // +0x24 (case 0x4c newSensor)
   void *curTurret;        // +0x28 (case 0x2c newTurret)
   void *curReactor;       // +0x2c (case 0x50 newReactor)
   void *curArmor;         // +0x30 (case 0x61 newArmor)
   void *curShield;        // +0x34 (case 0x53 newShield)
   char pad38[0x3c - 0x38];
   void *curMountable;     // +0x3c (cases 0x45, 0x49, 0x4c, 0x50, 0x53, 0x56)
   void *curVehicle;       // +0x40 (cases 1, 0x0a, 0x15, 0x1e: newHerc/newTank/newDrone/newFlyer)
   void *curVehicleHard;   // +0x44 (that vehicle definition + 0x118)
   void *curVehicleMount;  // +0x48 (that vehicle definition + 0x128)
   char pad4c[0x54 - 0x4c];
   DatPlugin();
   ~DatPlugin();
   const char *consoleCallback(CMDConsole *, int id, int argc, const char *argv[]);
   void init();
   void echoCall(int argc, const char **argv);   // 0x40fe7c (GUESS name 0.3: twin CSDispatch::echoCall)
};

#endif
