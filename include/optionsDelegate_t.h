// Reconstruction (retail 1.000), Starsiege-only: private "light" header of optionsDelegate_p4.cpp (nothing else includes it). It declares the
// classes the tail of the options screen's file needs WITHOUT the real simGui headers: those pull in simAction.h, whose default-argument
// literal ".sae" lands in the first 5 bytes of the object's _DATA, but retail's tail part (0x53a30c..) starts directly with its own
// literals (the ".sae" / ".dtb" / ".dtf" of this 1999 file sit at its first literal, 0x6e3d78; BORLAND_QUIRKS O3/C38). The layouts are
// those of optionsDelegate_p.h and retail (see the comments there): SimGui::Delegate 0x58 B (SimObject 0x4c + Responder vptr/next +
// bool), SimGui::Canvas = SimCanvas (0x150 B, primary vtable with onMessage at slot 151) + SimObject at +0x150, ActiveCtrl::onAction at
// slot 52 (+0xd0). Member names that are swapped elsewhere keep their real mangled names (Canvas::getContentControl 0x5b44dc,
// Control::findControlWithTag 0x5ba768, Control::getTag 0x5ba980, the twins' TextList_g::findEntry and ComboBox_g::updateFromArrayCtrl).
#ifndef _OPTIONSDELEGATE_T_H_
#define _OPTIONSDELEGATE_T_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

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
   TextList_g *getArrayCtrl();             // 0x4dd3a8
   void updateFromArrayCtrl();             // 0x4dd3b8 (swapped twin)
};
}

#define OD_V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

namespace SimGui
{
class Control
{
public:
   Control *findControlWithTag(DWORD tag);
   DWORD getTag();
};

struct ActiveCtrl                           // the real class has 52 virtuals before onAction (Control's 51 + inHitArea)
{
   OD_V10(a) OD_V10(b) OD_V10(c) OD_V10(d) OD_V10(e)
   virtual void f0(); virtual void f1();
   virtual void onAction();                 // slot 52, +0xd0
};

struct GWCanvasPart_g                       // SimCanvas' GWCanvas half: 0x150 bytes, primary vtable of 153 slots (RTTI Canvas)
{
   OD_V10(a) OD_V10(b) OD_V10(c) OD_V10(d) OD_V10(e) OD_V10(f) OD_V10(g) OD_V10(h) OD_V10(i) OD_V10(j)
   OD_V10(k) OD_V10(l) OD_V10(m) OD_V10(n) OD_V10(o)
   virtual void p0();
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 151, +0x25c
   char pad[0x150 - 4];
};
class Canvas : public GWCanvasPart_g, public SimObject
{
public:
   Control *getContentControl();
};

class Delegate : public SimObject
{
public:
   char pad4c[0x58 - 0x4c];                // Responder (vptr, next) and mbDeleteOnLoseContent
};

class OptionsDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58
   bool onAdd();
   Int32 onDialogPop(Control *dialogGui, Int32 message);
   void loadResolutions();
   void saveFullscreenDevice();
   void saveResolution();
   void saveOptionTabs();
   void loadOptionTabs();
   void clearOptionTabs();
};
};

// was ServerList_g (stand-in, 2026-11-27c): the real class is SimGui::GuiIRCServerFancyList (recon/include/fearGuiIRCHelpControl_p.h; sources.py
// GuiIRCServerFancyList). Declared here as a member view under the real mangled names, as GuiTextList above: the real header pulls in simAction.h
// (its ".sae" literal would shift this light header's _DATA).
namespace SimGui
{
struct ServerEntry { char *name; char *port; };
class GuiIRCServerFancyList
{
public:
   void addServer(const char *name, const char *port);   // 0x4c32a8
   void selectServer(const char *name);    // 0x4c33e8
   void deleteSelected();                  // 0x4c36b0
};
};
struct ActionMapRec_g { int id; char *name; };
struct ActionMapList_g                      // a Vector<ActionMapRec_g *> of retail's layout (count at +0, array pointer at +0xc), 16 B
{
   int count;
   int arraySize;
   int growBy;
   ActionMapRec_g **array;
};
// 0x71d3d0 is InputConfig::Plugin::actionMapTypes (static member defined in the swapped inputConfig.cpp, private there; lead 2026-11-22).
// This light header declares a view of it under the same mangled name (@InputConfig@Plugin@actionMapTypes) instead of including inputConfig.h.
namespace InputConfig { class Plugin { public: static ActionMapList_g actionMapTypes; }; }

void execKeyMapActions();                   // 0x53a35c
void apply3DCard(const char *name);         // 0x53a738

#endif
