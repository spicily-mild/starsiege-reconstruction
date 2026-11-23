// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScoreList and SimGui::GuiScoreBoardController (the in-game score board), one 1999 file
// in retail address order. Layout and names (all GUESSES except the RTTI names): guiScoreList.h.
// BOUNDS (evidence, score 2026-11-23): ONE file, code 0x4fe114-0x4ff88b, data 0x6dab80-0x6db0a3.
//  * 0x4fe114 is NOT a helper block: it is the qsort callback of the list (reads the statics 0x6dab80 / 0x6dab81), the first function of the file;
//    0x4fe10c (8 B, `add eax,-0x6c / jmp 0x4fdd70`) is the previous file's (GuiMisBriefController) last Responder thunk.
//  * code: compare callback 0x4fe114, GuiScoreList 0x4fe208-0x4feb4f (ctor, rebuildColumns, sort, updateRows) and setHudSize 0x4feb50, onRenderCell 0x4fecac,
//    GuiScoreBoardController 0x4feff0-0x4ff6f3 (ctor, onAdd, setHudSize, rebuild, editResized, resize, onPreRender, onRender, write, read), inspect 0x4ff6f4/0x4ff708, the
//    Vector<ScoreRow> dtor/ctor/resize triple 0x4ff710/0x4ff740/0x4ff75c (48/28/152 B) and nineteen 8-byte Responder thunks 0x4ff7f4-0x4ff88b
//    (controller's, then list's). No 244 B helper block ends this file: 0x4ff88c is the next file's constructor (GuiTextWrap, vtable users).
//  * data: the two statics (0x6dab80, 0x6dab81), ".sae" ".dtb" ".dtf" (C38), the $client::GFL*Score* literals, "%sSort" "Inc" "%f"x3 "%.1f", "Gui::NoAutoCreate", the type
//    descriptor pointers, then the vtables in the order controller (0x6dadc8, Responder 0x6daed8) then list (0x6daf28, Responder 0x6db054): the controller class is
//    DECLARED first (the compiler emits vtables in declaration order), its code stands after the list's.
#include "simAction.h"         // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" in front of the literal pool (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiScoreList.h"

// 0x6dab80 / 0x6dab81: set by sort(), read by the row compare callback: the sort column holds numbers; sort direction
static bool sortNumeric = false;
static bool sortIncNow = true;

// 0x4fe114: qsort callback, compares two rows by the text of the sort column (numbers when the text scans as one, else stricmp, GUESS 0.4); ties
// (and rows without text) fall through to the id.
int _USERENTRY compareScoreRows(const void *pa, const void *pb)
{
   const ScoreRow *a = (const ScoreRow *) pa;
   const ScoreRow *b = (const ScoreRow *) pb;
   bool tie = false;
   bool less = true;
   bool done = false;
   if (a->text == b->text)
   {
      tie = true;
      done = true;
   }
   if (!done && a->text == 0)
   {
      less = true;
      done = true;
   }
   if (!done && b->text == 0)
   {
      less = false;
      done = true;
   }
   if (!done)
   {
      if (sortNumeric)
      {
         float fa = atof(a->text);
         float fb = atof(b->text);
         if (fa == fb)
            tie = true;
         else
            less = fa < fb;
      }
      else
      {
         int c = stricmp(a->text, b->text);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
      }
   }
   if (tie)
      less = a->id < b->id;
   if (less)
   {
      int r = -1;
      if (!sortIncNow)
         r += 2;
      return r;
   }
   int r = 1;
   if (!sortIncNow)
      r += -2;
   return r;
}

