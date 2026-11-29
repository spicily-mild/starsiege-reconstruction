// Reconstruction (private header; not a 1999 header; run vehsys40d5, 2026-11-29). The records and the full layouts of the Vehicle
// subsystem objects that retail 0x40d560-0x40e550 defines. vehicle_p.h declares these classes (C44, ToggleB, C0af8, PartBC) only as
// pads with the few members older runs needed, and esDamage.h names the same object at Vehicle +0xaa8 DamageSink (see below); the
// members this run needs are declared here as overlays (the `*Mem` structs: the same bytes at their real offsets) until the headers
// owner moves them into the classes (request in recon/notes/reports/vehsys40d5_2026-11-29.md). Every name is a GUESS (0.1-0.3).
// Evidence: the records live in four id-keyed Vectors at BSS 0x71d3e0 / 0x71d3f0 / 0x71d400 / 0x71d410 (the INIT/EXIT static pairs
// 0x40da64, 0x40dcd0, 0x40e184, 0x40e4ac): element [0] = id, each lookup scans for the id (the vehicle component data of
// initComponentState, vehicle_p1.cpp: type 0x1, 0x10000/0x40000, 0x20, 0x8000/0x100000).
#ifndef _VEHSYS40D5_P_H_
#define _VEHSYS40D5_P_H_

#ifdef _ESDAMAGE_H_   // file 1 only (esDamage.h and vehicle_p.h cannot be included together: both forward-declare Damage)
// ESDamage keeps its lists protected: this view reads them (request: public accessors)
struct EsdAccess : public ESDamage { VectorPtr<Component *> &mainList() { return mainParts; } };

// ---- file 1: armor (GUESS 0.2; component type 0x1; esDamage.h DamageSink and vehicle_p.h C44 are this one class)
// ArmorLimit (12 B entries at rec +0xd8) is declared in mountable_p.h since 2026-11-29 (with ArmorDefinition = ArmorRec, ArmorState = ArmorMem)
struct ArmorRec                                            // 0x160 B (new 0x160 in 0x40d9d8)
{
   int   id;                                               // +0
   char  pad04[8];
   float f0c;                                              // +0xc (0x40d7ec uses it when the id is not in the limits)
   char  pad10[0x24 - 0x10];
   bool  flag24;                                           // +0x24 (cleared by the creator)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4, f0b8, f0bc, f0c0, f0c4, f0c8, f0cc, f0d0, f0d4;   // +0xb4..+0xd4 (the lookup of 0x40d7ec reads 0xb4 0xb8 0xc0 0xc4 0xcc 0xd0, and +0xc)
   ArmorLimit limits[10];                                  // +0xd8
   int   limitCount;                                       // +0x150
   ArmorRec() { flag24 = false; flagb0 = true; }
   float f154;                                             // +0x154 (the inline 0x466f1c)
   float shiftRate;                                        // +0x158 (0x40d570: the second move)
   float fillRate;                                         // +0x15c (0x40d570: the first move)
};
struct ArmorMem                                            // the object at Vehicle +0xaa8 (8 B; C44 / DamageSink)
{
   ArmorRec *rec;                                          // +0
   bool fillOn;                                            // +4 (rec->fillRate > 0.0001)
   bool shiftOn;                                           // +5 (rec->shiftRate > 0.0001)
   ArmorMem();                                             // 0x40d560
   void sub_40d954(int id);                                // 0x40d954 (vehicle_p.h C44::sub_40d954)
   float sub_40d7ec(float *amount, int id, float f, float e, float d, float c, float b, float a);   // 0x40d7ec (esDamage.h DamageSink::sub_40d7ec, void there)
   bool sub_40d570(ESDamage *dm, bool *changed, float dt);   // 0x40d570 (GUESS 0.2: the armor repair/shift tick of Vehicle 0x469938)
};
ArmorRec *findArmorRec(int id);                            // 0x40d9d8 (GUESS 0.2: lookup, else create and append)
#endif   // _ESDAMAGE_H_

