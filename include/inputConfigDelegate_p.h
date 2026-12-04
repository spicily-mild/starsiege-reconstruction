// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, the delegate of the input-configuration screen (keyboard /
// mouse / joystick bindings: it listens for the next input event, shows the "action map" combo, the key-map file list and the
// axis/button option pages). Private header of recon/program/code/inputConfigDelegate*.cpp (nothing else includes it). Every member and
// function name is a GUESS (confidence 0.3-0.5, from the 1999 scripts' $Gui::ModifyInputConfig / keyMaps usage and the strings);
// the RTTI name SimGui::InputConfigDelegate is verified (retail RTTI 300 B, base SimGui::Delegate@0, vtable 0x6e6b80, 33 slots).
//
// Layout evidence (retail 1.000; constructor 0x547b64, the member accesses of 0x547c48-0x54a1d8 and the Ghidra export):
//   +0x00 SimObject, +0x4c Responder (Delegate = 0x58 B), +0x58 Canvas *canvas (onAdd 0x549f84: findObject("simCanvas") - 0x150),
//   +0x5c short page (0 = file list, 1 = action list, 2 = "press a key", 3 = per-action options, 4/5 = button/axis options),
//   +0x60 SimActionMap::Node node (0x74 B: BitSet32 flags, SimActionEvent action (0x38 B, ctor 0x58a358), SimInputEvent event (0x30 B,
//         inline ctor), extraDataA/B at +0xcc/+0xd0 untouched by the constructor), i.e. the binding being edited,
//   +0xd4 SimInputEvent saved (the binding's event before it was changed; 0x30 B, inline ctor), +0x104 InputConfig::ActionDefault *def,
//   +0x108 Vector<SimInputEvent> pending (chunk 5, 0x10 B: count +0x108, capacity +0x10c, chunk word +0x110, array +0x114; elements 0x30 B),
//   +0x118 bool, +0x11c Node *editing, +0x120 bool, +0x124 float, +0x128 bool, +0x129 bool. Total 0x12c = 300 B (RTTI).
// Vtable: slots 5 (getClass 0x52cea8) and 7 (destructor 0x52e160) are out of line in the delegates' Persistent block (another file): only
// declared. The constructor emits the vtable, the Responder vtable 0x6e6c0c and the thunk of slot 32.
#ifndef _INPUTCONFIGDELEGATE_P_H_
#define _INPUTCONFIGDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "simInput.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiActiveCtrl.h"
#include "simGuiSimpleText.h"
#include "simGuiTextEdit.h"
#include "simGuiTextWrap.h"
#include <math.h>
#include "simTagDictionary.h"
#include "simAction.h"
#include "stringTable.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

// ---- a view of InputConfig::Plugin (inputConfig.h, swapped): its statics are private there, so this file declares the three it calls with
// the same qualified names (mangled names do not depend on access). Layouts as in inputConfig.h.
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
   static ActionMapType *findMapType(const char *name); // 0x40cfa8
};
};

// ---- placeholders for controls whose retail code is in other files (names GUESSES; twin-swapped members keep their real names)
// was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList (declared below with these members)
namespace SimGui { class GuiTextList; };
typedef SimGui::GuiTextList TextList_g;
namespace SimGui
{
class GuiComboBox
{
   // was ComboBox_g (stand-in, 2026-11-26): the real class is SimGui::GuiComboBox (RTTI; guiCombo_p.h)
public:
   TextList_g *getArrayCtrl();             // 0x4dd3a8
   void updateFromArrayCtrl();             // 0x4dd3b8 (swapped twin)
};
}

// cast targets of the dialogs' controls (RTTI names of retail; the classes' own code lives in other files)
namespace SimGui
{
class GuiButton : public SimpleText                    // RTTI 0x4c834c, 1052 B (0x41c): a check state at +0x3d8, an index at +0x410, a flag at +0x418
{
public:
   char pad3d8[0x3d8 - sizeof(SimpleText)];
   bool checked;                                       // +0x3d8
   char pad410[0x410 - 0x3d9];
   int index;                                          // +0x410
   char pad418[4];
   bool flag418;                                       // +0x418
   GuiButton();                                        // 0x4d6fb8
   void setStyle(Int32 newStyle);                      // 0x4d8878 (name and Int32 as guiButton_p.h / swapped simGuiButton_x2.cpp @setStyle$qqrl; was setLook(int look), stand-in, 2026-12-04)
   int getTextWidth();                                 // 0x4d87d0 (GUESS 0.3)
};
class GuiTextList : public SimpleText              // RTTI 0x4c56fc, 768 B (members of the stand-in TextList_g moved here)
{
public:
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void clear();                           // 0x4e3260
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void addEntry(int tag);                 // 0x4e3630 (GUESS 0.3; was addEntryTag)
   void sort();                            // 0x4e32c0 (GUESS 0.3)
   void setSelected(int index);            // 0x4e3838
   int getSelectedIndex();                 // 0x4e3884 (GUESS 0.3; was getSelected)
   const char *getSelectedText();          // 0x4e388c
   int getSelectedTag();                   // 0x4e38c4 (GUESS 0.3)
};
class GuiTextEdit : public TextEdit { };               // RTTI 0x4bdd44, 1116 B
class GuiTextWrap : public TextWrap { };               // RTTI 0x4c94a8, 540 B
};

