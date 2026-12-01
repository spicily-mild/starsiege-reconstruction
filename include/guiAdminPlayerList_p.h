// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiAdminPlayerList*.cpp (run `adminplayerl`, 2026-12-01; nothing else includes it).
// SimGui::GuiAdminPlayerList (the player list of the admin (kick / ban) screen) and SimGui::GuiAdminController (the screen's controller).
// Names of classes are retail RTTI (verified); every member and non-override function name is a GUESS (0.3): sources.py showed no Tribes /
// fork / June 1999 relative.
// Layout evidence:
//   GuiAdminPlayerList: RTTI 0x4c9cb4, 768 B = 0x300, base GuiTextList (guiTextEdit_p.h, used as it is) at 0, no members of its own; ctor 0x506888
//   sets noDuplicates (+0x2f1) = false; vtable 0x6dbde8 (68 slots), Responder vtable 0x6dbf00 at +0x6c. A row (GuiTextList::Entry, 12 B) holds the
//   player name (text, +4) and the player's manager id in the data slot (+8: 0x506920 stores it, 0x506aac compares it).
//   GuiAdminController: vtable 0x6dbcc0 (slots 43 onPreRender, 44 onWake, 51 onMessage are overridden), Responder vtable 0x6dbd98 at +0x6c; the
//   constructor 0x506ae0 calls Control::Control and clears the only member, +0x1ac (the player list, found by tag 0x229ea in onWake).
//   Its class size is not read here: the 1999 RTTI is a separate record (no member beyond +0x1ac is touched by the 14 functions).
#ifndef _GUIADMINPLAYERLIST_P_H_
#define _GUIADMINPLAYERLIST_P_H_

#include "guiTextEdit_p.h"
#include "simGuiCtrl.h"

namespace SimGui
{

class GuiAdminPlayerList : public GuiTextList
{
private:
   typedef GuiTextList Parent;

public:
   GuiAdminPlayerList();                                    // 0x506888
   virtual void onWake();                                   // slot 44, 0x5068ac
   void addPlayer(int id);                                  // 0x506920 (GUESS 0.3)
   bool getSelectedPlayer(int &id);                         // 0x5069b0 (GUESS 0.3)
   void selectPlayer(int id);                               // 0x5069d0 (GUESS 0.3)
   void removePlayer(int id);                               // 0x506a08 (GUESS 0.3)
   void refreshPlayer(int id);                              // 0x506a74 (GUESS 0.3)
   Entry *findPlayer(int id);                               // 0x506aac (GUESS 0.3)
};

class GuiAdminController : public Control
{
private:
   typedef Control Parent;

public:
   GuiAdminPlayerList *list;                                // +0x1ac

   GuiAdminController();                                    // 0x506ae0
   void updateButtons();                                    // 0x506b04 (GUESS 0.3)
   virtual void onPreRender();                              // slot 43, 0x506bb4
   virtual void onWake();                                   // slot 44, 0x506bbc
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // Responder slot 51, 0x506bf8
   void playerAdded(int id);                                // 0x506c94 (GUESS 0.3)
   void playerRemoved(int id);                              // 0x506cb0 (GUESS 0.3)
   void playerChanged(int id);                              // 0x506ccc (GUESS 0.3)
   DECLARE_PERSISTENT(GuiAdminController);                  // getClass 0x4c5bbc = vtable slot 5 (lead 2026-12-01: the relink put Control::getClass there without it)
};

};

#endif