namespace SimGui
{

// 0x4fe208
GuiScoreList::GuiScoreList()
   : rows(5)
{
   numColumns = 0x32;
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   hudSize = 0;
   isTeam = 0;
   fixedSize.set(1, 0);
}

// 0x4fe274: set up the columns from the PlayerManager's score column headers (a player's or a team's), widths from the console variables
void GuiScoreList::rebuildColumns()
{
   int col = 0;
   char sortName[256];
   for (int i = 0; i < numColumns; i++)
   {
      columns[i].width = 0x3c;
      columns[i].minWidth = 0x1e;
      columns[i].maxWidth = 0x78;
      columns[i].unknown = 0;
      columns[i].name[0] = 0;
      columns[i].id = i;
   }
   strncpy(columns[col].name, SimTagDictionary::getString(manager, isTeam == 0 ? 0x1fcf6 : 0x1fcf8), 80);
   columns[col].name[80] = 0;
   int minW;
   switch (hudSize)
   {
      case 2:
         minW = 0x18;
         setColumnLimits(col, minW, 300);
         if (isTeam == 0)
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerScoreHudL0", 0x69));
            varPrefix = "$client::GFLPlayerScoreHudL";
         }
         else
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLTeamScoreHudL0", 0x32));
            varPrefix = "$client::GFLTeamScoreHudL";
         }
         break;
      case 1:
         minW = 0x1c;
         setColumnLimits(col, minW, 300);
         if (isTeam == 0)
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerScoreHudH0", 0x91));
            varPrefix = "$client::GFLPlayerScoreHudH";
         }
         else
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLTeamScoreHudH0", 0x41));
            varPrefix = "$client::GFLTeamScoreHudH";
         }
         break;
      default:
         minW = 0x1e;
         setColumnLimits(col, minW, 300);
         if (isTeam == 0)
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLPlayerScoreShell0", 0xa0));
            varPrefix = "$client::GFLPlayerScoreShell";
         }
         else
         {
            setColumnWidth(col, Console->getIntVariable("$client::GFLTeamScoreShell0", 0x50));
            varPrefix = "$client::GFLTeamScoreShell";
         }
         break;
   }
   col++;
   PlayerManager *pm = getPM(manager);
   if (pm)
   {
      Vector<char *> *headers = isTeam == 0 ? &pm->playerColumnHeaders : &pm->teamColumnHeaders;
      int n = headers->size() < 0x31 ? headers->size() : 0x31;
      numColumns = n + 1;
      for (int i = 0; i < n; i++)
      {
         strncpy(columns[col].name, (*headers)[i], 80);
         columns[col].name[80] = 0;
         int w = hFont->getStrWidth(columns[col].name);
         w += hSortBmp->getWidth() + 10;
         setColumnLimits(col, minW, w + 200);
         char buf[256];
         switch (hudSize)
         {
            case 2:
               if (isTeam == 0)
                  sprintf(buf, "$client::GFLPlayerScoreHudL%d", columns[col].id);
               else
                  sprintf(buf, "$client::GFLTeamScoreHudL%d", columns[col].id);
               break;
            case 1:
               if (isTeam == 0)
                  sprintf(buf, "$client::GFLPlayerScoreHudH%d", columns[col].id);
               else
                  sprintf(buf, "$client::GFLTeamScoreHudH%d", columns[col].id);
               break;
            default:
               if (isTeam == 0)
                  sprintf(buf, "$client::GFLPlayerScoreShell%d", columns[col].id);
               else
                  sprintf(buf, "$client::GFLTeamScoreShell%d", columns[col].id);
               break;
         }
         setColumnWidth(col, Console->getIntVariable(buf, w + 0x14));
         col++;
      }
   }
   if (col == 1)
   {
      columns[col].name[0] = 0;
      setColumnLimits(col, minW, 200);
      setColumnWidth(col, 0x14);
      col++;
   }
   numColumns = col;
   sprintf(sortName, "%sSort", varPrefix);
   sortKey = Console->getIntVariable(sortName, 0);
   if (numColumns <= sortKey)
      sortKey = 0;
   strcat(sortName, "Inc");
   sortIncreasing = Console->getBoolVariable(sortName, true);
   sort();
   loadColumns();
   fitColumns();
}

