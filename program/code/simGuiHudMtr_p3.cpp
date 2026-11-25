// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 0x513e00-0x513e70). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).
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

// 0x513e00 (slot 30)
void HudMtrCtrl::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudFlag1c8 && mtrFlag1e8)
   {
      RectI box(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
      sfc->drawRect2d(&box, hudFlag1d0 ? 0xf0 : 0xf1);
   }
}

}; // namespace SimGui
