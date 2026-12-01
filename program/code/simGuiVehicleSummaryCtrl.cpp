// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehicleSummaryCtrl (functions of retail 0x4da8fc-0x4dacc8).
// Layout and names: guiVehicleSummaryCtrl_p.h (names GUESSES 0.3).
// Bounds (evidence, run vehiclesumma 2026-12-01): the file starts at the constructor 0x4da8fc (the only user of vtable 0x6d63d0); the header helper set
// before it, 0x4da808-0x4da8fc, is helperSet_4da808.cpp. After showVehicle (0x4daa30-0x4dacc8, whose float constants end at 0x4dacc8) comes the
// header helper set 0x4dacc8-0x4dadbc (helperSet_4dacc8.cpp), then the GuiSquadSummaryCtrl constructor 0x4dadbc (simGuiSquadSummaryCtrl.cpp).
// Data: the header literals ".dtb"/".dtf"/".sae" (C38), then ".veh" ".fvh" "%.2f" "%.2f" 0x6d63af-0x6d63c3 (end on the dword 0x6d63c4), the type
// descriptor pointer and vtable 0x6d63d0.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal (C38)
#include "grdFile.h"
#include "simAction.h"
#include "guiVehicleSummaryCtrl_p.h"

namespace SimGui
{

// 0x4da8fc
GuiVehicleSummaryCtrl::GuiVehicleSummaryCtrl()
{
}

// 0x4da918 (slot 7, the deleting destructor)
GuiVehicleSummaryCtrl::~GuiVehicleSummaryCtrl()
{
}

// 0x4da94c (slot 44)
void GuiVehicleSummaryCtrl::onWake()
{
   name = dynamic_cast<TextWrap *>(findControlWithTag(0x2338f));
   speed = dynamic_cast<SimpleText *>(findControlWithTag(0x23390));
   mass = dynamic_cast<SimpleText *>(findControlWithTag(0x23391));
   icon = dynamic_cast<GuiVehicleView *>(findControlWithTag(0x23392));
   icon->autoRotate = false;
}

// 0x4daa30 (GUESS 0.3): the name, top speed and mass of the vehicle in blob `slot`
void GuiVehicleSummaryCtrl::showVehicle(int slot)
{
   SaveGame::Blob blob = gSaveGame.blobs[slot];
   float f;
   char out[256];
   char buf[256];
   icon->loadVehicle(blob.size, blob.data);
   Vehicle *v = icon->vehicle;
   strcpy(buf, v->getDisplayName());
   int len = strlen(buf);
   if (len > 4)
   {
      if (stricmp(buf + len - 4, ".veh") == 0)
         buf[len - 4] = 0;
      else if (stricmp(buf + len - 4, ".fvh") == 0)
         buf[len - 4] = 0;
   }
   name->setText(buf);
   f = (int)(((((EngineTerm &)v->obj374).term() > v->def->turn7c ? v->def->turn7c : ((EngineTerm &)v->obj374).term()) * 3.6f + 0.05f) * 10.0f) * 0.1L;
   sprintf(out, "%.2f", f + 0.005f);
   len = strlen(out);
   out[len - 1] = 0;
   speed->setText(out);
   f = (int)((v->mass414 + 0.05f) * 10.0f) * 0.1L;
   sprintf(out, "%.2f", f + 0.005f);
   len = strlen(out);
   out[len - 1] = 0;
   mass->setText(out);
}

};