// 0x4fe7b8 (slot 66): sort the rows by the text of the sort column; numerically when the first rows' texts scan as numbers
void GuiScoreList::sort()
{
   float f;
   if (rows.size() > 1)
   {
      sortIncNow = sortIncreasing;
      sortNumeric = rows[0].text != 0 && sscanf(rows[0].text, "%f", &f) == 1;
      if (!sortNumeric && rows.size() > 1)
         sortNumeric = rows[1].text != 0 && sscanf(rows[1].text, "%f", &f) == 1;
      m_qsort(rows.address(), rows.size(), sizeof(ScoreRow), compareScoreRows);
   }
}

static inline BYTE teamBit(int team) { return (team >= 0 && team < 4) ? (1 << team) : 0; }

// 0x4fe864: rebuild the rows from the PlayerManager's clients (or teams): per row the id and a copy of the text of the sort column
void GuiScoreList::updateRows()
{
   int i;
   if (flags.test(Visible))
   {
      for (i = 0; i < rows.size(); i++)
         delete [] rows[i].text;
      rows.clear();
      numRows = 0;
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         if (isTeam == 0)
         {
            Vector<PlayerManager::PlayerRep *> *v = &pm->clients;
            for (i = 0; i < v->size(); i++)
            {
               ScoreRow row;
               row.id = (*v)[i]->id;
               row.text = 0;
               const char *text = 0;
               if (sortKey == 0)
                  text = (*v)[i]->name;
               else if (sortKey - 1 < (*v)[i]->scores.numColumns)
                  text = (*v)[i]->scores.scoreColumns[sortKey - 1];
               if (text && *text)
               {
                  row.text = new char[strlen(text) + 1];
                  strcpy(row.text, text);
               }
               rows.push_back(row);
            }
         }
         else
         {
            BYTE mask = !teamPlay ? 0xf : allowedTeams;
            for (i = 0; i < 4; i++)
            {
               if (teamBit(i) & mask)
               {
                  ScoreRow row;
                  row.id = i;
                  row.text = 0;
                  const char *text = 0;
                  if (sortKey == 0)
                  {
                     switch (teamBit(row.id))
                     {
                        case 1:
                           text = SimTagDictionary::getString(manager, 0x1fc46);
                           break;
                        case 2:
                           text = SimTagDictionary::getString(manager, 0x1fc48);
                           break;
                        case 4:
                           text = SimTagDictionary::getString(manager, 0x1fc47);
                           break;
                        case 8:
                           text = SimTagDictionary::getString(manager, 0x1fc49);
                           break;
                     }
                  }
                  else if (sortKey - 1 < pm->teams[i].numColumns)
                     text = pm->teams[i].scoreColumns[sortKey - 1];
                  if (text && *text)
                  {
                     row.text = new char[strlen(text) + 1];
                     strcpy(row.text, text);
                  }
                  rows.push_back(row);
               }
            }
         }
         numRows = rows.size();
         sort();
      }
   }
}

// 0x4feb50: the font, colours and row geometry of one of the three HUD sizes
void GuiScoreList::setHudSize(int size)
{
   hudSize = size;
   switch (hudSize)
   {
      case 0:
         setFont(0x24e03);
         setFontHL(0x251de);
         setFontDisabled(0x251df);
         cellHeight = 0x14;
         headerHeight = 0x13;
         textVPosDelta = -3;
         headerColor = 0xf0;
         headerLineColor = 0xee;
         gridColor = 0xef;
         break;
      case 1:
         setFont(0x24a47);
         setFontHL(0x24a47);
         setFontDisabled(0x24a49);
         cellHeight = 0xf;
         headerHeight = 0xd;
         textVPosDelta = -2;
         headerColor = 0xf7;
         headerLineColor = 0xf1;
         gridColor = 0xf1;
         break;
      case 2:
         setFont(0x24a46);
         setFontHL(0x24a46);
         setFontDisabled(0x24a48);
         cellHeight = 10;
         headerHeight = 9;
         textVPosDelta = -1;
         headerColor = 0xf7;
         headerLineColor = 0xf1;
         gridColor = 0xf1;
         break;
   }
}

