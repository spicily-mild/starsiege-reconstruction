// Reconstruction (partial file of simGuiTicker_p1.cpp; ticker run 2026-11-26). Retail 1.000 0x4e0338-0x4e07d4 (onWake, layout, pointInControl, write, read, inspectRead, inspectWrite; onAdd 0x4e0308 is the twin J10F4e0308). Functions cut from the draft simGuiTicker_p1.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "tickerCtrl_p.h"
#include "inspect.h"

namespace SimGui
{

// retail RTTI 0x4c950c: SimGui::GuiPriorityDlgCtrl, 428 B, base Control (another file); the second cast of layout() names it. Local
// stand-in with the base only (GUESS: the 0x231bb child is the priority dialog's button bar). Workaround, see the ticker report.
class GuiPriorityDlgCtrl : public Control
{
};

// 0x4e0338 (slot 44)
void GuiTitleWin::onWake()
{
   layout();
}

// 0x4e0340
void GuiTitleWin::layout()
{
   if (tag != 0x231b9)
      return;
   TextWrap *body = dynamic_cast<TextWrap *>(findControlWithTag(0x231ba));
   GuiPriorityDlgCtrl *bar = dynamic_cast<GuiPriorityDlgCtrl *>(findControlWithTag(0x231bb));
   if (!body || !bar)
      return;
   Int32 h = body->getMinYExtent();
   body->extent.y = h;
   Int32 total = bar->extent.y + h + 0x28;
   if (total > 0xaa)
   {
      extent.y = total;
      body->position.y = 0x14;
   }
   else
   {
      extent.y = 0xaa;
      body->position.y = (((0xaa - bar->extent.y) - 0x28) - h >> 1) + 0x14;
   }
   bar->position.y = (extent.y - bar->extent.y) + -10;
   position.y = parent->extent.y - extent.y >> 1;
}

// 0x4e04b8 (slot 35)
bool GuiTitleWin::pointInControl(Point2I &pt)
{
   switch (style)
   {
      case 4:
      case 5:
      case 6:
      case 7:
         if (!root->inEditMode())
            return false;
   }
   return Parent::pointInControl(pt);
}

// 0x4e04e4 (slot 1)
Persistent::Base::Error GuiTitleWin::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(topDelta);
   sio.write(capGap);
   sio.write(style);
   return Parent::write(sio, version, user);
}

// 0x4e059c (slot 0)
Persistent::Base::Error GuiTitleWin::read( StreamIO &sio, int version, int user )
{
   Int32 dummy, s;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&topDelta);
   sio.read(&capGap);
   sio.read(&s);
   style = s;
   return Parent::read(sio, version, user);
}

// 0x4e0634 (slot 11)
void GuiTitleWin::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62251, capGap);
   Int32 s;
   insp->readSimTagPairList(0x62250, s);
   insp->read(0x62251, topDelta);
   setStyle(s);
}

// 0x4e071c (slot 12)
void GuiTitleWin::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62251, capGap);
   Int32 st = style;
   insp->writeSimTagPairList(0x62250, st, 8, 0x62252, 0, 0x62253, 1, 0x62254, 2, 0x62255, 3, 0x62256, 4, 0x62257, 5, 0x62258, 6, 0x62259, 7);
   insp->write(0x62251, topDelta);
}


};
