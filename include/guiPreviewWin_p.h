// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPreviewWin (RTTI 748 B = 0x2ec, base SimpleText 736 B). Private header of
// recon/program/code/simGuiPreviewWin*.cpp (nothing else includes it). The class name is verified (RTTI); every member and helper name is a
// GUESS (confidence 0.2-0.4, from code shapes; the strings "%s.pal"/"%s.bmp" and the tags 0x2981e, 0x1fc21, 0x1fc22 are the only names).
// Layout evidence (Ghidra 0x4e0824, 0x4e0f5c, 0x4e1040): SimpleText fields at +0x1cc hFont, +0x1d0 hFontHL, +0x1d8 text[256], +0x2d8
// textVPosDelta; the added members:
//   +0x2e0 Resource<GFXBitmapArray> frame   loaded from tag 0x2981e by onAdd (loadFrame), two bitmaps [0] top corner, [1] bottom corner
//   +0x2e4 Resource<GFXPalette> palRes      "<name>.pal", its entries 10..99 are copied into the world palette by setBitmap
//   +0x2e8 Resource<GFXBitmap> preview      "<name>.bmp", the picture drawn stretched into the window by onRender
// Sources: tickerCtrl_p.h GuiTitleWin (same frame-window shape; sources.py showed no Tribes or fork class GuiPreviewWin).
#ifndef _GUIPREVIEWWIN_P_H_
#define _GUIPREVIEWWIN_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <g_pal.h>
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simResource.h"
#include "resManager.h"
#include "simGame.h"
#include "simWorld.h"
#include <stdio.h>
#include <string.h>

namespace SimGui
{

class GuiPreviewWin : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Resource<GFXBitmapArray> frame;       // +0x2e0
   Resource<GFXPalette> palRes;          // +0x2e4
   Resource<GFXBitmap> preview;          // +0x2e8

   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e0824
   virtual void onPreRender();           // slot 43, 0x4e081c (Control::setUpdate thunk)
   void loadFrame(Int32 tag);            // 0x4e0f5c (GUESS 0.4)
   virtual bool onAdd();                 // slot 13, 0x4e101c
   bool setBitmap(const char *name);     // 0x4e1040 (GUESS 0.4)
};

};

#endif //_GUIPREVIEWWIN_P_H_
