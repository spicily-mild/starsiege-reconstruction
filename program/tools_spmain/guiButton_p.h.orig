// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiButton, the multi-style button / check box of the game's dialogs. Private header of
// recon/program/code/simGuiButton*.cpp (nothing else includes it). Class name from the retail RTTI (verified); every member and function name except
// the vtable overrides is a GUESS (confidence 0.2-0.4). Sources (scripts/sources.py GuiButton, SimpleText; 2026-11-27): no Tribes relative of
// GuiButton (tribes_relatives: none), the base SimpleText is Tribes simGuiSimpleText.h (layout verified against retail: fontNameTag +0x1bc, hFont
// +0x1cc, text +0x1d8, textVPosDelta +0x2d8, alignment +0x2dc, size 0x2e0); recon/include already holds stand-in views of GuiButton (inputConfigDelegate_p.h
// check state +0x3d8 / index +0x410 / flag +0x418, guiChatRecieve_p.h) that stay as they are: they declare the same class in other TUs.
//
// RTTI (verified): SimGui::GuiButton 1052 B (0x41c), base SimGui::SimpleText@0, vtable 0x6d5fcc (68 slots), Responder vtable 0x6d60e4 at +0x6c.
// Layout (constructor 0x4d6fb8; the setters 0x4d71d8..0x4d7540; inspectRead 0x4d93bc / inspectWrite 0x4d96b8; read 0x4d92f0 / write 0x4d9204):
//   +0x2e0 Point2I bmpSize     stretch size of the bitmap (0 = natural size); setBitmap(name, w, h) also sets extent = (w+3, h+3)
//   +0x2e8 Int32 textLeft      ctor 0x13; read from inspect / persist (the x of the text in the check styles)
//   +0x2ec Int32 textShift     ctor 0x32; persisted first
//   +0x2f0 Resource<GFXBitmapArray> mountBma  "mount_size.pba" (4 bitmaps: l / m / x style marks), loaded by the style-1 render on first use
//   +0x2f4 .. +0x2fc Int32 label fonts (normal, highlighted, disabled) of the second text line; ctor 0x270fe
//   +0x300 Int32 labelTextTag; +0x304 Int32 labelVDelta; +0x308 char labelText[0x51] (the second text; bad tag / strncpy 0x4f)
//   +0x35c .. +0x364 Resource<GFXFont> label fonts (handles of the three tags)
//   +0x368 / +0x36c / +0x370 Int32 hotkey-label font tags (ctor 0x270fe, +0x36c never written); +0x374 tag, +0x378 vdelta, +0x37c char keyText[0x51]
//   +0x3d0 / +0x3d4 Resource<GFXFont> key fonts; +0x3d8 bool checked; +0x3dc Resource<GFXFont> multiFont (tag 0x251ec, onAdd)
//   +0x3e0 Resource<GFXBitmapArray> frames (tag 0x29818 from onAdd, 0x29827 for style 7); +0x3e4 Resource<GFXBitmap> bitmap; +0x3e8 Resource<GFXBitmap> back;
//   +0x3ec .. +0x3f8 Int32 back margins; +0x3fc Int32 pbaTag; +0x400 Int32 bmpTag (ctor 0x27130); +0x404 Resource<GFXBitmapArray> pba (style 5 / 6 / 7);
//   +0x408 bool lastActive (onPreRender); +0x40c Int32 style (0..8); +0x410 Int32 value; +0x414 Int32; +0x418 bool flag418
#ifndef _GUIBUTTON_P_H_
#define _GUIBUTTON_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <string.h>
#include "simBase.h"
#include "simResource.h"
#include "resManager.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simTagDictionary.h"
#include "soundFX.h"
#include "console.h"
#include "inspect.h"

namespace SimGui
{

class GuiButton : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   Point2I bmpSize;                          // +0x2e0
   Int32 textLeft;                           // +0x2e8
   Int32 textShift;                          // +0x2ec
   Resource<GFXBitmapArray> mountBma;        // +0x2f0
   Int32 labelFont;                          // +0x2f4
   Int32 labelFontHL;                        // +0x2f8
   Int32 labelFontDis;                       // +0x2fc
   Int32 labelTextTag;                       // +0x300
   Int32 labelVDelta;                        // +0x304
   char labelText[0x51];                     // +0x308
   char pad359[3];
   Resource<GFXFont> hLabelFont;             // +0x35c
   Resource<GFXFont> hLabelFontHL;           // +0x360
   Resource<GFXFont> hLabelFontDis;          // +0x364
   Int32 keyFont;                            // +0x368
   Int32 keyFontHL;                          // +0x36c
   Int32 keyFontDis;                         // +0x370
   Int32 keyTextTag;                         // +0x374
   Int32 keyVDelta;                          // +0x378
   char keyText[0x51];                       // +0x37c
   char pad3cd[3];
   Resource<GFXFont> hKeyFont;               // +0x3d0
   Resource<GFXFont> hKeyFontHL;             // +0x3d4
   bool checked;                             // +0x3d8
   char pad3d9[3];
   Resource<GFXFont> multiFont;              // +0x3dc
   Resource<GFXBitmapArray> frames;          // +0x3e0
   Resource<GFXBitmap> bitmap;               // +0x3e4
   Resource<GFXBitmap> back;                 // +0x3e8
   Int32 backLeft;                           // +0x3ec
   Int32 backTop;                            // +0x3f0
   Int32 backRight;                          // +0x3f4
   Int32 backBottom;                         // +0x3f8
   Int32 pbaTag;                             // +0x3fc
   Int32 bmpTag;                             // +0x400
   Resource<GFXBitmapArray> pba;             // +0x404
   bool lastActive;                          // +0x408
   char pad409[3];
   Int32 style;                              // +0x40c
   Int32 value;                              // +0x410
   Int32 field414;                           // +0x414
   bool flag418;                             // +0x418
   char pad419[3];

