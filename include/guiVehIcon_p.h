// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehIcon, a small vehicle icon of the squad screen (the shape view of a vehicle with a
// picture frame, a highlight on mouse-over and a click message). Private header of recon/program/code/simGuiVehIcon*.cpp (nothing else includes it).
// Class name from the retail RTTI (verified: SimGui::GuiVehIcon 740 B = 0x2e4, base SimGui::GuiVehicleView, vtable 0x6d5390, 65 slots). Every member and function
// name except the vtable overrides is a GUESS (confidence 0.2-0.4). Sources read first (sources.py GuiVehIcon, GuiVehicleView, GuiShapeView): no Tribes relative;
// recon/include/guiShapeView_p.h (GuiShapeView, used as it is), vehCustController_p.h (a stand-in GuiVehicleView, NOT included here: this header declares the
// class on top of the real GuiShapeView; same size 716 B, +0x2c4 bool owns, +0x2c8 pointer; its setVehicle 0x4edecc / showFile 0x4ede44 names are taken from there).
// Layout evidence (constructor 0x4d1700, onAdd 0x502db0, onRender 0x502f2c, drawFrame 0x503094, inspect 0x50332c/0x5033c0, write 0x503448 / read 0x50358c):
//   +0x2c4 bool ownsVehicle (GuiVehicleView)   +0x2c8 Vehicle *vehicle (GuiVehicleView; onRender draws the shape view when it is set, else the picture)
//   +0x2cc Int32 bitmapTag   persisted + inspected (tag of the picture, selector IDBMP_*)   +0x2d0 Resource<GFXBitmap> picture (onAdd: Ghostherc_cybrid/_human.bmp;
//   inspectRead loads bitmapTag)   +0x2d4 Resource<GFXBitmapArray> frames (tag 0x2983a, onAdd sets attribute bit 0 on every bitmap)
//   +0x2d8 bool pressed (onAction sets, message 3 from the siblings clears)   +0x2dc float startYaw (onAdd: random angle, copied to yaw +0x254 by setVehicle)
//   +0x2e0 Int32 noFrame (persisted + inspected; the frame is drawn when it is 0)
#ifndef _GUIVEHICON_P_H_
#define _GUIVEHICON_P_H_

#include "guiShapeView_p.h"
#include "soundFX.h"
#include "simBase.h"

class Vehicle;

// the generator of this file (a file-level object at retail 0x722690, constructed with seed 0x8377 by the static initialiser 0x50367c; getInt = 0x645938)
class RandomGen
{
public:
   RandomGen(unsigned seed);   // 0x645878
   unsigned getInt();         // 0x645938
   float getFloat(float lo, float hi) { float range = hi - lo; return getInt() * 2.3283064e-10f * range + lo; }   // as vehicle_p.h (GUESS inline)
};

namespace SimGui
{

class GuiVehicleView : public GuiShapeView
{
private:
   typedef GuiShapeView Parent;
public:
   bool ownsVehicle;                    // +0x2c4
   char pad2c5[3];
   Vehicle *vehicle;                    // +0x2c8
   virtual void onRemove();             // slot 14 0x4edddc
   void setVehicle(Vehicle *v);         // 0x4edecc (GUESS 0.2)
   void showFile(const char *name);     // 0x4ede44 (GUESS 0.2)
   void loadVehicle(const char *a, const char *b);   // 0x4ede84 (GUESS 0.2: the second route in, a vehicle from memory: 0x467da0 loadVehicleFromMemory)
};

class GuiVehIcon : public GuiVehicleView
{
private:
   typedef GuiVehicleView Parent;
public:
   Int32 bitmapTag;                     // +0x2cc
   Resource<GFXBitmap> picture;         // +0x2d0
   Resource<GFXBitmapArray> frames;     // +0x2d4
   bool pressed;                        // +0x2d8
   char pad2d9[3];
   float startYaw;                      // +0x2dc
   Int32 noFrame;                       // +0x2e0

   virtual bool onAdd();                                                       // slot 13, 0x502db0
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x502f2c
   virtual void onMouseEnter(const Event &event);                              // Responder, 0x502ff0
   virtual void onMouseDown(const Event &event);                               // slot 54, 0x503028
   virtual void onAction();                                                    // slot 52, 0x50305c
   virtual DWORD onMessage(SimObject *sender, DWORD msg);                      // Responder, 0x50307c
   void drawFrame(GFXSurface *sfc, Point2I offset);                            // 0x503094 (GUESS 0.3)
   virtual void inspectRead(Inspect *insp);                                    // slot 11, 0x50332c
   virtual void inspectWrite(Inspect *insp);                                   // slot 12, 0x5033c0
   Persistent::Base::Error write( StreamIO &sio, int, int );                   // slot 1, 0x503448
   void setVehicle(Vehicle *v);                                                // 0x503544 (GUESS 0.3)
   void loadVehicle(const char *a, const char *b);                             // 0x50355c (GUESS 0.2)
   void showFile(const char *name);                                            // 0x503574 (GUESS 0.3)
   Persistent::Base::Error read( StreamIO &sio, int, int );                    // slot 0, 0x50358c
};

};

#endif //_GUIVEHICON_P_H_
