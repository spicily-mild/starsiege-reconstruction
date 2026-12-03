// Reconstruction (retail 1.000 0x50b8a0-0x50ba2c, Starsiege-only class SimGui::HudCloseBox, RTTI 636 B). The file name is a GUESS 0.3.
// File bounds: ctor 0x50b8a0 (first user of vtable 0x6dcec8 and Responder vtable 0x6dcfdc), setter 0x50b8d4, onAction 0x50b8dc, onRender 0x50b92c,
// inline virtuals 0x50b9d0/0x50b9d4, Responder thunks 0x50b9dc-0x50ba24 (end marker), then HudMeterCheckBox's ctor 0x50ba2c.
// 0x50b9c8 is HudSimpleText::getMouseCursorTag (shared). Names are GUESSES (0.3), see include/simGuiHudCloseBox.h.
#include <g_surfac.h>
#include "simGuiHudCloseBox.h"
#include "simGuiCanvas.h"

namespace SimGui
{

// GUESS 0.2: a cast helper of the 1999 file, as in hudMeterCheckBox.cpp (retail keeps the cast's argument in a register)
template <class T, class S> inline T *castTo(S *p)
{
   return dynamic_cast<T *>(p);
}

// 0x50b8a0
HudCloseBox::HudCloseBox()
{
   onSelectedCursorTag = 0x224d6;
   active = true;
   targetTag = 0;
}

// 0x50b8d4
void HudCloseBox::setTargetTag(Int32 tag)
{
   targetTag = tag;
}

// 0x50b8dc (slot 52)
void HudCloseBox::onAction()
{
   HudMtrCtrl *m = castTo<HudMtrCtrl>(root->getContentControl()->findControlWithTag(targetTag));
   if (m)
      m->hudSlot71(1);
}

// 0x50b92c (slot 30)
void HudCloseBox::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   int color = 0xf6;
   if (!stateOver && !stateDepressed)
      color--;
   RectI r(offset.x, offset.y, offset.x + extent.x - 1, offset.y + extent.y - 1);
   sfc->drawRect2d(&r, color);
   sfc->drawLine2d(&r.upperL, &r.lowerR, color);
   int t = r.upperL.y;
   r.upperL.y = r.lowerR.y;
   r.lowerR.y = t;
   sfc->drawLine2d(&r.upperL, &r.lowerR, color);
}

}
