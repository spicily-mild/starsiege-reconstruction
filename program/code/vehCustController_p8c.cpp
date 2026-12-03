// Reconstruction (retail 1.000), Starsiege-only: part 8c of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4f1004 saveEditFieldFocus alone (to 0x4f10c0, where p9 starts). Names are GUESSES (vehCustController_p.h). A part has no constructor, so it
// emits no vtable. Its data is only the 84-byte initialiser of `text` at retail 0x6d9098 (dword-aligned); the ".sae" that vehicle_p.h brings in front of it is the
// 1999 file's single copy elsewhere (quirk O3b, the delinker strips it). initVehicleSave 0x4f0f54 (exact) cannot be a part: its "" is at 0x6d9302, inside the
// file's literal pool and not dword-aligned (2026-11-23).
#include "vehCustController_p.h"

namespace SimGui
{

// R13 placement workaround (2026-12-03, tables/workarounds.csv): in the 1999 file `text` below is a local `char text[81] = ""` whose
// 84-byte initialiser Borland lays at the file's data start (retail 0x6d9098), before the literals of q1/q2/q3 whose code comes
// before this part. Link order cannot put this part's _DATA there, so the initialiser is a named block that part 1 (code 0x4eea24,
// the file's first) defines, and the local is copied from it as a struct (same rep movsd/movsb). Name is a stand-in (sources.py: none).
struct VccSaveText { char c[81]; };
extern VccSaveText vccSaveTextInit;

// 0x4f1004 (vehicleLab__saveEditFieldFocus): the save button is active when the name field holds more than white space
void GuiVehCustController::saveEditFieldFocus()
{
   GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(findControlWithTag(0x22575));
   VccSaveText text = vccSaveTextInit;
   if (edit)
      edit->getText(text.c);
   char *p = text.c;
   while (*p && isspace(*p))
      p++;
   SimpleText *button = dynamic_cast<SimpleText *>(findControlWithTag(0x22576));
   if (button)
      button->active = *p != 0;
   setUpdate();
}

};
