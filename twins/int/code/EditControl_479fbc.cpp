// Reconstruction (partial file, twin integration). Retail 1.000 0x479fbc-0x479fec (1 function, 49 B, no _DATA).
// Code from recon/twins/left1_left1_j01.cpp (twin left1 / job01, EditControl::selectionContains, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). No callees. The selection vector sel is at +0x984.
// Renamed EditControl_gG: EditControl_g::selectionContains is already defined by EditControlSel_4453a4 (same body, other address).

struct Control_g { int dummy; };
struct CtlVec_g
{
   int count; int cap; int _p; Control_g **data;
   Control_g **begin() { return data; }
   Control_g **end() { return data + count; }
};
struct EditControl_gG
{
   char _pad0[0x984];
   CtlVec_g sel;          // +0x984
   char _pad1[0x990 - 0x984 - sizeof(CtlVec_g)];
   bool selectionContains(Control_g *ctrl);
};

// 0x479fbc
bool EditControl_gG::selectionContains(Control_g *ctrl)
{
   Control_g **i;
   for (i = sel.begin(); i != sel.end(); i++)
      if (ctrl == *i)
         return true;
   return false;
}
