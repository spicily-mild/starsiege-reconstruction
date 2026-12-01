// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/simGuiPlayerInfoController*.cpp
// (SimGui::GuiPlayerInfoController, the "player info" dialog of the multiplayer screens: the player's name, squad and team,
// stored in $client::Name / $client::SquadName / $client::Team). Nothing else includes it.
// Class name verified (retail RTTI 0x4c8d08, 436 B = 0x1b4, base SimGui::Control@0 (0x1ac B), vtable 0x6d8f7c with 52 slots, Control has
// 51; Responder part at +0x6c with the vtable 0x6d9054; the class's own slot is 51 = the Responder::onMessage override 0x4ee510).
// Every member name and every function that is not a vtable override is a GUESS (0.3; sources.py: no Tribes, fork or June 1999 name).
// Layout evidence (ctor 0x4ee184 and the member accesses):
//   +0x1ac bool dirty   (set when a field was edited or is empty: 0x4ee3c0 on an empty name, 0x4ee510 on a field message, 0x4ee5a4; the ctor clears it)
//   +0x1ad bool         (cleared by the ctor, never read in this file)
//   +0x1ae bool pending (the ctor sets it; 0x4ee510 sets it when the team change needs a confirmation; 0x4ee5a4 acts on it and clears it)
//   +0x1af..0x1b3: no access in this file (the RTTI size is 0x1b4): one pad dword at +0x1b0.
// Controls of the dialog by tag: 0x226ca name edit, 0x226cb team combo box, 0x226cd squad edit (0x226cc is the message onWake sends).
#ifndef _SIMGUIPLAYERINFOCONTROLLER_P_H_
#define _SIMGUIPLAYERINFOCONTROLLER_P_H_

#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "simGuiTextEdit.h"
#include "simTagDictionary.h"
#include "console.h"
#include "PlayerManager.h"
#include "guiCombo_p.h"
#include "actionCoordinator.h"
#include <string.h>
#include <ctype.h>

// the record 0x4ee5d8 fills (name, squad, team: 0x2f B; GUESS name, 0.2)
struct PlayerInfoRecord
{
   char name[0x17];                    // +0
   char squad[0x17];                   // +0x17
   BYTE team;                          // +0x2e
};

namespace SimGui
{

class GuiPlayerInfoController : public Control
{
private:
   typedef Control Parent;

public:
   bool dirty;                         // +0x1ac
   bool b1ad;                          // +0x1ad
   bool pending;                       // +0x1ae
   char pad1af;
   int  pad1b0;                        // +0x1b0 (not accessed by this file's functions)

   GuiPlayerInfoController();                                  // 0x4ee184
   bool onAdd();                                               // 0x4ee1b4 slot 13
   void onRemove();                                            // 0x4ee1cc slot 14
   void onWake();                                              // 0x4ee1e0 slot 44
   void onPreRender();                                         // 0x4ee5d4 slot 43 (empty)
   void inspectRead(Inspect *insp);                            // 0x4ee64c slot 11
   void inspectWrite(Inspect *insp);                           // 0x4ee654 slot 12
   virtual DWORD onMessage(SimObject *sender, DWORD msg);      // 0x4ee510 slot 51

   void exportPrefs();                                         // 0x4ee214 (GUESS 0.4)
   void storeFields();                                         // 0x4ee250 (GUESS 0.4: the controls into $client::*)
   void fillTeamCombo();                                       // 0x4ee2f0 (GUESS 0.4)
   void loadFields();                                          // 0x4ee3c0 (GUESS 0.4: $client::* into the controls)
   void applyPending(bool apply);                              // 0x4ee5a4 (GUESS 0.3)
   void getInfo(PlayerInfoRecord *rec);                        // 0x4ee5d8 (GUESS 0.3)
   const char *checkName();                                    // 0x4ee65c (GUESS 0.3: an error string, or 0)
   void setEditable(bool locked);                              // 0x4ee6b4 (GUESS 0.3)
   void selectPlayer(int clientId);                            // 0x4ee74c (GUESS 0.3)
};

};

#endif
