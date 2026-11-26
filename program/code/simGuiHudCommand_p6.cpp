// Reconstruction (partial file p6 of the HUD command menu, HudMtrCommand). Retail 1.000 0x527f58-0x5280e4 (addCommand, removeCommand and the static constructor/destructor of the two lists).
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
Vector<HudCmdEntry> cmdListAll;   // BSS 0x72b788 (static constructor 0x5280a4 follows removeCommand)
Vector<HudCmdEntry> cmdListSel;   // BSS 0x72b798

// 0x527f58 (GUESS 0.2): adds a command to the whole-squad (all) or selected-squadmates list; an existing one of that name is replaced
void HudMtrCommand::addCommand(const char *name, const char *command, bool all)
{
   removeCommand(name, all);
   HudCmdEntry e;
   e.name = stringTable.insert(name);
   e.command = stringTable.insert(command);
   if (all)
      cmdListAll.push_back(e);
   else
      cmdListSel.push_back(e);
   cmdDirty = true;
}

// 0x52802c (GUESS 0.2)
void HudMtrCommand::removeCommand(const char *name, bool all)
{
   StringTableEntry n = stringTable.insert(name);
   Vector<HudCmdEntry> *list = all ? &cmdListAll : &cmdListSel;
   for (int i = 0; i < list->size(); i++)
   {
      if (n == (*list)[i].name)
      {
         list->erase(i);
         cmdPage = 0;
         cmdDirty = true;
         return;
      }
   }
}

};
