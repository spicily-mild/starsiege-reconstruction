// Reconstruction (partial file p5 of the HUD command menu, HudMtrCommand). Retail 1.000 0x527c48-0x527c7c (pageCount).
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

// 0x527c48 (GUESS 0.3): the number of pages of nine
int HudMtrCommand::pageCount(bool all)
{
   Vector<HudCmdEntry> *list = all ? &cmdListAll : &cmdListSel;
   int n = list->size() / 9;
   if (list->size() % 9 != 0)
      n++;
   return n;
}

};
