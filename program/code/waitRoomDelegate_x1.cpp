// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part x1 of waitRoomDelegate.cpp: retail 0x53def4-0x53e040 (checkVehicleAllowed, 329 B + pad).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there). The literal "Your Vehicle Type ..." is in this function; see swap_preflight.
// Spelling: retail compares `edi, ecx` (playerId first); `playerId == (int) manager->getId()` gives that, the plain form emits `cmp ecx, edi` (wa_waitroom, 2026-12-03).
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53def4: the server answered a ready request (reason: 1..4 = why the player's vehicle was refused)
void WaitRoomDelegate::checkVehicleAllowed(int playerId, int reason)
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientChanged(playerId);
   if (playerId == (int) manager->getId())
   {
      PlayerManager *pm = findPlayerManager(manager);
      if (pm)
      {
         PlayerRep_g *rep = pm->findClient(playerId);
         if (rep)
         {
            if (ready && !rep->flagC8)
            {
               setButtonsEnabled(false);
               switch (reason)
               {
               case 1:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd41));
                  break;
               case 2:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd48));
                  break;
               case 3:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd49));
                  break;
               case 4:
                  Console->setVariable("Dlg::Error", "Your Vehicle Type is not allowed on this server");
                  break;
               }
               canvas->onMessage(0, 0x1adb4);
               ready = false;
            }
            updateButtons();
         }
      }
   }
}

};
