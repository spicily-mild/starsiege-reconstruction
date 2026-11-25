// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x514610-0x5146a4). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
#include "simAction.h"         // for their literals only: retail _DATA starts with ".sae .dtb .dtf" (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include <g_surfac.h>
#include <g_font.h>
#include "code/simGuiHudM.h"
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

// 0x514610 (slot 0)
Persistent::Base::Error HudMtrCtrl::read(StreamIO &sio, int a, int b)
{
   for (int i = 0; i < 2; i++)
   {
      Int32 *p0 = &resourceSets[i].tag0;
      sio.read(4, p0);
      Int32 *p1 = &resourceSets[i].tag1;
      sio.read(4, p1);
   }
   return HudBaseCtrl::read(sio, a, b);
}

}; // namespace SimGui
