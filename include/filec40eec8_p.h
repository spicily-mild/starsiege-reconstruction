// Reconstruction (private header; not a 1999 header; run filec40eec8, 2026-11-29). Layout of the object at Vehicle +0xae4 (C0ae4 of vehicle_p.h,
// declared there as pad[0x14]) from retail 0x40eec8-0x40f14c: +0 float (the key of the registry add), +4 bool (the flag the registry add
// sets), +8 record (+0xb4 a factor, +0xb8 the value passed to the add), +0xc definition (+0x18 / +0x1c floats), +0x10 scale (1 / def->f18).
// The overlay C0ae4Mem has the same bytes at their real offsets until the headers owner moves them into C0ae4 (request in the report). GUESS names.
#ifndef _FILEC40EEC8_P_H_
#define _FILEC40EEC8_P_H_
struct AeRec                                               // GUESS (0.1): the record, same shape as ToggleRec (vehsys40d5_p.h); only the read members
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;                                           // +0x24 (cleared by the creator 0x40f0a0)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4;                                             // +0xb4 (0x40eedc multiplies it in)
   float f0b8;                                             // +0xb8 (passed to the registry add)
   AeRec() { flag24 = false; flagb0 = true; }              // 0xbc B (new 0xbc in 0x40f0a0)
};
AeRec *findAeRec(int id);                                  // 0x40f0a0 (GUESS 0.2: lookup, else create and append)
struct AeDef { char pad[0x18]; float f18; float f1c; };    // GUESS (0.1): the `extra` of initComponentState (a pointer; int in vehicle_p.h)
struct C0ae4Mem
{
   float key;                                              // +0
   bool  flag;                                             // +4
   char  pad5[3];
   AeRec *rec;                                             // +8
   AeDef *def;                                             // +0xc
   float scale;                                            // +0x10
   C0ae4Mem();                                             // 0x40eec8 (GUESS 0.1)
   int   sub_40eedc(class ESDamage *dm, class SimObject *target, float dt, bool *changed);   // 0x40eedc (GUESS 0.1)
};
#endif
