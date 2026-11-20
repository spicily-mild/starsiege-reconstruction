// Reconstruction (partial file, twin integration). Retail 1.000 0x4453a4-0x4453d5 (1 function, 49 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03: EditControl_g::selectionContains, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). Reduced layout, no vptr (no vtable is emitted).
struct Control_g;
struct VecCtrl_g
{
   int count;                  // +0
   char _pad0[8];
   Control_g **data;           // +0xc
   Control_g **begin() { return data; }
   Control_g **end() { return data + count; }
};
struct EditControl_g
{
   char _pad0[0x1004];
   VecCtrl_g selectedControls; // +0x1004
   bool selectionContains(Control_g *ctrl);
};

// 0x4453a4
bool EditControl_g::selectionContains(Control_g *ctrl)
{
   Control_g **i;
   for (i = selectedControls.begin(); i != selectedControls.end(); i++)
      if (ctrl == *i) return true;
   return false;
}
