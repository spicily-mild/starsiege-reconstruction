// PARTIAL FILE 2 (retail 0x4192dc-0x4193d0, FUNCTIONAL only: register allocation differs; not swapped; see compType_p1.cpp for the file's bounds and evidence). Reconstruction (Starsiege-only; matcher run "comptype" 2026-11-29): the component-type file, retail 1.000 0x419204-0x4193d0 (GUESS name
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
// Names GUESS 0.3-0.4 (the brief's "findComponentDefinition" is from esCSDelegate.cpp:102 and kept).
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

struct ComponentHead { int id; int w4; };   // what 0x4192dc reads of a MountableDefinition (+0 id, +4 a dword compared before replacing; name of +4 unknown)
struct MountRef { int w0, w4, w8; unsigned mask; };   // the 16 B record 0x419354 reads (+0xc = one-bit mount-type mask; GUESS 0.2: a MountPointDefinition-sized record, not a component definition)

struct ComponentTypeEntry { unsigned mask; const char *name; int labelId; int shortId; };

extern ComponentTypeEntry componentTypes[23];
extern int componentTypeCount;

VectorPtr<ComponentHead *> componentDefs;       // BSS 0x71e064 (initialiser 0x4193b0 with 5, destructor 0x4193c0)

// 0x4192dc: a script's record for the same id replaces the old one (same kind), else is appended.
// The third parameter is unused: retail spills ecx to a stack slot; taking its address reproduces the slot (92% else; the loop's
// registers still differ: retail keeps the record in ebx and the array pointer in ecx, we the reverse; round 1-2 variants did not move it).
void setComponentDefinition(int id, ComponentHead *rec, int unused)
{
   int *keep = &unused;
   ComponentHead *old;
   int i;
   for (i = 0; i < componentDefs.size(); i++)
   {
      old = componentDefs[i];
      if (id == old->id)
      {
         if (rec->w4 == old->w4)
            componentDefs[i] = rec;
         return;
      }
   }
   componentDefs.push_back(rec);
}

// 0x419354: the id of the record's mount type (0 unless exactly one mask bit is set)
int componentTypeShortId(MountRef **ref)
{
   if (!*ref)
      return 0;
   int bits = 0;
   for (int b = 0; b < 31; b++)
      if ((1 << b) & (*ref)->mask)
         bits++;
   if (bits != 1)
      return 0;
   int result = 0;
   for (int i = 0; i < componentTypeCount; i++)
      if ((*ref)->mask == componentTypes[i].mask)
         result = componentTypes[i].shortId;
   return result;
}
