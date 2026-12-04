// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/simGuiProfilePack.cpp (SimGui::GuiProfilePack,
// the picture grid of the player-profile screen: the pilot faces of faces\*.bmp or the squad logos of logos\*.bmp). Nothing else
// includes it. The class name is the retail RTTI name (verified); member and function names are GUESSES (0.3) unless noted.
// sources.py GuiProfilePack: no Tribes, fork, Tribes 2 or June 1999 debug-build relative; ArrayCtrl, ActiveCtrl, Control, Vector,
// Resource, GFXBitmapArray, StringTable and Inspect are used as the Tribes/recon headers declare them (ArrayCtrl is swapped,
// recon/simgui/code/simGuiArrayCtrl.cpp, with the Tribes header).
//
// RTTI (verified): SimGui::GuiProfilePack 512 B (0x200), base SimGui::ArrayCtrl@0 (0x1e4: Tribes ArrayCtrl ends with mouseOverCell
//   at +0x1dc; size +0x1c4, cellSize +0x1cc, selectedCell +0x1d4 as the users here show), vtable 0x6d5e10 (69 slots, no new
//   virtual), Responder vtable 0x6d5f2c at +0x6c.
// Layout (constructor 0x4d63f4, destructor 0x4d6444 and the users in this file):
//   +0x1e4 Resource<GFXBitmapArray> frameBitmaps   tag 0x29827, loaded by onAdd; bitmaps 0..2 get BMA_TRANSPARENT; onRenderCell
//          draws bitmap 2 (selected) or 1 at the four cell corners with flip 0..3 (bitmap 0 is never drawn here)
//   +0x1e8 Vector<Entry *> entries   (16 B, chunk 5; count +0x1e8, size +0x1ec, array +0x1f4; the Vector<Entry*> instances
//          0x4d6e7c destructor, 0x4d6eac constructor, 0x4d6ec8 resize are in this file)
//   +0x1f8 bool ascending   (set true by loadProfiles; setAscending reverses the entries when it changes; GUESS meaning)
//   +0x1fc Int32 profileType   (0 = faces, 1 = logos; persisted by read/write after 8 zero dwords, inspected under tag 0x10c8fd)
//   = 0x200.
// Entry (8 B, operator new 8): +0 StringTableEntry name (the file path "faces\x.bmp"), +4 Resource<GFXBitmap> bitmap.
#ifndef _GUIPROFILEPACK_P_H_
#define _GUIPROFILEPACK_P_H_

#include <g_surfac.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <tVector.h>
#include "simResource.h"
#include "resManager.h"
#include "simGuiArrayCtrl.h"
#include "inspect.h"
#include "stringTable.h"

namespace SimGui
{

class GuiProfilePack : public ArrayCtrl
{
private:
   typedef ArrayCtrl Parent;
public:
   struct CellItem
   // retail RTTI: Vector<SimGui::GuiProfilePack::CellItem *> (descriptor 0x4cc0d8); was Entry (166th)
   {
      StringTableEntry name;
      Resource<GFXBitmap> bitmap;
   };
   Resource<GFXBitmapArray> frameBitmaps;   // +0x1e4
   Vector<CellItem *> entries;                  // +0x1e8
   bool ascending;                           // +0x1f8
   Int32 profileType;                        // +0x1fc

   GuiProfilePack();                         // 0x4d63f4
   ~GuiProfilePack();                        // 0x4d6444 (slot 7)
   bool onAdd();                             // 0x4d64a8 (slot 13)
   void onRemove();                          // 0x4d6550 (slot 14)
   void clearEntries();                      // 0x4d6564 (GUESS name)
   void loadProfiles(Int32 type);            // 0x4d65b8 (GUESS name)
   void setAscending(bool asc);              // 0x4d67cc (GUESS name)
   void onMouseMove(const Event &event);     // 0x4d6860 (slot 53)
   void setSelected(const char *name);       // 0x4d6888 (GUESS name)
   StringTableEntry getSelected();           // 0x4d68e8 (GUESS name)
   bool cellSelected(Point2I cell);          // 0x4d6928 (slot 62)
   void onPreRender();                       // 0x4d6978 (slot 43)
   void onRenderCell(GFXSurface *sfc, Point2I offset, Point2I cell, bool selected, bool mouseOver);   // 0x4d6980 (slot 66)
   void inspectWrite(Inspect *insp);         // 0x4d6c5c (slot 12)
   void inspectRead(Inspect *insp);          // 0x4d6c9c (slot 11)
   DECLARE_PERSISTENT(GuiProfilePack);
   Persistent::Base::Error read( StreamIO &sio, int, int );    // 0x4d6ce8 (slot 0)
   Persistent::Base::Error write( StreamIO &sio, int, int );   // 0x4d6da4 (slot 1)
};

};

#endif
