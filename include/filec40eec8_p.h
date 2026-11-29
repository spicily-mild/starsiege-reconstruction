// Reconstruction (private header; not a 1999 header; run filec40eec8, 2026-11-29). Layout of the object at Vehicle +0xae4 (C0ae4 of vehicle_p.h,
// declared there as pad[0x14]) from retail 0x40eec8-0x40f14c: +0 float (the key of the registry add), +4 bool (the flag the registry add
// sets), +8 record (+0xb4 a factor, +0xb8 the value passed to the add), +0xc definition (+0x18 / +0x1c floats), +0x10 scale (1 / def->f18).
// The overlay C0ae4Mem has the same bytes at their real offsets until the headers owner moves them into C0ae4 (request in the report). GUESS names.
#ifndef _FILEC40EEC8_P_H_
#define _FILEC40EEC8_P_H_
// AeRec / findAeRec / AeDef removed (headers109, 2026-11-29): mountable_p.h RepairModDefinition / findRepairModDefinition and esDamage.h
// Damage::Component. Kept: the overlay C0ae4Mem, only for the unswapped part A filec40eec8.cpp, which includes esDamage.h and so cannot see
// vehicle_p.h RepairModState (the two headers cannot be included together; W-056). Same members as RepairModState.
struct C0ae4Mem
{
   float key;                                              // +0
   bool  flag;                                             // +4
   char  pad5[3];
   RepairModDefinition *rec;                               // +8
   Damage::Component *def;                                 // +0xc
   float scale;                                            // +0x10
   C0ae4Mem();                                             // 0x40eec8 (GUESS 0.1)
   int   sub_40eedc(class ESDamage *dm, class SimObject *target, float dt, bool *changed);   // 0x40eedc (GUESS 0.1)
};
#endif
