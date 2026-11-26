// Reconstruction (partial file p3 of the HUD command menu, HudMtrCommand). Retail 1.000 0x5279e8-0x527b28 (mapKeys, unmapKeys, processEvent).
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

// 0x5279e8 (GUESS 0.3): maps the keys 1..9, 0, ESC to the action 0x7a193 and puts the map on the action handler
void HudMtrCommand::mapKeys()
{
   if (keyMap.map.size() == 0)
   {
      keyMap.clear();
      SimInputEvent ev;
      ev.deviceInst = 0;
      ev.fValue = 0;
      ev.deviceType = 3;
      ev.objType = 10;
      ev.action = 1;
      ev.modifier = 0;
      SimActionEvent act;
      act.action = 0x7a193;
      act.fValue = -1.0f;
      for (int i = 0; i < 11; i++)
      {
         ev.objInst = cmdKeys[i];
         act.fValue = (float) i;
         keyMap.mapEvent(&ev, &act, 2);
      }
   }
   SimActionHandler::find(manager)->push(this, &keyMap);
}

// 0x527aec (GUESS 0.3)
void HudMtrCommand::unmapKeys()
{
   SimActionHandler::find(manager)->pop(this, &keyMap);
}

// 0x527b10 (slot 8)
bool HudMtrCommand::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
      case 0x40b:
         return onActionEvent(static_cast<const SimActionEvent *>(ev));
   }
   return HudMtrCtrl::processEvent(ev);
}

};
