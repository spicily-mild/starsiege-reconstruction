// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiFireChainController, the weapon "fire chain" screen (three fire groups x
// the vehicle's mounts, as check boxes). Private header of recon/program/code/simGuiFireChainController*.cpp (nothing else includes it).
// The class name is verified (retail RTTI 0x4c8f74, 8740 B = 0x2224, base SimGui::GuiActiveArray@0 (8644 B = 0x21c4); vtable 0x6da6b0,
// 52 slots, Responder vtable 0x6da788 at +0x6c). Every member and function name that is not a vtable override is a GUESS (0.2-0.3):
// no string or script names this class; sources.py shows no Tribes/fork/debug-build relative.
// Layout evidence (constructor 0x4fc40c, onAdd 0x4fc454, setVehicle 0x4fc5fc, onRender 0x4fc83c):
//   +0x21ac numCols = 3 (GuiActiveArray member, set by the constructor)   +0x21b0 cellSize (0x19, 0x15) and +0x21b8 gap (0x5e, 0x2b): onAdd
//   +0x21c4 SimObject *polledSet  the vehicle whose weapons are shown (deleteNotify registered; cleared by onRemove / onDeleteNotify);
//           its +0x318 is the WeaponArray (vehicle_p.h), whose +0x60 mount count and +0x6c mount array (stride 0x138) are read here
//   +0x21c8 char title[0x54]      the string of tag 0x1fd47 (onAdd copies it; drawn centred over the first column)
//   +0x221c Resource<GFXFont>     tag 0x24e17 (onAdd)       +0x2220 int textShift = -3 (constructor; added to the text rows' y)
// The 18 children (tags 0x22b28..0x22b39) are GuiButton check boxes (style 5, message = tag) in rows of three (one per fire group).
#ifndef _GUIFIRECHAINCONTROLLER_P_H_
#define _GUIFIRECHAINCONTROLLER_P_H_

#include "Weapon.h"
#include "guiButton_p.h"
#include "guiActiveList.h"

extern WeaponData *findWeaponData(int id);        // 0x49839c

// the polled vehicle as this screen sees it: only the weapon array pointer at +0x318 (vehicle_p.h Vehicle::weapons)
struct FireChainVehicle : public SimObject
{
   char pad[0x318 - sizeof(SimObject)];
   WeaponArray *weapons;                          // +0x318
};

namespace SimGui
{

class GuiFireChainController : public GuiActiveArray
{
private:
   typedef GuiActiveArray Parent;

public:
   SimObject *polledSet;                 // +0x21c4
   char title[0x54];                     // +0x21c8
   Resource<GFXFont> font;               // +0x221c
   Int32 textShift;                      // +0x2220

   GuiFireChainController();             // 0x4fc40c
   bool onAdd();                         // 0x4fc454 slot 13
   void onRemove();                      // 0x4fc5bc slot 14
   void onDeleteNotify(SimObject *obj);  // 0x4fc5e4 slot 18
   void setVehicle(SimObject *obj);      // 0x4fc5fc (GUESS 0.3)
   void applyGroups();                   // 0x4fc774 (GUESS 0.3)
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x4fc83c slot 30
   DECLARE_PERSISTENT(GuiFireChainController);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // 0x4fcc24 slot 1
   Persistent::Base::Error read( StreamIO &sio, int, int );    // 0x4fcce4 slot 0
   void inspectRead(Inspect *insp);      // 0x4fcd90 slot 11
   void inspectWrite(Inspect *insp);     // 0x4fcd88 slot 12
};

};

#endif
