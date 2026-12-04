// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScoreBoardController and SimGui::GuiScoreList, the in-game score board (the
// player table and, in team play, the team table; three HUD sizes: shell / large / small, `$client::GFL{Player,Team}Score{Hud{L,H},Shell}*`
// console variables hold the column widths). Private header of recon/program/code/guiScoreList*.cpp (nothing else includes it).
// Class names are from the retail RTTI (verified); every member and function name except RTTI names and vtable overrides is a GUESS
// (confidence 0.3 unless noted), chosen from the strings, the PlayerManager score members (PlayerManager.h) and what the code does.
//
// RTTI (verified): SimGui::GuiScoreList 888 B (0x378), base SimGui::GuiFancyList@0 (0x360), vtable 0x6daf28 (73 slots: sort 66, onRenderCell 72),
// Responder vtable 0x6db054 at +0x6c; SimGui::GuiScoreBoardController 760 B (0x2f8), base SimGui::SimpleText@0 (0x2e0), vtable 0x6dadc8,
// Responder vtable 0x6daed8 at +0x6c (slot 0 read, 1 write, 11 inspectRead, 12 inspectWrite, 13 onAdd, 30 onRender, 31 editResized, 32 resize,
// 43 onPreRender).
//
// List layout (ctor 0x4fe208):  +0x360 Vector<ScoreRow> rows (0x10 B, chunk 5, array +0x36c; the ctor passes 5 to Vector's ctor 0x4ff740)
//   +0x370 hudSize (0 shell, 1 HudH, 2 HudL; setHudSize 0x4feb50)  +0x374 isTeam (the team table sets it to 1).  ScoreRow (8 B, the row
//   copies write 2 dwords): id +0 (player id, or the team index 0..3), text +4 (new[] copy of the text of the sort column, or 0).
// Controller layout (ctor 0x4feff0, five dwords zeroed):  +0x2e0 playerScroll  +0x2e4 teamScroll (GuiFancyScrollList*)  +0x2e8 playerList
//   +0x2ec teamList (GuiScoreList*)  +0x2f0 hudSize  +0x2f4 lastRequest (float, SimManager +0x80 at onAdd and whenever the one-second
//   ScoreInfoRequest is sent).
#ifndef _GUISCORELIST_H_
#define _GUISCORELIST_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiFancyList.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include "PlayerManager.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "m_qsort.h"

extern bool teamPlay;                  // 0x6b76b8 (PlayerManager.cpp)
extern BYTE allowedTeams;              // 0x6b76bb (PlayerManager.cpp)

inline PlayerManager *getPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }


namespace SimGui
{

class GuiScoreList;

class GuiScoreBoardController : public SimpleText
{
   typedef SimpleText Parent;
public:
   GuiFancyScrollList *playerScroll;    // +0x2e0
   GuiFancyScrollList *teamScroll;      // +0x2e4
   GuiScoreList *playerList;            // +0x2e8
   GuiScoreList *teamList;              // +0x2ec
   int hudSize;                         // +0x2f0
   float lastRequest;                   // +0x2f4

   GuiScoreBoardController();           // 0x4feff0
   virtual bool onAdd();                // slot 13, 0x4ff034
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4ff490
   virtual void editResized();          // slot 31, 0x4ff2d4
   virtual void resize(const Point2I &newPosition, const Point2I &newExtent);          // slot 32, 0x4ff2f8
   virtual void onPreRender();          // slot 43, 0x4ff43c
   virtual void inspectRead(Inspect *insp);    // slot 11, 0x4ff6f4
   virtual void inspectWrite(Inspect *insp);   // slot 12, 0x4ff708
   void setHudSize(int size);           // 0x4ff200 (GUESS 0.3)
   void rebuild();                      // 0x4ff270 (GUESS 0.3)

   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5a94, another file)
   virtual ~GuiScoreBoardController();   // slot 7 (0x4ccae8, another file)
   Persistent::Base::Error write( StreamIO &sio, int, int );    // slot 1, 0x4ff550
   Persistent::Base::Error read( StreamIO &sio, int, int );     // slot 0, 0x4ff634
};

class GuiScoreList : public GuiFancyList
{
   typedef GuiFancyList Parent;
public:
   // retail 1.000: nested Row (RTTI 0x4ccc74 Vector<SimGui::GuiScoreList::Row>, verified name; was ::ScoreRow, 167th)
   struct Row                        // 8 B (GUESS 0.4)
   {
      UInt32 id;                          // +0 (compared unsigned by the row callback)
      char *text;                         // +4
   };
   Vector<Row> rows;                    // +0x360
   int hudSize;                         // +0x370
   int isTeam;                          // +0x374

   GuiScoreList();                      // 0x4fe208
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5a8c, another file)
   virtual ~GuiScoreList();             // slot 7 (0x4ccb70, another file)
   virtual void sort();                 // slot 66, 0x4fe7b8
   virtual void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // slot 72, 0x4fecac
   void rebuildColumns();               // 0x4fe274 (GUESS 0.3)
   void updateRows();                   // 0x4fe864 (GUESS 0.3)
   void setHudSize(int size);           // 0x4feb50 (GUESS 0.3)
};

};

typedef SimGui::GuiScoreList::Row ScoreRow;   // was the stand-in name (placeholder_names.csv)

#endif //_GUISCORELIST_H_
