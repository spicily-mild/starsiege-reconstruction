// Reconstruction (retail 1.000), Starsiege-only: SimGui::OptionsDelegate, the delegate of the options screen. Private header of
// recon/program/code/optionsDelegate*.cpp (nothing else includes it). File/class member names are GUESSES (confidence 0.3-0.5);
// the RTTI name SimGui::OptionsDelegate is verified (retail RTTI 0x6e49fc vtable, 92 B, base SimGui::Delegate@0).
//
// Layout evidence (retail): SimGui::Delegate is 88 B (0x58: SimObject 0x4c incl. ... + Responder at +0x4c (vptr, nextResponder at
// +0x50) + mbDeleteOnLoseContent at +0x54). OptionsDelegate adds ONE member, +0x58 (every function loads it with `mov eax,[eax+0x58]` and
// calls SimGui::Canvas::getContentControl on it; onAdd 0x53a30c stores it): the canvas, found as manager->findObject("simCanvas")
// converted from SimCanvas* to Canvas* (the -0x150 adjust). Total 0x5c = 92 B (RTTI).
// Vtable: 33 slots (Delegate has 32); slot 32 is the class's own virtual 0x5386e4 = the Responder::onMessage override (the secondary
// vtable 0x6e4a88 at +0x4c points at the 8-byte thunk 0x53a824, which subtracts 0x4c and jumps into slot 32's body).
// Slots 28 and 29 are Delegate::onDialogPop (0x53a3cc) and onNewContentControl (0x539040) overrides. Slot 5 (getClass, 0x52ce18) and slot
// 7 (destructor 0x52e4e8) lie in other 1999 files (0x52ce00 holds the Persistent blocks of 27 delegate classes), so they are only
// declared here.
#ifndef _OPTIONSDELEGATE_P_H_
#define _OPTIONSDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiSimpleText.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextEdit.h"
#include "gdmanag.h"
#include "simTagDictionary.h"
#include "gwDeviceManager.h"
#include "gwCanvas.h"
#include "ircClient.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

// ---- placeholders for classes whose retail code is in other files (names GUESSES). Only the twin-swapped members must keep the twin's
// real names (TextList_g::findEntry 0x4e3280, ComboBox_g::updateFromArrayCtrl 0x4dd3b8, recon/twins/int/code).
// was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList (RTTI 0x4c56fc; simGuiTextEdit_p0a..p7 define these members)
namespace SimGui
{
class GuiTextList
{
public:
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void clear();                           // 0x4e3260
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   const char *getSelectedText();          // 0x4e388c
};
};
typedef SimGui::GuiTextList TextList_g;    // was the stand-in struct TextList_g
namespace SimGui
{
class GuiComboBox
{
   // was ComboBox_g (stand-in, 2026-11-26): the real class is SimGui::GuiComboBox (RTTI; guiCombo_p.h)
public:
   TextList_g *getArrayCtrl();             // 0x4dd3a8 (returns the popup's array control)
   void updateFromArrayCtrl();             // 0x4dd3b8 (swapped twin)
};
}

namespace SimGui
{
class GuiSlider : public ActiveCtrl         // RTTI 0x4c8530, 488 B, base ActiveCtrl
{
public:
   char pad1bc[0x1e8 - 0x1bc];
   void updateFromVariable();              // 0x4de440 (GUESS name 0.2)
};
class GuiTabCtrl : public SimpleText { };   // RTTI 0x4c917c, 860 B, base SimpleText (only used as a dynamic_cast target)

struct CheckCtrl_g                          // a check box / radio style control: bool state at +0x2f0
{
   char pad[0x2f0];
   bool value;
};
struct EditCtrl_g                           // text edit control: +0x454 is the "id" the file stores (tag again)
{
   char pad[0x454];
   int tagCopy;
};
struct ServerList_g                         // SimGui::GuiIRCServerFancyList (RTTI 0x4c38c8): the IRC server list of the options screen
{
   struct Entry { char *name; char *port; };
   void clear();                           // 0x4c31a8
   void addServer(const char *name, const char *port);   // 0x4c32a8
   void selectServer(const char *name);    // 0x4c33e8
   Entry *getSelected();                   // 0x4c3430
   int getSelectedIndex();                 // 0x4c3450
   void setSelectedIndex(int i);           // 0x4c3458
   Entry *getEntry(int i);                 // 0x4c347c
   int getCount();                         // 0x4c36a8
   void deleteSelected();                  // 0x4c36b0
};

class OptionsDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58

