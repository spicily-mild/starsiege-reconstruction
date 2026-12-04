// dc_skel 2026-12-03: STAND-INS for DatPlugin_cc.cpp (local declarations; the needed header changes are listed in datCC/README.txt).
// DatPluginF is DatPlugin's layout (recon/include/DatPlugin_p.h: +0x0c..+0x48, 0x54 B) with the members the case bodies use named and typed;
// the cases reach it with F(this). The *F structs are views of the definition objects the data scripts fill (VehicleDefinition has only the
// destructor and four Vectors in DatPlugin_p.h); every offset is read from the retail case bodies, names are GUESSES (0.3-0.4) from the
// column comments of the data scripts (datHerc_*.cs: hercRot(minRotVel, maxRVSlow, maxRVFast), hercCpit(offsetX, Y, Z) ...).
#ifndef _DATCC_STANDINS_H_
#define _DATCC_STANDINS_H_
#include "Weapon.h"
#include "missionBriefInfo_p.h"
#include "SaveGame.h"
#include "DatPlugin_p.h"
#include <stdlib.h>

struct HardPointF { char pad00[0x10]; float damage; char pad14[0x58 - 0x14]; int special; };   // DatPlugin +0x10: +0x10 damage, +0x58 special
struct ArmorSpecialF { float f0, f1; int id; };                                                 // 12 B entries at ArmorF+0xd8: [+0] argv[2], [+4] argv[3], [+8] atoi(argv[1])
struct ArmorF { char pad00[0xd8]; ArmorSpecialF special[4]; char pade8[0x150 - 0xd8 - 48]; int specialCount; };   // DatPlugin +0x30: count +0x150 (array size GUESS)
struct VehicleF                        // the VehicleDefinition members the vehicle commands write (all four vehicle kinds), 0x188 B
{
   char pad00[4]; int id; int techBase; bool flag0c; bool pilotable;   // +0x0c (cleared by newHerc),                                     // +0x0d (vehiclePilotable)
   char pad0e[0x3c - 0x0e]; float cpitX, cpitY, cpitZ;                  // +0x3c (xCpit: offsetX, Y, Z)
   float collX, collY, collZ, collRad;                                  // +0x48 (xColl: sphOffstX, Y, Z, sphereRad)
   char pad58[0x6c - 0x58]; int w6c; char pad70[0x84 - 0x70]; float rotMin, rotSlow, rotFast;             // +0x84 (xRot: minRotVel, maxRVSlow, maxRVFast - maxRVSlow)
   char pad90[0x110 - 0x90]; bool artillery, alwaysFiery, translucentCockpit; char pad113; float explosionImpulse;   // +0x110 (cases 0x14, 0x1d, 0x29)
   char pad118[0x158 - 0x118]; char defaultWeapons[12];                 // +0x158 (defaultWeapons stores [i - 1]: retail displacement 0x157 + i)
   short defaultMountables[12];                                         // +0x164 (defaultMountables stores [i - 1]: 0x162 + 2 * i)
   bool flag17c; char pad17d[0x180 - 0x17d]; int list180, list184;     // +0x17c (set by newHerc), +0x180/+0x184 = VehicleDefinition listA/listB
};
struct HercF : VehicleF { float animA, animB, animC, animD; char pad198[0x1a4 - 0x198]; int footprint; };   // +0x188 hercAnim (4 values; the last in degrees), +0x1a4 hercFootprint
struct TankF : VehicleF { float rotW; float animA, animB; char pad194[0x19c - 0x194]; float slide; int sound; bool soundFlag; };   // +0x188 TankRot's 4th, +0x18c tankAnim, +0x19c tankSlide, +0x1a0/+0x1a4 tankSound
struct ExhaustF { float x, y, z; };
struct FlyerF : VehicleF { bool b188; char pad189[0x1a8 - 0x189]; bool b1a8; char pad1a9[0x1c8 - 0x1a9]; int w1c8; ExhaustF exhaust[4]; int w1fc, w200, w204, w208; float collExtra; char pad210[0x220 - 0x210]; float rotA, rotB, rotC; };   // +0x1cc exhaust offsets, +0x20c FlyerColl's 4th, +0x220 FlyerRot

struct DatPluginF : SimConsolePlugin    // DatPlugin's layout, named (GUESSES 0.3)
{
   WeaponData *curWeapon;       // +0x0c
   
