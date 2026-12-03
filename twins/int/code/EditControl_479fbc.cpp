// Reconstruction (partial file, twin integration). Retail 1.000 0x479fbc-0x479fec (1 function, 49 B, no _DATA).
// Code from recon/twins/left1_left1_j01.cpp (twin left1 / job01, verified SAME-SHAPE by scripts/twin_verify.py).
// 149th (2026-12-03): renamed to the Vehicle method its callers use. 0x479fbc lies inside Vehicle file A (0x477cc0-0x47ae00) and every
// caller is Vehicle code (vehicle_m1.cpp, vehicle_p2h.cpp, vehicle_p2j.cpp; recon/include/vehicle_p.h: `bool sub_479fbc(int id)`, the id
// vector at +0x984). was: EditControl_gG::selectionContains(Control_g *) (placeholder_names.csv). Name sub_479fbc is a placeholder
// (GUESS: "is this id on the vehicle's ignore/target list", 0.2). Local view of Vehicle: only +0x984 is read.

struct IdVec_g
{
   int count; int cap; int _p; int *data;
   int *begin() { return data; }
   int *end() { return data + count; }
};
class Vehicle
{
public:
   char _pad0[0x984];
   IdVec_g ids;           // +0x984
   bool sub_479fbc(int id);
};

// 0x479fbc
bool Vehicle::sub_479fbc(int id)
{
   int *i;
   for (i = ids.begin(); i != ids.end(); i++)
      if (id == *i)
         return true;
   return false;
}
