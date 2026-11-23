// Reconstruction (retail 1.000), Starsiege-only: private "light" header of hostDelegate_p*.cpp, the PARTS of the host screen's file that do not
// start it (nothing else includes it). Like optionsDelegate_t.h it declares the classes the parts need WITHOUT the real simGui headers: those pull
// in simAction.h, whose default-argument literal ".sae" would land in the first 5 bytes of the part's _DATA, but retail's data of such a part starts
// directly with its own literals (the ".sae" ".dtb" ".dtf" of this 1999 file sit at its first literal 0x6e244c; BORLAND_QUIRKS O3/C38).
// Layouts are those of recruitDelegate_p.h / retail: SimGui::Delegate 0x58 B (SimObject 0x4c + Responder vptr/next + bool), HostDelegate 0x5c B
// (+0x58 canvas), Control a SimSet (children Vector at +0x4c), GuiButton (RTTI 1052 B: +0x3d8 toggled state, +0x410 value). The class names and
// members keep their real names where neighbouring (swapped) code reaches them: Canvas::getContentControl 0x5b44dc, Control::findControlWithTag
// 0x5ba768, Control::getTag 0x5ba980, Control::setUpdate 0x5baf8c.
#ifndef _HOSTDELEGATE_T_H_
#define _HOSTDELEGATE_T_H_
#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#define HD_V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

namespace SimGui
{
class Control : public SimSet
{
public:
   ~Control();                             // declared only (retail: out of line elsewhere)
   Control *findControlWithTag(DWORD tag);
   DWORD getTag();
   void setUpdate();
};
class GuiButton : public Control            // RTTI SimGui::GuiButton, 1052 B (its real bases are SimpleText/ActiveCtrl; only the members used here)
{
public:
   ~GuiButton();                           // declared only
   char pad1[0x3d8 - sizeof(Control)];
   bool checked;                           // +0x3d8
   char pad3d9[0x410 - 0x3d9];
   int value;                              // +0x410
   char pad414[0x41c - 0x414];
};
struct GWCanvasPart_g                       // SimCanvas' GWCanvas half: 0x150 bytes, primary vtable of 153 slots (RTTI Canvas)
{
   HD_V10(a) HD_V10(b) HD_V10(c) HD_V10(d) HD_V10(e) HD_V10(f) HD_V10(g) HD_V10(h) HD_V10(i) HD_V10(j)
   HD_V10(k) HD_V10(l) HD_V10(m) HD_V10(n) HD_V10(o)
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

struct WeaponDef_rd { char pad[0x178]; bool allowed; };     // +0x178 (as recruitDelegate_p.h)
struct ItemDef_rd { char pad[0xb0]; bool allowed; };        // +0xb0
struct VehDef_rd                            // the parts use the fields the filters read
{
   char pad0[8];
   unsigned char flags8;                   // +8
   char pad9[0x6c - 9];
   int kind;                               // +0x6c
   char pad70[0x17c - 0x70];
   bool allowed;                           // +0x17c
};

class HostDelegate : public Delegate
{
public:
   Canvas *canvas;                         // +0x58
   Int32 onDialogPop(Control *dialogGui, Int32 message);   // slot 28 (declared non-virtual here: the part does not emit the vtable)
   void startServer();                     // 0x531650
   void setVehicleFilter(int filter);      // 0x532c30
   void loadVehicleChecks();               // 0x53517c
   void loadWeaponChecks();                // 0x535204
   void loadItemChecks();                  // 0x53528c
   void showError(int code);               // 0x534df8
};
};

SimGui::VehDef_rd *findVehicleDefinition(int id);      // 0x4670c0
SimGui::WeaponDef_rd *findWeaponData(int id);          // 0x49839c
SimGui::ItemDef_rd *findComponent(int id);              // 0x4192a8 (GUESS 0.2)

#endif
