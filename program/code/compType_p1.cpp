// PARTIAL FILE 1 (retail 0x419204-0x4192dc: componentTypeName, componentTypeFromName, componentTypeLabel, findComponent; with the table
// and all literals; part 2 = compType_p2.cpp holds the rest, functional only). Reconstruction (Starsiege-only; matcher run "comptype" 2026-11-29): the component-type file, retail 1.000 0x419204-0x4193d0 (GUESS name
// "compType.cpp"; no retail string names the file). It is the file AFTER the DatPlugin file (0x40fe24-0x41922c), whose end markers are
// the inline startFrame (0x4191fc) and endFrame (0x419200, a bare ret); 0x419204 is this file's first function.
// Bounds (evidence, decided from retail, not from the brief's "0x41922c-0x419840", which spans TWO files):
//  - _DATA: DatPlugin's vtable ends at 0x6b7040; the 23-entry component-type table 0x6b7040-0x6b71b0 (count 0x17 at 0x6b71b0) opens THIS
//    file's initialised data, then comes a second ".dtb .dtf .sae" header literal run (0x6b71b4), the 23 type names, and
//    "Mountable type %s not found" (0x6b72c9, last literal of the file, run ends 0x6b72dc, dword padded).
//  - code: the functions below are the only users of the table (xref 0x6b7040: 0x419204, 0x419278, 0x419354, 0x41922c via 0x6b7044) and
//    of the list 0x71e064; the file ends with its static initialiser/destructor pair (0x4193b0 / 0x4193c0) for that list.
//  - 0x4193d0 onward is a different file (team names, hostility table; its own initialised data 0x6b72e0-0x6b7308, then a third
//    ".dtb .dtf .sae" run at 0x6b730c). Not part of this file.
// Table entry (16 B): {mask, name, +8, +0xc}. +8 (0x2003f..0x20055) and +0xc (0x1fca8..) are string/tag ids passed to
// SimTagDictionary::getString (0x419278 returns getString(+8); 0x419354 returns +0xc as an id). Field names GUESS 0.3.
// RECORD LAYOUT DECISION (sources.py MountableDefinition/ComponentDefinition): the list 0x71e064 holds pointers to the data scripts'
// component records = MountableDefinition (recon/include/mountable_p.h, 0xb4 B base of Armor/Booster/Computer/.../Engine definitions,
// 1.004 RTTI names; +0 id, +0xb0 the "available" byte that esCSDelegate.cpp calls `allowed`: so the esCSDelegate.cpp guess (>= 0xb4 B, +0xb0)
// agrees). They are NOT the 20 B `ComponentDefinition` of DatPlugin_p.h, which is the by-value Vector<ComponentDefinition> element of
// VehicleDefinition+0x138 named by the retail type descriptor. The list is searched by +0 id; the add/replace (0x4192dc, p2) also compares
// the dword at +4 (not a named member of mountable_p.h; a request to the headers owner: name it). 0x419354 (p2) is NOT about these records:
// its argument is a pointer to a pointer to a 16 B record whose +0xc is a one-bit mount-type mask (MountRef, GUESS 0.2).
// Names GUESS 0.3-0.4 (findComponent: the name three swapped callers use, one name per address).
#include "simBase.h"
#include <grdBlock.h>                      // literals only (C38): retail _DATA has ".dtb", ".dtf", ".sae" (grdBlock.h, grdFile.h, simAction.h) before the type names
#include <grdFile.h>
#include <simAction.h>
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"
#include "mountable_p.h"

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8

#define IDSTR_UNKNOWN 0x1fc77


struct ComponentTypeEntry { unsigned mask; const char *name; int labelId; int shortId; };

// 0x6b7040: the 23 mount (component) types, script names of the data files
ComponentTypeEntry componentTypes[23] = {
   { 0x00000010, "reactor",           0x2003f, 0x1fca8 },
   { 0x00000200, "sensors",           0x20040, 0x1fcaa },
   { 0x00000008, "shield",            0x20041, 0x1fca9 },
   { 0x00000004, "engine",            0x20042, 0x1fca7 },
   { 0x00000001, "armor",             0x20043, 0x1fd10 },
   { 0x00000020, "computer",          0x20044, 0x1fd12 },
   { 0x00000040, "cloak",             0x20045, 0x1fd13 },
   { 0x00000080, "ECM",               0x20046, 0x1fd14 },
   { 0x00000100, "thermalDiffuser",   0x20047, 0x1fd15 },
   { 0x00000800, "laserTargeting",    0x20048, 0x1fd17 },
   { 0x00001000, "nanoRepair",        0x20049, 0x1fd18 },
   { 0x00002000, "shieldModulator",   0x2004a, 0x1fd19 },
   { 0x00004000, "battery",           0x2004b, 0x1fd1a },
   { 0x00008000, "capacitor",         0x2004c, 0x1fd1c },
   { 0x00010000, "turbineBoost",      0x2004d, 0x1fd1d },
   { 0x00020000, "fieldStabilizer",   0x2004e, 0x1fd1e },
   { 0x00040000, "rocketBooster",     0x2004f, 0x1fd1f },
   { 0x00080000, "shieldAmplifier",   0x20050, 0x1fd20 },
   { 0x00100000, "shieldCapacitor",   0x20051, 0x1fd21 },
   { 0x00200000, "lifeSupport",       0x20052, 0x1fd22 },
   { 0x00400000, "aGravGenerator",    0x20053, 0x1fd23 },
   { 0x00800000, "electroHull",       0x20054, 0x1fd24 },
   { 0x01000000, "ammoPack",          0x20055, 0x1fd2d },
};
int componentTypeCount = 23;                   // 0x6b71b0

extern VectorPtr<MountableDefinition *> componentDefs;       // BSS 0x71e064, defined in compType_p2.cpp (initialiser 0x4193b0 with 5, destructor 0x4193c0)

// 0x419204: the script name of a mount-type mask ("unknown" string when absent)
const char *componentTypeName(unsigned mask)
{
   for (int i = 0; i < componentTypeCount; i++)
      if (mask == componentTypes[i].mask)
         return componentTypes[i].name;
   return SimTagDictionary::getString(IDSTR_UNKNOWN);
}

// 0x41922c
unsigned componentTypeFromName(const char *name)
{
   for (int i = 0; i < componentTypeCount; i++)
      if (!stricmp(componentTypes[i].name, name))
         return componentTypes[i].mask;
   Console->printf("Mountable type %s not found", name);
   return 0;
}

// 0x419278: display string of a mount-type mask
const char *componentTypeLabel(unsigned mask)
{
   for (int i = 0; i < componentTypeCount; i++)
      if (mask == componentTypes[i].mask)
         return SimTagDictionary::getString(componentTypes[i].labelId);
   return SimTagDictionary::getString(IDSTR_UNKNOWN);
}

// 0x4192a8
MountableDefinition *findComponent(int id)
{
   for (int i = 0; i < componentDefs.size(); i++)
      if (id == componentDefs[i]->id)
         return componentDefs[i];
   return 0;
}

