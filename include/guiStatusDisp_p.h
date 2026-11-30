// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiStatusDisp, a text control that shows a label, a number and an
// optional limit ("12 / 20", "none" for 0; the host/vehicle lab screens: guiServerInfo.cpp and vehCustController.cpp call the setters).
// Private header of recon/program/code/guiStatusDisp.cpp. Class name, size, base, vtables: retail RTTI (verified: 772 B = 0x304,
// SimGui::SimpleText@0, vtable 0x6d948c with 66 slots, Responder vtable 0x6d959c at +0x6c). Every member and function name except
// the vtable overrides is a GUESS (confidence 0.3-0.4, from the code shapes; no string or 1999 script names them).
//
// Layout (constructor 0x4f27cc, setValue 0x4f289c, setLabel 0x4f2920, onRender 0x4f29e0, persist 0x4f2cb8-0x4f2e6c):
//   +0x2e0 bool   normal        1: draw with the normal font (hFont), 0: with the disabled font; also gates the limit highlight
//   +0x2e1 bool   intMode       setIntValue sets it (value printed with "%.0f"), setValue clears it ("%.2f", one decimal kept)
//   +0x2e4 Int32  mode          ctor 1; setValue(which != 0) sets 2: the limit (+0x2fc) is shown after the value
//   +0x2e8 bool   shown         ctor 1; the control draws nothing when clear
//   +0x2ec char  *label         heap copy of the string of labelTag (setLabel), drawn after the value
//   +0x2f0 Int32  labelTag      persisted (inspect type 8, tags 130000-139999)
//   +0x2f4 Int32  valueX        persisted; x of the value (0: after the text and 10 px)
//   +0x2f8 float  values[2]     +0x2f8 value, +0x2fc limit
//   +0x300 bool   rightAlign    persisted; the value ends at the right edge
#ifndef _GUISTATUSDISP_P_H_
#define _GUISTATUSDISP_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include "simGuiSimpleText.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "simTagDictionary.h"
#include <string.h>
#include <stdio.h>

namespace SimGui
{

class GuiStatusDisp : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   bool normal;                          // +0x2e0
   bool intMode;                         // +0x2e1
   char pad2e2[2];
   Int32 mode;                           // +0x2e4
   bool shown;                           // +0x2e8
   char pad2e9[3];
   char *label;                          // +0x2ec
   Int32 labelTag;                       // +0x2f0
   Int32 valueX;                         // +0x2f4
   float values[2];                      // +0x2f8
   bool rightAlign;                      // +0x300
   char pad301[3];

   GuiStatusDisp();                      // 0x4f27cc
   virtual ~GuiStatusDisp();             // slot 7 (0x4cca38, another file)
   virtual bool onAdd();                 // slot 13, 0x4f2838
   virtual void onRemove();              // slot 14, 0x4f285c
   void setIntValue(int which, int value);   // 0x4f2878 (GUESS 0.3)
   void setValue(int which, float value);    // 0x4f289c (GUESS 0.3)
   void setLabel(Int32 tag);             // 0x4f2920 (GUESS 0.4)
   void formatTenths(char *buf, float v);    // 0x4f2994 (GUESS 0.2; never refers to this, no caller found)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4f29e0
   DECLARE_PERSISTENT(GuiStatusDisp);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4f2e6c
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4f2ddc
   void inspectRead(Inspect *insp);      // slot 11, 0x4f2cb8
   void inspectWrite(Inspect *insp);     // slot 12, 0x4f2d44
};

};

#endif //_GUISTATUSDISP_P_H_
