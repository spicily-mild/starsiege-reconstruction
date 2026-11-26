// Reconstruction (partial file p4 of the HUD command menu, HudMtrCommand). Retail 1.000 0x526f94-0x526fc8 (onAdd, onRemove).
// Cut from recon/program/code/simGuiHudCommand.cpp (the whole-file work draft with the evidence and the functions not yet exact). Names are GUESSES, see include/simGuiHudCommand.h.
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>
#include <stdio.h>
#include "console.h"
#include "vehicle_p.h"
#include "simGuiHudCommand.h"
#include "simTagDictionary.h"
#include "simResource.h"

namespace SimGui
{

extern int cmdPage;
extern bool cmdDirty;
extern bool cmdAll;
extern bool cmdOpen;
extern bool cmdSel[3];
extern int cmdSquadIdx[3];
extern int cmdKeys[11];
extern Vector<HudCmdEntry> cmdListAll;
extern Vector<HudCmdEntry> cmdListSel;

// 0x526f94 (slot 13)
bool HudMtrCommand::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   return true;
}

// 0x526fac (slot 14)
void HudMtrCommand::onRemove()
{
   cmdOpen = false;
   unmapKeys();
   HudMtrCtrl::onRemove();
}

};
