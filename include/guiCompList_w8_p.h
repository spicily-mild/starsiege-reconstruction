// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCompList, the list of components / weapons / skins of the vehicle lab
// (GuiVehCustController, vehCustController_p.h). W8 COPY of guiCompList_p.h (complistw8, 2026-12-05; the one change: setSelected declared, slot 66, 0x4e9b0c) for recon/program/code/guiCompList_w8*.cpp; original: Private header of recon/program/code/guiCompList*.cpp (nothing else includes it;
// vehCustController_p.h holds an empty stand-in `class GuiCompList : public GuiCellList` for the lab's own file).
// Class name verified (RTTI 0x4c8bbc, 808 B = 0x328, base GuiCellList@0 (guiCellList_p.h, 0x2f4 B), vtable 0x6d8900 (69 slots),
// Responder vtable 0x6d8a1c at +0x6c). EVERY member and function name below is a GUESS (0.3) unless a string or the scripts name it.
// Layout (constructor 0x4e80bc, buildComponentList 0x4e83ac, the stock functions 0x4e8698.., the Component constructor inlined at 0x4e87c8):
//   +0x2e0,+0x2e4 cellSize 30,30 (GuiCellList)   +0x1b0 onSelectedCursorTag 0x224d6 (as GuiBmpList)
//   +0x2f4 mountedId     the id of the part now mounted (stock functions add 1 for it; buildComponentList's fifth argument)
//   +0x2f8 kind          0..7 a component slot (index in the vehicle's list718), 8..13 a weapon slot, 14 skin list; ctor 8
//   +0x2fc MountInfo *   the weapon mount of a weapon slot (+4 level, +8 type, +0x58 default weapon id)
//   +0x300 techLevel     the tech level limit (0 = no limit)
//   +0x304 Vector<Component *> components  (count +0x304, capacity +0x308, increment/state +0x30c, array +0x310; ctor increment 5)
//   +0x314 Resource<GFXBitmapArray> frame  the three cell frame bitmaps (tag 0x29827; onAdd loads it)
//   +0x318 bool skinMode  (set by buildSkinList: the cells are skin files)   +0x31c SimObject *vehicle (clear/deleteNotify; a Vehicle)
//   +0x320 SaveGame::Inventory *inventory (0 = all; GUESS from vehCustController_p.h)   +0x324 bool (persisted: inspectWrite/Read)
// The inventory arrays: a[] +0x10 weapons by id, b[] +0x410 components by id (Script evidence: getVehicleStock / getComponentStock).
#ifndef _GUICOMPLIST_W8_P_H_
#define _GUICOMPLIST_W8_P_H_

#include "guiCellList_p.h"
#include "vehicle_p.h"
#include "mountable_p.h"
#include "SaveGame.h"
#include "dataBlockManager.h"
#include "simTagDictionary.h"
#include "stringTable.h"
#include <windows.h>
#include "guiStatusDisp_p.h"
#include "simGuiTextWrap.h"
#include "simGuiBitmapCtrl.h"
#include "SimGuiTextFormat.h"
#include "esShapeInstance.h"

// The 0x7208c0 weapon definitions are WeaponData (Weapon.h, via vehicle_p.h); the stand-in WeaponRecView went into it (H-005, 2026-12-01):
// name10..name70 -> smallBmp..lgDisabledBmp, f90 -> descriptionTag, flags94 -> techBase, shortNameTag/longNameTag -> tag/typeId,
// allowedAc -> loadName[0], allowed -> allowed.

CompRec *findComponent(int id);               // 0x4192a8 (component record by id; as vehCustController_p.h)