   GuiButton();                                          // 0x4d6fb8
   virtual void onAction();                              // slot 52, 0x4d7154
   void setBitmap(const char *name, Int32 w, Int32 h);   // 0x4d71d8 (GUESS 0.3)
   void setBack(const char *name, Int32 unused, Int32 top, Int32 left, Int32 bottom, Int32 right);   // 0x4d7270 (GUESS 0.3)
   void setBitmapTag(Int32 tag, Int32 w, Int32 h);       // 0x4d72d0 (GUESS 0.3)
   const char *getBitmapName();                          // 0x4d7370 (GUESS 0.3)
   void setLabelFont(Int32 tag);                         // 0x4d73ac (twin)
   void setLabelFontHL(Int32 tag);                       // 0x4d73e0 (twin)
   void setLabelFontDis(Int32 tag);                      // 0x4d7414 (twin)
   void setLabelTextTag(Int32 tag);                      // 0x4d7448 (GUESS 0.3)
   void setLabelText(const char *txt);                   // 0x4d7458 (GUESS 0.3)
   void setKeyFont(Int32 tag);                           // 0x4d74c8 (GUESS 0.3)
   void setKeyFontDis(Int32 tag);                        // 0x4d74fc (GUESS 0.3)
   void setKeyTextTag(Int32 tag);                        // 0x4d7530 (GUESS 0.3)
   void setKeyText(const char *txt);                     // 0x4d7540 (GUESS 0.3)
   virtual void onMouseEnter(const Event &event);        // slot 66 (a Responder override), 0x4d75b0
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 67 (a Responder override), 0x4d71a4
   virtual void onMouseLeave(const Event &event);        // Responder, 0x4d75e8
   virtual void onPreRender();                           // slot 43, 0x4d75f0
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4d760c
   void renderStyle6(GFXSurface *sfc, Point2I offset);   // 0x4d76d8 (GUESS 0.2)
   void renderStyle7(GFXSurface *sfc, Point2I offset);   // 0x4d78d0 (GUESS 0.2)
   void renderDefault(GFXSurface *sfc, Point2I offset);  // 0x4d7e4c (GUESS 0.2)
   void renderPlain(GFXSurface *sfc, Point2I offset);    // 0x4d8410 (styles 0..2, GUESS 0.2)
   Int32 getTextWidth();                                 // 0x4d87d0 (GUESS 0.3)
   void setStyle(Int32 newStyle);                        // 0x4d8878 (GUESS 0.3)
   void renderStyle5(GFXSurface *sfc, Point2I offset);   // 0x4d8db0 (GUESS 0.2)
   void renderCheck(GFXSurface *sfc, Point2I offset);    // 0x4d8e80 (styles 4, 8; GUESS 0.2)
   void loadFrames(Int32 tag);                           // 0x4d9068 (GUESS 0.3)
   void setPbaTag(Int32 tag);                            // 0x4d914c (GUESS 0.3)
   void loadPba(const char *name);                       // 0x4d9178 (GUESS 0.3)
   virtual bool onAdd();                                 // slot 13, 0x4d91a8
   void inspectRead(Inspect *insp);                      // slot 11, 0x4d93bc
   void inspectWrite(Inspect *insp);                     // slot 12, 0x4d96b8
   DECLARE_PERSISTENT(GuiButton);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4d9204
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4d92f0
};

// SimGui::Gui2ndCDButton (RTTI 1052 B, base GuiButton, vtable 0x6d5b40): only onAction is in this file (its constructor is elsewhere)
class Gui2ndCDButton : public GuiButton
{
public:
   virtual void onAction();                              // 0x4d9a5c
};

};

extern void flushSearchPath(const char *path);         // 0x460e10 (another file, name from inputConfigDelegate_p.h)
class Redbook;
extern Redbook *getRedbookObj();                       // 0x55aa48 (see guiSlider.cpp)

#endif
