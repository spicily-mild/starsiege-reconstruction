// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActionList, the key-binding list of the input-configuration screen.
// Private header of recon/program/code/guiActionList*.cpp (nothing else includes it). Not a 1999 header: every member and function
// name except the RTTI names is a GUESS (confidence 0.3-0.5, from the strings, the 1999 script actionTable.cs and the callers in
// inputConfigDelegate_p.h). RTTI (verified): SimGui::GuiActionList 888 B (0x378), base SimGui::GuiFancyList@0 (864 B, 0x360),
// vtable 0x6dbac4 (73 slots; Responder vtable 0x6dbbf0 at +0x6c, ten thunks "add eax,-0x6c" 0x506618-0x506660).
//
// Layout evidence (retail 1.000, constructor 0x5046ec, onAdd 0x504784, 0x505734, 0x505960, 0x505b08):
//   +0x360 ActionListMap *defaultMap   the entry whose name is tag 0x7a443's string (0x505734 sets it; 0x5055bc reads it)
//   +0x364 Vector<ActionListMap*> maps (0x10 B: count, capacity, chunk 5 (ctor 0x5046ec), array at +0x370), one entry per
//          InputConfig::Plugin::actionMapTypes element (global Vector 0x71d3d0, elements ActionMapType: name, description)
//   +0x374 ActionListMap *current       the displayed entry (0x5055bc sets it from the combo's selection)
//   total 0x378. Constructor also sets inherited members: numColumns (0x2e4) = 8, fixedSize (0x2f0) = (1, 0), tags at 0x1c0/0x1c4
//   (SimpleText fonts, 0x251de/0x251df), varPrefix (0x33c) = "$client::GFLAction", 0x84/0x1b8 = 0x234df (tag of the control).
//   ActionListMap (0x10 B, allocated by operator new at 0x505734): Resource<SimActionMap> +0, int unpairedCount +4 (row count
//   shown: bindings minus the make/break pairs folded into one row), StringTableEntry name +8 (actionMapTypes[i]->name),
//   const char *file +0xc (->description, the .sae file name given to ResourceManager::load).
//   Row = SimActionMap::Node (0x74 B, tribes simAction.h: BitSet32 flags, SimActionEvent action 0x38 B, SimInputEvent event 0x30 B at
//   +0x3c, extraDataA +0x6c = the paired break node, extraDataB +0x70 = the action's display text).
#ifndef _GUIACTIONLIST_H_
#define _GUIACTIONLIST_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiFancyList.h"
#include "console.h"
#include "simAction.h"
#include "simConsolePlugin.h"
#include "simInputPlugin.h"
#include "simResource.h"
#include "simInput.h"
#include "simTagDictionary.h"
#include "stringTable.h"
#include "tVector.h"
#include "resManager.h"
#include <string.h>
#include <stdio.h>

// ---- a view of InputConfig::Plugin (as in inputConfigDelegate_p.h: the statics are private in inputConfig.h, same qualified names)
namespace InputConfig
{
struct ButtonDefault { bool makeBreakPaired; float makeValue; float breakValue; StringTableEntry moreInfo; };          // 0x10 B
struct AxialDefault { bool axisFlipped; bool centered; float deadzone; float scale; int rangeType; StringTableEntry moreInfo; };   // 0x14 B
struct ActionDefault { int tag; Vector<ButtonDefault> buttons; Vector<AxialDefault> axials; };                         // 0x24 B
struct ActionMapType { StringTableEntry name; StringTableEntry description; Vector<Int32> allowed; };                   // 0x18 B
class Plugin
{
public:
   static Vector<ActionMapType *> actionMapTypes;       // 0x71d3d0
   static ActionDefault *findAction(int tag);           // 0x40cf80
};
};

#include "m_qsort.h"      // 0x55ced4, the register-convention qsort of the reconstruction

namespace SimGui
{

struct ActionListMap                 // 0x10 B (names GUESSES 0.4)
{
   Resource<SimActionMap> map;       // +0
   int unpaired;                     // +4
   StringTableEntry name;            // +8
   const char *file;                 // +0xc
};

struct ActionBinding                 // 0x3c B element of the list findBindings() fills: one binding that uses an event (GUESS 0.4)
{
   StringTableEntry name;            // +0 the action map's name
   int tag;                          // +4 the action tag
   ActionListMap *map;               // +8
   SimInputEvent event;              // +0xc (0x30 B)
};

class GuiActionList : public GuiFancyList
{
   typedef GuiFancyList Parent;
public:
   ActionListMap *defaultMap;               // +0x360
   Vector<ActionListMap *> maps;            // +0x364
   ActionListMap *current;                  // +0x374

   GuiActionList();                         // 0x5046ec
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5b64, another file)
   virtual ~GuiActionList();                // slot 7 (0x4cbf10, another file)
   virtual bool onAdd();                    // slot 13, 0x504784
   virtual void onRemove();                 // slot 14, 0x504a10
   virtual void onWake();                   // slot 44, 0x5055b8
   virtual void sort();                     // slot 66, 0x5049b8
   virtual void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // slot 72, 0x5053f8

   const char *valueText(SimActionMap::Node *node);   // 0x50517c (GUESS 0.4)
   void load(StringTableEntry mapName);          // 0x5055bc (GUESS 0.3)
   void save(StreamIO &stream);             // 0x505654 (GUESS 0.4: writes "newActionMap( name" blocks)
   void loadMaps();                         // 0x505734 (GUESS 0.3)
   void assignText(SimActionMap::Node *node);   // 0x5058e0 (GUESS 0.3)
   void deleteSelected();                   // 0x505960 (GUESS 0.4)
   SimActionMap::Node *getSelected();       // 0x505b08
   const char *getMapName();                // 0x505b40 (GUESS 0.3)
   void setBinding(SimActionMap::Node *node, bool axial, float value);   // 0x505b4c (GUESS 0.3)
   void pairNodes(ActionListMap *m);        // 0x505d30 (GUESS 0.3)
   void collect(ActionListMap *m, Vector<ActionBinding> &out, const SimInputEvent *ev);   // 0x505f30 (GUESS 0.3)
   bool findBindings(const SimInputEvent *ev, Vector<ActionBinding> &out);   // 0x506094 (GUESS 0.3)
};

// 0x5064fc is the onWake of SimGui::GuiActionScrollList (RTTI 476 B, vtable 0x6d54ec slot 44; class code in another file)
class GuiActionScrollList : public GuiFancyScrollList
{
public:
   void onWake();
};

};

// the object 0x275 of the manager (the PlayerManager id; named Object275 in the delegates, GUESS 0.1) and its function 0x45a728
// 2026-11-23 (lead, after the actcoord run): the object is ActionCoordinator (actionCoordinator.h, RTTI); the stand-in names
// Object275/sceneOf/fn45a728 are replaced by the names its file defines so the swapped parts link.
class ActionCoordinator : public SimObject
{
  public:
   static ActionCoordinator *find(SimManager *manager);   // 0x45920c (manager->findObject(0x275))
   void unmapActions();                                    // 0x45a728 (GUESS name 0.3)
};
typedef ActionCoordinator Object275;

// free functions of this file (names GUESSES; the inputConfigDelegate files declare the same names)
extern bool isAxialEvent(const SimInputEvent *ev);                      // 0x505d18
extern const char *eventDeviceName(const SimInputEvent *ev);            // 0x504a18
extern const char *eventObjectName(const SimInputEvent *ev);            // 0x504b64
extern int findMatchingOption(InputConfig::ActionDefault *def, SimActionMap::Node *node, bool axial, float value);   // 0x5063a4

#endif