// 0x4fecac (slot 72): draw one cell: the cached sort-column text, the player's / team's name or the score column's text (numbers shown with one decimal)
void GuiScoreList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   GFXFont *font = (row == selectedRow) ? hFontHL : hFontDisabled;
   const char *text = 0;
   if (columns[col].id == sortKey)
      text = rows[row].text;
   else if (col == 0)
   {
      if (isTeam == 0)
      {
         PlayerManager *pm = getPM(manager);
         if (pm)
         {
            PlayerManager::PlayerRep *pr = pm->findClient(rows[row].id);
            text = pr->name;
         }
      }
      else
      {
         switch (teamBit(rows[row].id))
         {
            case 1:
               text = SimTagDictionary::getString(manager, 0x1fc46);
               break;
            case 2:
               text = SimTagDictionary::getString(manager, 0x1fc48);
               break;
            case 4:
               text = SimTagDictionary::getString(manager, 0x1fc47);
               break;
            case 8:
               text = SimTagDictionary::getString(manager, 0x1fc49);
               break;
         }
      }
   }
   else
   {
      PlayerManager *pm = getPM(manager);
      if (pm)
      {
         if (isTeam == 0)
         {
            PlayerManager::PlayerRep *pr = pm->findClient(rows[row].id);
            int idx = columns[col].id;
            if (idx - 1 < pr->scores.numColumns)
               text = pr->scores.scoreColumns[idx - 1];
         }
         else
         {
            int idx = columns[col].id;
            if (idx - 1 < pm->teams[rows[row].id].numColumns)
               text = pm->teams[rows[row].id].scoreColumns[idx - 1];
         }
      }
   }
   if (text && *text)
   {
      Point2I textPos(4, ((cellHeight - font->getHeight()) >> 1) - 3);
      textPos += pos;
      switch (hudSize)
      {
         case 1:
            textPos.y += 1;
            break;
         case 2:
            textPos.y += 2;
            break;
      }
      float f;
      char buf[256];
      if (text && strchr(text, '.') && sscanf(text, "%f", &f) == 1)
      {
         sprintf(buf, "%.1f", f);
         sfc->drawText_p(font, &textPos, buf);
      }
      else
         sfc->drawText_p(font, &textPos, text);
   }
   Parent::onRenderCell(sfc, col, pos, row);
}

// 0x4feff0
GuiScoreBoardController::GuiScoreBoardController()
{
   playerScroll = 0;
   teamScroll = 0;
   playerList = 0;
   teamList = 0;
   hudSize = 0;
}

// the scroll lists' public view for the style fields the controller sets (retail writes them directly; the headers make them protected: GUESS, see report)
struct ScrollStyle : public GuiFancyScrollList
{
   void setStyle(int header, int line) { headerColor = header; lineColor = line; }
   void setPbaTag(int tag) { pbaTag = tag; }
};

// 0x4ff034 (slot 13): build the two scroll lists (players, teams) with their score lists
bool GuiScoreBoardController::onAdd()
{
   if (!Parent::onAdd())
      return false;
   text[0] = 0;
   if (Console->getBoolVariable("Gui::NoAutoCreate", false))
      return true;
   playerScroll = new GuiFancyScrollList;
   if (hudSize != 0)
      ((ScrollStyle *) playerScroll)->setPbaTag(0x2981c);
   manager->addObject(playerScroll);
   addObject(playerScroll);
   playerList = new GuiScoreList;
   if (hudSize != 0)
   {
      playerList->sortBmpTag = 0x27137;
      playerList->reposBmpTag = 0x271a5;
   }
   manager->addObject(playerList);
   playerScroll->setList(playerList);
   teamScroll = new GuiFancyScrollList;
   if (hudSize != 0)
      ((ScrollStyle *) teamScroll)->setPbaTag(0x2981c);
   manager->addObject(teamScroll);
   addObject(teamScroll);
   teamList = new GuiScoreList;
   if (hudSize != 0)
   {
      teamList->sortBmpTag = 0x27137;
      teamList->reposBmpTag = 0x271a5;
   }
   teamList->isTeam = 1;
   manager->addObject(teamList);
   teamScroll->setList(teamList);
   rebuild();
   lastRequest = manager->getCurrentTime();
   return true;
}

