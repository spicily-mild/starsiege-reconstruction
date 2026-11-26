// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCHelpCtrl (the IRC window's tooltip), back-port of Tribes
// FearGui::FGIRCHelpControl (tribes/program/code/fearGuiIRCHelpControl.cpp). Bounds (evidence): 0x4c1d3c is the constructor (calls
// HelpCtrl::HelpCtrl 0x5bafcc, TextFormat::TextFormat): the file start; the 8-byte Responder thunk 0x4c1d34 before it ends the
// GuiIRCConnectControl file. The file ends with the type-descriptor block 0x4c2190-0x4c24d4 (836 B, "SimGui::GuiIRCHelpCtrl",
// "SimGui::HelpCtrl", "SimGui::TextFormat", "SimGui::TextFormat::FontItem": export_gaps.csv 'type descriptor') right before the
// constructor of GuiIRCJoinControl 0x4c24d4. The class's getClass / TaggedClass are in another file's tail (no IMPLEMENT_PERSISTENT here).
#include "ircHelp_p.h"

namespace SimGui
{

// 0x4c1d3c
GuiIRCHelpCtrl::GuiIRCHelpCtrl()
: rsFont(NULL), lpszIRCHelpText(NULL)
{
   format.setFont(0, 0x251cc);
}

// 0x4c1d88 (slot 7)
GuiIRCHelpCtrl::~GuiIRCHelpCtrl()
{
}

// 0x4c1dec (slot 51)
void GuiIRCHelpCtrl::setHelpText(const char *lpszText, float, bool)
{
   Point2I pos = root->getCursorPos();
   const GFXBitmap *bmp = root->getCursorBmp();
   GFXSurface *sfc = root->getSurface();

   if (lpszIRCHelpText)
   {
      delete [] (char *)lpszIRCHelpText;
      lpszIRCHelpText = NULL;
   }

   if (lpszText)
   {
      lpszIRCHelpText = strnew(lpszText);

      if (!bool(rsFont))
      {
         rsFont = SimResource::loadByTag(root->getManager(), 0x251cc, true);
      }

      int iWidth = min(rsFont->getStrWidth(lpszIRCHelpText) + 8, (Int32)200);
      format.formatControlString(lpszIRCHelpText, iWidth - 5);
      int iHeight = format.getHeight() + 1;
      format.resize(Point2I(0, 0), Point2I(iWidth, iHeight));

      if (bmp)
      {
         pos.y += bmp->getHeight();
      }

      if (sfc)
      {
         if (pos.x + extent.x > (sfc->getWidth() - 3))
         {
            pos.x -= (pos.x + extent.x - (sfc->getWidth() - 3));
         }
         if (pos.y + extent.y > (sfc->getHeight() - 3))
         {
            pos.y -= (pos.y + extent.y - (sfc->getHeight() - 3));
         }
      }
      position.set(pos.x, pos.y);
      extent.set(iWidth, iHeight);
   }

   setUpdate();
}

// 0x4c2054 (slot 53)
void GuiIRCHelpCtrl::render(GFXSurface *sfc)
{
   if (lpszIRCHelpText)
   {
      sfc->drawRect2d_f(&RectI(position, Point2I(position.x + extent.x - 1, position.y + extent.y - 1)), 0xf7);
      sfc->drawRect2d(&RectI(position, Point2I(position.x + extent.x - 1, position.y + extent.y - 1)), 0xee);
      position.x += 4;
      position.y -= 2;
      format.onRender(sfc, position, Box2I(&position, &extent));
   }
}

};