struct ActionView_g { char pad[0x2c]; float value; };   // what Node::extraDataA points to (GUESS 0.3): a float at +0x2c

// other files' functions (retail addresses; names GUESSES 0.2-0.5)
extern bool validateSaveName(const char *name, SimGui::Canvas *canvas);   // 0x4bf3a0
extern bool isAxialEvent(const SimInputEvent *ev);     // 0x505d18
extern const char *eventDeviceName(const SimInputEvent *ev);   // 0x504a18
extern const char *eventObjectName(const SimInputEvent *ev);   // 0x504b64
extern int findMatchingOption(InputConfig::ActionDefault *def, BitSet32 *flags, bool axial, float value);   // 0x5063a4
extern void flushSearchPath(const char *path);         // 0x460e10
// was the stand-in Object275 (W-032): the object 0x275 is ActionCoordinator (actionCoordinator.h); fn459750 was its onGameResume
#include "actionCoordinator.h"

struct ConflictEntry_g { int field0; int tag; char rest[0x3c - 8]; };   // 0x3c B element of the conflict list (GUESS 0.3)

// the binding list control of the screen (tag 0x234df)
// the binding list control is SimGui::GuiActionList (actlist 2026-11-23, guiActionList.cpp; methods as named there, GUESSES 0.3-0.4);
// declared here with only the methods the screen calls (the class layout is in the private guiActionList.h)
namespace SimGui {
class GuiActionList
{
public:
   SimActionMap::Node *getSelected();      // 0x505b08
   void load(StringTableEntry file);       // 0x5055bc
   void save(StreamIO &stream);            // 0x505654
   void deleteSelected();                  // 0x505960
   void setBinding(SimActionMap::Node *node, bool axial, float value);   // 0x505b4c
   const char *getMapName();               // 0x505b40 (GUESS 0.3)
   bool findBindings(const SimInputEvent *ev, Vector<ConflictEntry_g> &out);   // 0x506094 (GUESS 0.3)
};
}
// was: typedef SimGui::GuiActionList BindingList_g; the users now say SimGui::GuiActionList (W-012, 2026-11-24)

namespace SimGui
{
extern int mouseTotalX;                    // 0x6e68e4 (defined in the first part)
extern int mouseTotalY;                    // 0x6e68e8
extern int pageButtons[7];                 // 0x6e68ec

class InputConfigDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   short page;                             // +0x5c
   SimActionMap::Node node;                // +0x60 (0x74 B)
   SimInputEvent saved;                    // +0xd4
   InputConfig::ActionDefault *def;        // +0x104
   Vector<SimInputEvent> pending;          // +0x108
   bool freshPage;                         // +0x118
   SimActionMap::Node *editing;            // +0x11c
   bool axial;                             // +0x120
   float axialValue;                       // +0x124
   bool dirty;                             // +0x128
   bool saveAndExit;                       // +0x129

   InputConfigDelegate();                  // 0x547b64
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52cea8 (other file)
   virtual ~InputConfigDelegate();         // slot 7, 0x52e160 (other file)
   virtual bool processEvent(const SimEvent *event);      // slot 8, 0x548614
   virtual bool processQuery(SimQuery *query);            // slot 9, 0x5485f8
   virtual bool onAdd();                   // slot 13, 0x549f84
   virtual void preRender();               // slot 23, 0x548594
   virtual void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);   // slot 27, 0x549ff4
   virtual Int32 onDialogPop(Control *dialogGui, Int32 message);                       // slot 28, 0x54a100
   virtual void onNewContentControl(Control *oldGui, Control *newGui);                 // slot 29, 0x549fc0
   virtual DWORD onMessage(SimObject *sender, DWORD msg);                              // slot 32, 0x547d90

   void fillActionMaps();                  // 0x547c48
   void updateButtons();                   // 0x547cc0
   void selectFileName();                  // 0x547d2c
   void saveAndLeave();                    // 0x548364
   void saveKeyMap();                      // 0x548400
   bool onInputEvent(const SimInputEvent *ev);    // 0x54862c
   void showPage(short p);                 // 0x54899c
   bool activatePage(short p);             // 0x549850
   void loadDefaults(int index);           // 0x549480
   void markMatchingOption(InputConfig::ActionDefault *a);   // 0x5495a4
   void layoutOptionButtons(Control *dlg, int count);  // 0x549628
   bool parseFloat(const char *text, int tag, float *out);   // 0x549d4c
   void checkConflict(const SimInputEvent *ev);        // 0x549e18
};
};

#endif
