// Reconstruction (retail 1.000), private to simGuiHudWeapDisp_p1_vb1.cpp: the part of the player's vehicle that
// HudMtrWeapDisplay::onRender 0x51fea8 reads, as offsets (the vehicle class lives in vehicle_p.h, which clashes with esDamage.h/Weapon.h
// in a HUD file, as simGuiHud.cpp notes). Names GUESSES (0.2). Sizes and member names of the callee classes are those of vehicle_p.h
// (CapacitorState 0x10 B at +0xab0/+0xac0, BoosterState 0x14 B at +0xad0); only the callee symbols matter to the linker.
#ifndef _HUDMTR_VB_H_
#define _HUDMTR_VB_H_
struct ComponentDefinition { int w[5]; };   // 20 B as DatPlugin_p.h (w[1] = the component kind the HUD switches on)
extern ComponentDefinition *findComponentDefinition(int id);   // 0x4192a8
struct CapacitorState { char pad[0x10]; float sub_40e338(); };   // 0x40e338 (vehsys40e1bc.cpp)
struct BoosterState { char pad[0x14]; float getFraction(); };    // 0x40db2c (vehsys40da9c.cpp)
struct HudVehicleSys
{
   char pad000[0x3e4];
   bool toggle3e4;              // +0x3e4 (text 0x1fc10 when set, else 0x1fc11; component 0x80)
   char pad3e5[0x3fc - 0x3e5];
   bool toggle3fc;              // +0x3fc (component 0x100)
   char pad3fd[0x5d4 - 0x3fd];
   unsigned char flags5d4;      // +0x5d4 (bit 5: component 0x40)
   char pad5d5[0xab0 - 0x5d5];
   CapacitorState cap0ab0;      // +0xab0 (component 0x8000)
   CapacitorState cap0ac0;      // +0xac0 (component 0x100000)
   BoosterState booster0ad0;    // +0xad0 (components 0x10000 / 0x40000)
};
#endif
