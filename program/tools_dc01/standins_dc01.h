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