   HardPointF *curHardPoint;    // +0x10
   char pad14[0x18 - 0x14];
   HercF *curHerc;              // +0x18
   TankF *curTank;              // +0x1c
   FlyerF *curFlyer;            // +0x20
   void *curSensor;             // +0x24
   void *curTurret;             // +0x28
   void *curReactor;            // +0x2c
   ArmorF *curArmor;            // +0x30
   void *curShield;             // +0x34
   char pad38[0x40 - 0x38];
   VehicleF *curVehicle;        // +0x40
   Vector<MountPointDefinition> *curVehicleHard;   // +0x44 (def + 0x118)
   Vector<HardPointDefinition> *curVehicleMount;   // +0x48 (def + 0x128)
   Vector<ComponentDefinition> *curVehicleV4c;     // +0x4c (def + 0x138)
   Vector<ConfigurationDefinition> *curVehicleV50; // +0x50 (def + 0x148)
};
inline DatPluginF *F(DatPlugin *p) { return (DatPluginF *)p; }       // STAND-IN cast

// newHerc (order 034): STAND-IN for the retail HercDefinition (424 B, vtable 0x6b7018 over VehicleDefinition's 0x6b7008; no header has its
// constructor: PlayerManager_p.h declares it empty). The constructor is what retail inlines at 0x414073-0x414151: the four Vectors with initial
// size 5 (0x418f14, 0x418e2c, 0x40dd20, 0x40de08), then the byte/word fields below. Names GUESS 0.2.
struct HercDefinitionD : VehicleDefinition
{
   char pad188[0x1a8 - 0x188];
   HercDefinitionD();           // defined below: the writes of retail 0x414092-0x41414b (the four Vector constructors, initial size 5, are not reproduced: DIFF)
};
inline HercDefinitionD::HercDefinitionD()
{
   VehicleF *v = (VehicleF *)this;
   v->flag17c = true;
   v->list180 = 0;
   v->list184 = 0;
   v->flag0c = false;
   v->translucentCockpit = false;
   v->pilotable = true;
   v->artillery = false;
}
extern VehicleDefinition *findVehicleDefinition(int id);   // 0x4670c0 (GUESS 0.4, name of PlayerManager.cpp)
extern Vector<VehicleDefinition *> hercDefs;               // 0x7208d0 (herc_p.h: Vector<VehicleDef *>)

extern bool gFlag_74d85c;        // 0x74d85c (same declaration as recruitDelegate_p.h)
const double kDegToRad = 3.14159265358979323846 / 180.0;   // retail 0x4188cc (qword 0x3f91df46a2529d39)
// dc01 2026-12-03: STAND-INS the .inc files 043_newDrone, 044_newTank, 057_newFlyer need; to be APPENDED to recon/program/code/datCC/standins.h
// (before #endif) together with the FlyerF change below. standins.h is not mine to edit, so this is a request to the lead.
// Retail RTTI: 0x418d4c "TankDefinition" 424 B (newTank and newDrone both build it, vtable 0x6b6ff8), 0x418da4 "FlyerDefinition" 580 B (vtable 0x6b6fe8).
// Retail's inline constructor: vtable 0x6b7008, four Vector(5), the flag bytes (the base VehicleDefinition constructor), then the derived vtable LAST.
// VehicleDefinitionD stands in for a VehicleDefinition constructor the header lacks (header request); as a 3rd level it adds one stray vtable store (DIFF).
//
// FlyerF change (layout kept): replace `char pad188[0x1cc - 0x188]; ExhaustF exhaust[4]; char pad1fc[0x20c - 0x1fc];` by
//    bool b188; char pad189[0x1a8 - 0x189]; bool b1a8; char pad1a9[0x1c8 - 0x1a9]; int w1c8; ExhaustF exhaust[4]; int w1fc, w200, w204, w208;
struct VehicleDefinitionD : VehicleDefinition
{
   VehicleDefinitionD();
};
inline VehicleDefinitionD::VehicleDefinitionD()
{
   VehicleF *v = (VehicleF *)this;
   v->flag17c = true;
   v->list180 = 0;
   v->list184 = 0;
   v->flag0c = false;
   v->translucentCockpit = false;
   v->pilotable = true;
   v->artillery = false;
}
struct TankDefinitionD : VehicleDefinitionD
{
   char pad188[0x1a8 - 0x188];
   TankDefinitionD() {}
};
struct FlyerDefinitionD : VehicleDefinitionD
{
   char pad188[0x244 - 0x188];
   FlyerDefinitionD() {}
};
extern Vector<VehicleDefinition *> tankDefs;     // 0x71e484 count, 0x71e490 array (tank_p.h comment; hercDefs form)
extern Vector<VehicleDefinition *> flyerDefs;    // 0x71e4a4 count, 0x71e4b0 array (GUESS 0.3)

