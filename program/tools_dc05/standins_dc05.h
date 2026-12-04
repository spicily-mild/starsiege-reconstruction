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
