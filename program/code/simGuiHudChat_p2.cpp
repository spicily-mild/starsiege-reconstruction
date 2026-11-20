// Reconstruction (partial file p2 of the HUD chat window, HudMtrChatRecieve). Retail 1.000 0x5251dc-0x525230 (setChatSize).
// Cut from recon/program/code/simGuiHudChat.cpp (work draft). Names are GUESSES, see simGuiHud2.h.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud2.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x5251dc
bool HudMtrChatRecieve::setChatSize(int n)
{
   if (n < 0 || n >= 3)
      return false;
   chatSize = n;
   hudSlot65(hudMode);
   hudSlot63(hudScale);
   hudSlot70();
   return true;
}

};