#include <m_point.h>
// dc05 2026-12-03 (STAND-INS, names GUESS 0.3). The lead merges this block into datCC/standins.h (my brief allows only .inc edits); score.sh appends it to a private copy.
struct HPRec { int id; int size; int type; int part; float w10; char b14; char pad15[0x34 - 0x15]; Point3F pos, rotA, rotB; char pad58[4]; };   // 92 B element of the vector at DatPlugin +0x48 (newHardPoint steps 92 B; the header's Vector<HardPointDefinition> says 12 B)
extern int damagePartId(const char *name);   // esDamage_p1.cpp
inline HPRec *findHPRec_dc05(Vector<HPRec> *v, int defId)   // GUESS: inlined find-by-id loop of newHardPoint
{
   HPRec *rec = 0;
   for (int i = 0; i < v->size(); i++)
      if ((*v)[i].id == defId) { rec = &(*v)[i]; break; }
   return rec;
}
// ---- finders and registry (STAND-INS: the retail bodies are in other files; declared here with the retail addresses; mangled names may differ at relink)
#include "mountable_p.h"
#include "shieldState.h"
struct BatteryDefinition : MountableDefinition { float f0b4; };   // GUESS 0.2: new size unknown (0x54d1a8 find-or-create, list 0x74b840); +0xb4 written by newBattery
BatteryDefinition *findBatteryDefinition(int id);                  // 0x54d1a8 (GUESS 0.3 name)
ReactorDefinition *findReactorDefinition(int id);                  // 0x54d0e0 (GUESS 0.3 name; list 0x74b830)
ECMDefinition *findEcmRecord(int id);                              // 0x40e8e4 (ecm_p2.cpp; was findECMDefinition (stand-in), 2026-12-04; the return type is not mangled)
ThermalDiffuserDefinition *findToggledRecord(int id);              // 0x40edf4 (thermalDiffuser_p2.cpp; was findThermalDiffuserDefinition (stand-in), 2026-12-04)
struct ComponentHead;
void setComponentDefinition(int id, MountableDefinition *rec, int unused);   // 0x4192dc (compType_p2.cpp declares it with ComponentHead *)
unsigned componentTypeFromName(const char *name);                  // 0x41922c
inline MountableDefinition *&mountSlot_dc05(DatPlugin *p) { return *(MountableDefinition **)((char *)p + 0x3c); }   // DatPlugin +0x3c (DatPluginF has pad here)
inline int mgrWord_dc05(DatPlugin *p) { return *(int *)((char *)p + 4); }   // SimConsolePlugin::manager (protected), passed as the unused 3rd argument
inline void *&curReactorSlot(DatPlugin *p) { return *(void **)((char *)p + 0x2c); }
inline void *&curShieldSlot(DatPlugin *p) { return *(void **)((char *)p + 0x34); }

struct ManeuverZone { char name[0x20]; Point3F spot[10]; float value[10]; };   // STAND-IN copy of vehicleOrders.h's ManeuverZone (0xc0 B; retail 0x7208f0 count / 0x7208fc array)
extern Vector<ManeuverZone> zoneTable;
class CMDConsole;
extern CMDConsole *globalConsole;   // 0x6fb57c
WeaponData *findWeaponData(int id);   // 0x49839c (guiFireChainController_p.h form; dc_int)
struct CfgRecDC { int partA, partB; float value; };   // dc_int STAND-IN 12 B element of the vector at DatPlugin +0x50 (GUESS 0.3)
struct CompRecDC { int partB, partA, part; int idTag; float value; };   // dc_int STAND-IN 20 B element of the vector at DatPlugin +0x4c (GUESS 0.3)
const char *dcGetTagString(int mgrWord, int tag);   // dc_int STAND-IN: SimTagDictionary::getString 0x591348 (register args eax, edx)
#endif
