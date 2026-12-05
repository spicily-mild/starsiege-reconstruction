// Reconstruction (partial file, Starsiege-only; retail 1.000 0x4453d8 selectionAdd (60 B) and 0x445414 selectionRemove (108 B)). These two are NOT Turret code:
// they sit between Turret functions in the retail order, but the selection vector at +0x1004 and the neighbour 0x4453a4 (swapped twin EditControlSel_4453a4.cpp:
// EditControl_g::selectionContains, a GUESS name 0.3) belong to a GUI selection class (class and member names GUESSES 0.3, taken from that twin).
// Found by turretw7 (2026-12-05): the brief listed them as Turret functions. The vector is a Tribes Vector<Control_g*> (count +0x1004, size +0x1008, array +0x1010).
#include "tVector.h"

struct Control_g;
struct EditControl_g
{
   char _pad0[0x1004];
   Vector<Control_g *> selectedControls;   // +0x1004
   bool selectionContains(Control_g *ctrl);
   void selectionAdd(Control_g *ctrl);

};

// 0x4453d8
void EditControl_g::selectionAdd(Control_g *ctrl)
{
   if (!selectionContains(ctrl))
      selectedControls.push_back(ctrl);
}
