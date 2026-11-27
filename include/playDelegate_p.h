// Reconstruction (retail 1.000), Starsiege-only: private header of playDelegate.cpp (the delegate of the play screen). Names are GUESSES unless
// marked: the class name is retail RTTI ("SimGui::PlayDelegate", 96 B, base SimGui::Delegate@0, vtable 0x6e4fa4 23+11 slots, Responder table
// 0x6e5034). Tribes has a playDelegate (program/code/dlgPlay.cpp, fork header dlgPlay.h) with the same job and other members: a relative only.
// Members (retail member accesses of 0x53b32c-0x53b974):
//   +0x58 Canvas *canvas (findObject("simCanvas"), as MainMenuDelegate), +0x5c Resource<SimActionMap> actionMap ("gameActions.sae": the
//   constructor clears it, onAdd loads it, onKeyDown matches keys in it).
// Slots: 13 onAdd 0x53b370, 14 onRemove 0x53b500, 8 processEvent 0x53b510, 23 preRender 0x53b46c, 27 onDialogPush 0x53b738, 28 onDialogPop
// 0x53b794, 29 onNewContentControl 0x53b8fc, 32 onKeyDown 0x53b668 and 33 onMessage 0x53b364 (the two Responder overrides, Responder order);
// slot 5 (0x52ce28, the Persistent block of another file) and the destructor slot 7 (0x42404c, in PlayerManager.cpp's tail) are out of line.
#ifndef _PLAYDELEGATE_P_H_
#define _PLAYDELEGATE_P_H_

#include "simAction.h"         // first: its ".sae" default argument is the file's first literal (0x6e4e08, then ".dtb" ".dtf"; C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "console.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGame.h"

namespace SimGui
{
class PlayDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                          // +0x58
   Resource<SimActionMap> actionMap;        // +0x5c

   DECLARE_PERSISTENT(PlayDelegate);        // slot 5 getClass 0x52ce28 and the TaggedClass are in the persistent block of another file (0x52ce00-)

   PlayDelegate();                                              // 0x53b32c
   void onNewContentControl(Control *oldGui, Control *newGui);  // slot 29, 0x53b8fc (declared first: the key virtual; the part p1 leaves it out)
   bool onAdd();                                                // slot 13, 0x53b370
   void onRemove();                                             // slot 14, 0x53b500
   bool processEvent(const SimEvent *event);                    // slot 8, 0x53b510
   void preRender();                                            // slot 23, 0x53b46c
   void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);   // slot 27, 0x53b738
   Int32 onDialogPop(Control *dialogGui, Int32 message);        // slot 28, 0x53b794
   void onKeyDown(const Event &event);                          // slot 32, 0x53b668
   DWORD onMessage(SimObject *sender, DWORD msg);               // slot 33, 0x53b364

   void onEscape();                         // 0x53b518 (GUESS 0.3; was the stand-in sub_53b518 / fn53b518): Esc closes the top dialog,
                                            // turns the HUD cursor off, or opens Exit.dlg; ActionCoordinator and PlayerManager call it too
};
};

// 0x53b7ec (GUESS name 0.4; was the stand-in closeDialog53b7ec): leaves the simulation for the shell ("GoToShellRes();", $Gui::OnSimExit);
// abortCampaign also flushes the campaign data. A free function: called with the flag in eax and no object (PlayerManager calls it too).
void exitToShell(bool abortCampaign);

#endif
