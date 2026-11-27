// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiHeadAnimate, the animated pilot portrait of the pilot screens (a Smacker video of a head
// that blinks and looks around at random times, with the same picture frame as GuiVehIcon; a still picture "Ghostpilot_cybrid/human.bmp" when no
// Smacker is open). Private header of recon/program/code/simGuiHeadAnimate*.cpp (nothing else includes it).
// Class name from the retail RTTI (verified: SimGui::GuiHeadAnimate 824 B = 0x338, base SimGui::SmackerCtrl@0 (0x30c, recon/include/smackerCtrl.h, used as it is),
// vtable 0x6db4e8 (64 slots), Responder vtable 0x6db5f0 at +0x6c). Every member and function name except the vtable overrides is a GUESS (0.2-0.4).
// Sources read first (sources.py GuiHeadAnimate): no Tribes relative, no fork header, not in the June 1999 build; sibling file simGuiVehIcon.cpp / guiVehIcon_p.h
// (same picture frame, same "Ghostherc_*" / "Ghostpilot_*" picture pair, same onAction/onMouseDown/onMessage/onMouseEnter code).
// Layout evidence (constructor 0x501e34, open 0x501edc, onAdd 0x502040, onPreRender 0x5022d0, onRender 0x502418, drawFrame 0x50262c, inspect 0x5028fc/0x5029bc):
//   +0x30c bool forceEnd   (setter 0x502624; onPreRender: when set and the video is not at frame 0x85, jump to frame 0x86 = the end; GUESS 0.2)
//   +0x310 Resource<GFXBitmap> picture     onAdd: Ghostpilot_cybrid.bmp or Ghostpilot_human.bmp; inspectRead loads bitmapTag into it
//   +0x314 Int32 bitmapTag                 persisted + inspected (selector IDBMP_*)
//   +0x318 int  nextClip      -1 = none, else 0..3: which of four idle clips plays after the pause (ctor -1, open/setVisible 0; onRender picks it at random)
//   +0x31c int  clipEnd       frame at which the current clip is over (1, 0x34, 100, 0x84; 0x85 = the end); onRender pauses the video there
//   +0x320 float pauseTime    random pause 1.5 .. 6.0 s before the next clip (onRender)     +0x324 float pauseStart  manager time when the pause began
//   +0x328 Resource<GFXBitmapArray> frames (tag 0x2983a, attribute bit 0 on each bitmap; as GuiVehIcon)
//   +0x32c Resource<GFXBitmap> still       the picture of the Smacker tag when no Smacker could be opened (open(): loadByTag)
//   +0x330 Int32 noFrame (persisted + inspected, tag 0x62265)   +0x334 bool pressed (onAction sets, message 3 from the siblings clears)
// ctor values: palStart (+0x2fc) = 1, palColors (+0x300) = 0x50.
#ifndef _GUIHEADANIMATE_P_H_
#define _GUIHEADANIMATE_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include "simResource.h"
#include "resManager.h"
#include "smackerCtrl.h"
#include "simGuiCanvas.h"
#include "soundFX.h"
#include "console.h"
#include "inspect.h"
#include "simBase.h"

// the generator of this file (a file-level object at retail 0x722294, constructed with seed 0x8377 by the static initialiser 0x502c54; as guiVehIcon_p.h / vehicle_p.h)
class RandomGen
{
public:
   RandomGen(unsigned seed);   // 0x645878
   unsigned getInt();         // 0x645938
   unsigned getInt(unsigned max);   // inline: getInt() scaled through 0x64dbf7
   float getFloat(float lo, float hi) { float range = hi - lo; return getInt() * 2.3283064e-10f * range + lo; }
};
unsigned __cdecl sub_64dbf7(unsigned a, unsigned b, unsigned c);   // 0x64dbf7 (a * b / c on 64 bits)
inline unsigned RandomGen::getInt(unsigned max) { unsigned r = getInt(); return sub_64dbf7(r, max, 0xffffffff); }

namespace SimGui
{

class GuiHeadAnimate : public SmackerCtrl
{
private:
   typedef SmackerCtrl Parent;
public:
   bool forceEnd;                       // +0x30c
   char pad30d[3];
   Resource<GFXBitmap> picture;         // +0x310
   Int32 bitmapTag;                     // +0x314
   int nextClip;                        // +0x318
   int clipEnd;                         // +0x31c
   float pauseTime;                     // +0x320
   float pauseStart;                    // +0x324
   Resource<GFXBitmapArray> frames;     // +0x328
   Resource<GFXBitmap> still;           // +0x32c
   Int32 noFrame;                       // +0x330
   bool pressed;                        // +0x334
   char pad335[3];

   GuiHeadAnimate();                                                           // 0x501e34
   void open(int tag);                                                         // 0x501edc (hides SmackerCtrl::open)
   void open(const char *name);                                                // 0x501f78
   virtual bool onAdd();                                                       // slot 13, 0x502040
   virtual void onMouseDown(const Event &event);                               // slot 54, 0x50215c
   virtual void onAction();                                                    // slot 52, 0x502190
   virtual void onMouseEnter(const Event &event);                              // Responder, 0x5028c4
   virtual DWORD onMessage(SimObject *sender, DWORD msg);                      // Responder, 0x5021b0
   void loadPalette();                                                         // 0x5021c8 (GUESS 0.3: the palette part of SmackerCtrl::update)
   virtual void setVisible(bool visible);                                      // slot 39, 0x502284
   virtual void onPreRender();                                                 // slot 43, 0x5022d0
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x502418
   void setForceEnd(bool f);                                                   // 0x502624
   void drawFrame(GFXSurface *sfc, Point2I offset);                            // 0x50262c (GUESS 0.3)
   virtual void inspectRead(Inspect *insp);                                    // slot 11, 0x5028fc
   virtual void inspectWrite(Inspect *insp);                                   // slot 12, 0x5029bc
   Persistent::Base::Error write( StreamIO &sio, int, int );                   // slot 1, 0x502a90
   Persistent::Base::Error read( StreamIO &sio, int, int );                    // slot 0, 0x502b84
};

};

#endif //_GUIHEADANIMATE_P_H_