// 0x4ff200 (the owner of a score board sets the HUD size): fonts and geometry of both lists, the scroll lists' colours
void GuiScoreBoardController::setHudSize(int size)
{
   hudSize = size;
   if (teamList)
   {
      teamList->setHudSize(hudSize);
      playerList->setHudSize(hudSize);
      if (hudSize != 0)
      {
         ((ScrollStyle *) teamScroll)->setStyle(0xf7, 0xf1);
         ((ScrollStyle *) playerScroll)->setStyle(0xf7, 0xf1);
      }
   }
}

// 0x4ff270: show the team table in team play and rebuild the columns
void GuiScoreBoardController::rebuild()
{
   if (teamScroll != 0)
   {
      bool team = teamPlay;
      teamScroll->setVisible(team);
      teamList->setVisible(team);
      if (team)
         teamList->rebuildColumns();
      playerList->rebuildColumns();
      resize(position, extent);
   }
}

// 0x4ff2d4 (slot 31)
void GuiScoreBoardController::editResized()
{
   Parent::editResized();
   resize(position, extent);
}

// 0x4ff2f8 (slot 32): the team table on top (one row per team of the mask), the player table below it
void GuiScoreBoardController::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, newExtent);
   if (teamScroll != 0)
   {
      int y = 0;
      if (teamScroll->isVisible())
      {
         BYTE mask = !teamPlay ? 0xf : allowedTeams;
         int count = 0;
         for (int i = 0; i < 4; i++)
            if (teamBit(i) & mask)
               count++;
         teamScroll->position.set(0, 0);
         y = teamList->cellHeight * count + teamList->headerHeight;
         y += 0xe;
         teamScroll->extent.set(extent.x, y);
         if (hudSize == 2)
            y += 3;
         else
            y += 7;
         teamScroll->resize(teamScroll->position, teamScroll->extent);
      }
      playerScroll->position.set(0, y);
      playerScroll->extent.set(extent.x, extent.y - y);
      playerScroll->resize(playerScroll->position, playerScroll->extent);
   }
}

// 0x4ff43c (slot 43): a score board event arrived: rebuild the columns
void GuiScoreBoardController::onPreRender()
{
   PlayerManager *pm = getPM(manager);
   if (pm->flag4a4)
   {
      pm->flag4a4 = false;
      rebuild();
   }
}

// 0x4ff490 (slot 30): ask the server for the scores once a second, refresh the rows
void GuiScoreBoardController::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (manager->getCurrentTime() - lastRequest > 1.0f)
   {
      lastRequest = manager->getCurrentTime();
      PlayerManager *pm = getPM(manager);
      if (pm)
         pm->sendScoreInfoRequest(1);
   }
   if (teamList != 0)
   {
      teamList->updateRows();
      playerList->updateRows();
   }
   Parent::onRender(sfc, offset, updateRect);
}

// 0x4ff550 (slot 1): ten reserved dwords (zero), then the base
Persistent::Base::Error GuiScoreBoardController::write( StreamIO &sio, int version, int user )
{
   int zero = 0;
   int d0 = zero;
   sio.write(4, &d0);
   int d1 = zero;
   sio.write(4, &d1);
   int d2 = zero;
   sio.write(4, &d2);
   int d3 = zero;
   sio.write(4, &d3);
   int d4 = zero;
   sio.write(4, &d4);
   int d5 = zero;
   sio.write(4, &d5);
   int d6 = zero;
   sio.write(4, &d6);
   int d7 = zero;
   sio.write(4, &d7);
   int d8 = zero;
   sio.write(4, &d8);
   int d9 = zero;
   sio.write(4, &d9);
   return Parent::write(sio, version, user);
}

// 0x4ff634 (slot 0)
Persistent::Base::Error GuiScoreBoardController::read( StreamIO &sio, int version, int user )
{
   int d;
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   sio.read(4, &d);
   return Parent::read(sio, version, user);
}

// 0x4ff6f4 (slot 11)
void GuiScoreBoardController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   rebuild();
}

// 0x4ff708 (slot 12)
void GuiScoreBoardController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

};