   OptionsDelegate();                      // 0x538444
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce18 (other file)
   virtual ~OptionsDelegate();             // slot 7, 0x52e4e8 (other file)
   bool onAdd();                           // slot 13, 0x53a30c
   Int32 onDialogPop(Control *dialogGui, Int32 message);        // slot 28, 0x53a3cc
   void onNewContentControl(Control *oldGui, Control *newGui);  // slot 29, 0x539040
   DWORD onMessage(SimObject *sender, DWORD msg);               // slot 32, 0x5386e4 (Responder::onMessage override)

   int getVisiblePageTab();                // 0x538474
   void showPage(int pageTag);             // 0x5384d0
   void refreshSliders();                  // 0x538520
   void focusEdit(DWORD tag);              // 0x53859c
   const char *getKeyMapName();            // 0x538604
   void resetSoundCombo();                 // 0x538628
   void selectDefaultSound();              // 0x538690
   void loadChecks();                      // 0x53909c
   void loadKeyMaps();                     // 0x539370
   void loadTextFields();                  // 0x53942c
   bool saveTextFields();                  // 0x5396f0
   void loadVideoDevices();                // 0x5399a4
   void loadSoundSystems();                // 0x539c88
   void saveSoundSystem();                 // 0x539ddc
   void loadResolutions();                 // 0x539ec8
   void load3DCards();                     // 0x53a068
   void on3DCardChanged();                 // 0x53a164
   void saveFullscreenDevice();            // 0x53a190
   void saveResolution();                  // 0x53a208
   void saveWindowedDevice();              // 0x53a294
   void saveOptionTabs();                  // 0x53a4ac
   void loadOptionTabs();                  // 0x53a57c
   void clearOptionTabs();                 // 0x53a6e4
};
};

void execKeyMapActions();                // 0x53a35c (file-local helper; GUESS name)
void apply3DCard(const char *name);   // 0x53a738              // 0x53a738


// ---- declarations shared by the parts of the file (names GUESSES, retail addresses in the comments)
extern GWDeviceManager deviceManager;   // 0x757818 (gwDeviceManager.cpp)

// the retail code reads GWCanvas' protected device members directly (+0x13c fullscreen, +0x140 windowed, +0x144 current; GWCanvas 336 B
// in the RTTI, the members follow GWWindow's 0x13c bytes): a layout view of them
struct GWCanvasView_g
{
   char pad[0x13c];
   GFXDevice *fullscreenDevice;
   GFXDevice *windowedDevice;
   GFXDevice *current;
};

// other files' functions (retail addresses; names GUESSES 0.2-0.3)
extern void measureCpuSpeed(float *mhz, UInt32 *ticks, int a, bool *ok);   // 0x460cc4 (declared as in esCSDelegate.cpp; the options screen passes a pointer as 3rd argument)
extern void stopShellMusic();           // 0x55ac80
extern void startShellMusic();          // 0x55ac00
extern void applyMusicSetting();        // 0x55acd4
namespace Sfx                           // the sound manager (simulation object 0x15) = Sfx::Manager of soundFX.cpp (swapped 2026-11-24):
{                                       // declared here only by name (Borland mangles no return type), soundFX.h is not included
   class Manager
   {
   public:
      bool query(int what);             // 0x5ae134
      bool open();                      // 0x5ae470
      bool close();                     // 0x5ae630
   };
   class Base
   {
   public:
      static void *pDirectSound;        // 0x6f52d4 (soundFX.cpp data +0x18; non-null while the manager is open)
   };
}
inline SimObject *lookupObject(SimManager *mgr, int id)   // a helper like Tribes' findObject template (no dynamic_cast in retail)
{
   return mgr->findObject(id);
}
struct ActionMapRec_g { int id; char *name; };
extern Vector<ActionMapRec_g *> actionMaps;   // 0x71d3d0 (count; array at 0x71d3dc) (GUESS)


#endif