namespace SimGui
{

class GuiCompList : public GuiCellList
{
private:
   typedef GuiCellList Parent;

public:
   // retail 1.000: nested (RTTI 0x4cd154 Vector<SimGui::GuiCompList::Component *>; was SimGui::Component, 167th)
   // 0x38 B, the cell record (constructor inlined at 0x4e87c8 / 0x4e8c84; destructor inlined at 0x4e82b4)
   struct Component
   {
      int id;                        // +0 (component or weapon id; 0 = the empty cell)
      bool unavailable;              // +4 (the cell is drawn greyed: over the limits)
      int techLevel;                 // +8
      float combatValue;             // +0xc
      float mass;                    // +0x10
      int flags;                     // +0x14 (ctor 7: the tech base mask)
      int size;                      // +0x18
      int spec;                      // +0x1c
      Resource<GFXBitmap> small;     // +0x20
      Resource<GFXBitmap> smallDis;  // +0x24
      Resource<GFXBitmap> large;     // +0x28
      Resource<GFXBitmap> largeDis;  // +0x2c
      StringTableEntry label;        // +0x30
      StringTableEntry name;         // +0x34
      Component()
      {
         id = 0;
         unavailable = false;
         techLevel = 0;
         combatValue = 0;
         mass = 0;
         flags = 7;
         size = 0;
         spec = 0;
         label = 0;
         name = 0;
      }
   };
   Int32 mountedId;                      // +0x2f4
   Int32 kind;                           // +0x2f8
   MountInfo *mount;                     // +0x2fc
   Int32 techLevel;                      // +0x300
   Vector<Component *> components;       // +0x304
   Resource<GFXBitmapArray> frame;       // +0x314
   bool skinMode;                        // +0x318
   Vehicle *vehicle;                     // +0x31c
   SaveGame::Inventory *inventory;       // +0x320
   bool lockedStock;                     // +0x324

   GuiCompList();                                                      // 0x4e80bc
   virtual bool onAdd();                                               // slot 13, 0x4e8140
   void setVehicle(Vehicle *v);                                        // 0x4e816c
   virtual void onRemove();                                            // 0x4e81a0
   virtual void onDeleteNotify(SimObject *obj);                        // 0x4e81d0
   void loadFrame(int tag);                                            // 0x4e81f4
   void clearList();                                                   // 0x4e82b4
   void buildComponentList(int techLevel, int kind, int mountedId, MountInfo *mount);   // 0x4e83ac (vehicleLab__buildComponentList)
   void selectId(int id);                                              // 0x4e85b8
   unsigned allowedTypes(int slot);                                    // 0x4e85f0
   PairB *mountAt(int i)                                               // inline view of the vehicle's list718 (as vehCustController_p.h's LabMounts::at)
   {
      if (i < 0 || i >= vehicle->list718.size())
         return 0;
      return &vehicle->list718[i];
   }
   int getComponentStock(CompRec *c);                                  // 0x4e8698
   int getVehicleStock(WeaponData *w);                                 // 0x4e86e4 (weapons by id)
   bool swapComponentStock(int oldId, int newId);                      // 0x4e872c
   bool swapWeaponStock(int oldId, int newId);                         // 0x4e8780
   virtual void setSelected(Int32 index);                              // slot 66, 0x4e9b0c (GuiCellList::setSelected override; added in the w8 copy of the header)
   int buildSkinList();                                                // 0x4e87c8
   void addCell(int id);                                               // 0x4e8c84
   int getSelectedId();                                                // 0x4e9350
   virtual void onRenderCell(GFXSurface *sfc, Int32 index, Point2I offset);   // slot 67, 0x4e9374
   DECLARE_PERSISTENT(GuiCompList);
   void inspectRead(Inspect *insp);                                    // 0x4e9aac
   void inspectWrite(Inspect *insp);                                   // 0x4e9a48
};

};


// the answer of the object query 0x494 (as guiCompList_w7_p.h; +0x18 the shape instance)
struct SkinShapeQuery : public SimQuery
{
   int d04;
   unsigned char flag08;
   int pad0c;
   int d10, d14;
   ESShapeInstance *shape;              // +0x18 (answer)
   int thread;                          // +0x1c (answer)
   SkinShapeQuery() { type = 0x494; flag08 = 0; d10 = 0; d14 = 0; }
};

struct VehMounts { char pad[0x718]; Vector<PairB> list718; PairB *at(int i) { if (i < 0 || i >= list718.size()) return 0; return &list718[i]; } };
inline PairB *vehMountAt(Vehicle *v, int i) { PairB *r = 0; if (i >= 0 && i < v->list718.size()) r = &v->list718[i]; return r; }
// the vehicle lab control (tag 0x2259c; vehCustController_p.h's GuiVehCustController, which cannot be included next to this header): only the method used
namespace SimGui { class GuiVehCustController : public Control { public: void calculateVehicleStats(); /* 0x4f0184 */ }; }

#endif //_GUICOMPLIST_W8_P_H_
