//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudCommand.cpp and its parts: SimGui::HudMtrCommand, the
// command menu of the HUD. It replaced the two-virtual stub of recon/include/simGuiHud2.h (the class run `cmd`, 2026-11-26, could not edit that header;
// the lead removed the stub there and moved p1 here the same day instead of merging: W-039). Names are GUESSES (0.2-0.3).
//
// Layout evidence (retail RTTI SimGui::HudMtrCommand 748 B = 0x2ec, base HudMtrCtrl 664 B = 0x298; ctor 0x526e00, vtable 0x6df530, 82 slots):
//   0x298  HudCmdConsts cc[2]  two blocks of six ints (0x18 B; the constructor 0x526e00 fills 0x298..0x2c0 for the two HUD size modes; slot 65
//                              0x526fc8 and onRender 0x527250 index them with hudMode * 0x18; the HudMtrTimer / ChatRecieve consts sit at the same offset)
//   0x2c8  int  pad2c8         (never read or written by the class's 21 functions; kept as an unknown word)
//   0x2cc  SimActionMap keyMap (0x20 B: the constructor 0x526e00 calls SimActionMap::SimActionMap 0x58a8f8 on it; 0x5279e8 maps 11 keys into it and
//                              pushes it on the SimActionHandler (SimActionHandler::push 0x58b24c), 0x527aec pops it (0x58b2f8); 0x2d0 = its Vector's count)
//   0x2e8  int  lastCount      (-1 after the constructor; onPreRender compares it with the number of live squad slots, 0x527794)
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDCOMMAND_H_
#define _SIMGUIHUDCOMMAND_H_

#include "simGuiHud.h"
#include "simAction.h"
#include "vehicle_p.h"

namespace SimGui
{

struct HudCmdConsts
{
   Point2I pad;      // +0x00 (0x298/0x29c; set through one pointer by the constructor, as Point2I::set; x: text column x and the left/right padding: widths add x * 2,
                     //        the key column x * 3; y: extra pixels between two lines)
   Int32 maxWidth;   // +0x08 (0x2a0; slot 65 limits the window width to it)
   Int32 minWidth;   // +0x0c (0x2a4; slot 65 starts the width with it)
   Int32 v4;         // +0x10 (0x2a8; written by the constructor only)
   Int32 v5;         // +0x14 (0x2ac; y offset of the squadmate bitmap)
   HudCmdConsts() {}   // retail has the empty element constructor 0x5280e4 (called by the vector constructor 0x6b01ec from HudMtrCommand::HudMtrCommand)
};

// One command of the menu (two StringTableEntry ids: the shown text and the console command; the vectors hold 8 B elements, 0x527f58).
struct HudCmdEntry
{
   StringTableEntry name;      // +0
   StringTableEntry command;   // +4
};

// The squad table entries the menu reads (retail 0x74c2cc..0x74c2d8, PlayerManager_wpmt.cpp calls them SquadSlot): +0x10 the slot is live,
// +0x20 the name of the squadmate.
struct HudSquadSlot
{
   char pad00[0x10];
   bool active;           // +0x10
   char pad11[0x20 - 0x11];
   const char *name;      // +0x20
};
// STAND-IN, kept for unswapped drafts only: the object is gSaveGame.current (0x74c2cc), SaveGame.h; swapped files use that (2026-11-27, job B).
extern HudSquadSlot *gSquadSlots[4];   // retail 0x74c2cc (PlayerManager_wpmt.cpp); slot 0 is the player, 1..3 the squadmates

class HudMtrCommand : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrCommand);   // getClass 0x4c5d24 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44)
   HudCmdConsts cc[2];                  // 0x298
   Int32 pad2c8;                        // 0x2c8
   SimActionMap keyMap;                 // 0x2cc
   Int32 lastCount;                     // 0x2e8

   Vehicle *vehicle() { return reinterpret_cast<Vehicle *>(target); }   // as HudMtrRadar::vehicle (simGuiHudRadar.h)
   HudMtrCommand();                     // 0x526e00
   virtual bool processEvent(const SimEvent *ev);      // slot 8, 0x527b10
   virtual bool onAdd();                               // slot 13, 0x526f94
   virtual void onRemove();                            // slot 14, 0x526fac
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x527250
   virtual void onPreRender();                         // slot 43, 0x527794
   virtual void hudSlot65(int);                        // 0x526fc8
   virtual void hudSlot71(int);                        // 0x527748
   virtual int hudSlot73();                            // 0x527780
   virtual void hudSlot76();                           // 0x527894

   bool onActionEvent(const SimActionEvent *ev);       // 0x527b28 (GUESS 0.3)
   int pageCount(bool all);                            // 0x527c48 (GUESS 0.3)
   void issueOrder(const HudCmdEntry *entry);          // 0x527c7c (name from the scripting tables: issueSquadOrder, confidence 60)
   void mapKeys();                                     // 0x5279e8 (GUESS 0.3)
   void unmapKeys();                                   // 0x527aec (GUESS 0.3)
   static void addCommand(const char *name, const char *command, bool all);   // 0x527f58 (GUESS 0.2)
   static void removeCommand(const char *name, bool all);                     // 0x52802c (GUESS 0.2)
};

};

#endif
