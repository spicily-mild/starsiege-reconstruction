// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x513db0-0x513e00). Cut from recon/program/code/simGuiHudMtrCtrl.new.cpp (b_hudmtrctrl, exact there).
// Bounds (evidence): the file starts with the HudMtrCtrl constructor 0x5137a4 (vtable 0x6ddf94) and ends with the Vector<int> instances (dtor 0x5146a4,
// ctor 0x5146d4, resize 0x5146f0), the inline virtual slot 68 (0x514788), the nine 8-byte Responder thunks and the 252-byte block (0x5147d0); the Radar
// class (ctor 0x5148cc, vtable 0x6de170) is the next file.
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include "hudManager_p.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "editor.strings.h"
#include "darkstar.strings.h"
#include "simResource.h"
#include <string.h>

namespace SimGui
{

struct MtrBlock { Int32 w[5]; };      // the 20 bytes kind..boxB of a layout entry / mtrState..0x238 (copied by rep movsd)
// 0x513db0 (GUESS 0.2 name)
void HudMtrCtrl::playSound(int id)
{
   Sfx::Manager::Play(manager, id);   // the soundFX.h inline (was: findObject(0x15) and play by hand, 91.7%)
}

// 0x513dd0 (slot 65)
void HudMtrCtrl::hudSlot65(int p)
{
   HudBaseCtrl::hudSlot65(p);
   extent = resourceSets[hudMode].size;
}

}; // namespace SimGui