#ifdef _VEHICLE_P_H_   // files 2-4 (vehicle_p.h included first)
// ---- file 2: the toggled system at Vehicle +0xad0 (vehicle_p.h ToggleB; component types 0x10000 / 0x40000; GUESS 0.2: an energy store that is switched on and
// drains while on; names of the fields are guesses)
struct ToggleRec                                           // 0xc4 B (new 0xc4 in 0x40dc44), the same shape as ProbeData (vehicle_p.h)
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;                                           // +0x24 (cleared by the creator)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4;                                             // +0xb4 (0x40daf8: the factor while on)
   float capacity;                                         // +0xb8 (the start energy; 0x40db2c divides by it)
   float drain;                                            // +0xbc (per second while on; 0x40dacc: the energy needed to switch on)
   float resource;                                         // +0xc0 (passed to the registry add)
   ToggleRec() { flag24 = false; flagb0 = true; }
};
struct ToggleDef { char pad[0x18]; float f18; float f1c; };   // the `extra` of initComponentState (a pointer; vehicle_p.h declares int)
struct ToggleBMem                                          // 0x14 B (ToggleB of vehicle_p.h, declared there with 8 bytes)
{
   float energy;                                           // +0
   bool  on;                                               // +4
   char  pad5[3];
   ToggleRec *rec;                                         // +8
   ToggleDef *def;                                         // +0xc
   float scale;                                            // +0x10 (1 / def->f18)
   ToggleBMem();                                           // 0x40da9c
   bool  toggle();                                         // 0x40dab0 (GUESS 0.2)
   float getFactor();                                      // 0x40daf8 (called by Tank 0x433d9c, ESPluginInstance 0x49d620)
   float getFraction();                                    // 0x40db2c (called by Vehicle 0x4766cc, the HUD meter 0x51fea8)
   void  tick(float dt);                                   // 0x40db5c (Vehicle 0x469938)
   // 0x40dacc and 0x40dba0 are vehicle_p.h's ToggleB::sub_40dacc / sub_40dba0 (defined in the .cpp through this overlay)
};
ToggleRec *findToggleRec(int id);                          // 0x40dc44 (lookup, else create)
// ---- file 3: the system at Vehicle +0xaf8 (vehicle_p.h C0af8; component type 0x20; GUESS 0.1)
struct C0Rec                                               // 0xcc B (new 0xcc in 0x40e0f8)
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;                                           // +0x24 (cleared by the creator)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4, f0b8, f0bc, f0c0, f0c4, f0c8;               // +0xb4..+0xc8 (the four tests 0x40dee4/df28/df6c/dfb0 read 0xc8 0xbc 0xc0 0xc4)
   C0Rec() { flag24 = false; flagb0 = true; }
};
struct C0Def { char pad[0x18]; float f18; float f1c; bool dead; };   // the `extra` of initComponentState (a pointer; int in vehicle_p.h); +0x20 a flag
struct C0af8Mem                                            // 0xc B (C0af8 of vehicle_p.h: pad00[4], rec04, 4 more)
{
   float scale;                                            // +0 (1 / def->f18 at 0x40e084)
   C0Rec *rec;                                             // +4
   C0Def *def;                                             // +8
   C0af8Mem();                                             // 0x40ded8
   bool  usable() { return rec != 0 && def != 0 && !def->dead; }   // inline (GUESS 0.1)
   bool  sub_40df28();                                     // 0x40df28 (GUESS 0.1: usable and def->f1c * scale > rec->f0bc)
   bool  sub_40df6c();                                     // 0x40df6c (the same with +0xc0)
   bool  sub_40dfb0();                                     // 0x40dfb0 (the same with +0xc4)
   float sub_40dff4();                                     // 0x40dff4 (0 when not usable, else def->f1c * scale * rec->f0b8)
   // 0x40dee4, 0x40e028, 0x40e084 are vehicle_p.h's C0af8::sub_40dee4 / sub_40e028 / sub_40e084 (defined in the .cpp through this overlay)
};
C0Rec *findC0Rec(int id);                                  // 0x40e0f8 (lookup, else create)
// ---- file 4: the two parts at Vehicle +0xab0 / +0xac0 (vehicle_p.h PartBC; component types 0x8000 / 0x100000; GUESS 0.2: an energy store that can overload)
struct PartRec                                             // 0xc0 B (new 0xc0 in 0x40e420)
{
   int   id;                                               // +0
   char  pad04[0x24 - 4];
   bool  flag24;                                           // +0x24 (cleared by the creator)
   char  pad25[0xb0 - 0x25];
   bool  flagb0;                                           // +0xb0 (set by the creator)
   char  padb1[3];
   float f0b4;                                             // +0xb4 (the cap factor; the start energy)
   float f0b8;                                             // +0xb8 (passed to the registry add as the value)
   float f0bc;                                             // +0xbc (the overload chance threshold)
   PartRec() { flag24 = false; flagb0 = true; }
};
PartRec *findPartRec(int id);                              // 0x40e420
struct PartDefn { char pad[0x18]; float f18; float f1c; };   // the `extra` (a pointer; int in vehicle_p.h)
struct PartBCMem                                           // 0x10 B (PartBC of vehicle_p.h: pad[0x10])
{
   float energy;                                           // +0
   PartRec *rec;                                           // +4
   PartDefn *def;                                          // +8
   float scale;                                            // +0xc (1.0, or 1 / def->f18)
   PartBCMem();                                            // 0x40e1bc
   void  limit();                                          // 0x40e1d4 (clamps the energy to def->f1c * scale * rec->f0b4)
   float sub_40e338();                                     // 0x40e338 (energy / cap after limit(); 0 without a record, a cap or a def)
   // 0x40e204 and 0x40e37c are vehicle_p.h's PartBC::sub_40e204 / sub_40e37c (defined in the .cpp through this overlay)
};
#endif   // _VEHICLE_P_H_
#endif
