// Reconstruction (retail 1.000), Starsiege-only: DRAFT (not swapped) of the IRC server list, SimGui::GuiIRCServerFancyList (a
// GuiFancyList of "server:port" rows) and GuiIRCServerScrollList. Written by the ircconn run (2026-11-26); only the helper functions that
// compile cleanly are here: the row comparison callback, the list's small helpers and delete/clear. NOT WORKED: constructor 0x4c2db0,
// destructor 0x4c2e64, onAdd 0x4c2fac, onRemove 0x4c3204 (calls the clear helper, GuiFancyList::onRemove, evaluates
// export("$client::*","playerPrefs.cs");), addServer 0x4c32a8, vfunc_74 (the cell renderer) 0x4c3498, onKeyDown 0x4c3764, scroll list onWake
// 0x4c377c, the Vector<Entry *> triple 0x4c37e4-0x4c3830, 0x4c38c8, 0x4c39a0.
// Bounds (evidence): 0x4c2d18 is the file's first function (the qsort callback that reads the static bool at 0x6ce4ac; 0x6ce4ac is the byte
// before the ".sae" header literal 0x6ce4ad, so the file's data starts there, as in guiActionList.cpp); the GuiTextFormat thunks 0x4c2cd0-0x4c2d10
// before it end the ActiveTextFormat file. The file ends before 0x4c3a18 (constructor of GuiIRCTextEdit; vtable 0x6ce704).
// Layout of GuiIRCServerFancyList (RTTI base GuiFancyList 864 B; vtable 0x6ce580, Responder vtable 0x6ce6ac): +0x360 Resource<GFXBitmap>
// (tag 0x27110, loaded by onAdd), +0x364 Vector<Entry *> servers (chunk 5; count +0x364, array +0x370), +0x374 / +0x378 / +0x37c three
// Resource<GFXBitmap> (row background states; tag 0x251d5 loaded for +0x374; GUESS), total 0x380. Entry = { char *name; char *port; } (the
// swapped optionsDelegate_t.h calls these helpers as `ServerList_g`: addServer 0x4c32a8, selectServer 0x4c33e8, deleteSelected 0x4c36b0).
#include "simAction.h"
#include "simGuiFancyList.h"
#include "console.h"
#include "tVector.h"
#include "m_qsort.h"
#include <string.h>

namespace SimGui
{
struct ServerEntry { char *name; char *port; };

static bool sortDescNow = true;      // 0x6ce4ac (GUESS name: retail negates the result when it is set)
static int sortKeyNow;               // 0x720d04 (bss; the column being sorted: 0 name, else port)

// 0x4c2d18: qsort callback over Vector<ServerEntry *> elements
int _USERENTRY compareServers(const void *pa, const void *pb)
{
   int key = sortKeyNow;
   ServerEntry *a = *(ServerEntry **)pa;
   ServerEntry *b = *(ServerEntry **)pb;
   const char *a1, *b1, *a2, *b2;
   if (key == 0)
   {
      a1 = a->name; b1 = b->name; a2 = a->port; b2 = b->port;
   }
   else
   {
      a1 = a->port; b1 = b->port; a2 = a->name; b2 = b->name;
   }
   int r = stricmp(a1, b1);
   if (r == 0)
   {
      if (sortDescNow)
         r = -stricmp(a2, b2);
      else
         r = stricmp(a2, b2);
   }
   else if (sortDescNow)
      r = -r;
   return r;
}

class GuiIRCServerFancyList : public GuiFancyList
{
public:
   Resource<GFXBitmap> sortBmp;          // +0x360
   Vector<ServerEntry *> servers;        // +0x364
   void selectServer(const char *name);  // 0x4c33e8
   ServerEntry *getSelected();           // 0x4c3430
   ServerEntry *getServer(int row);      // 0x4c347c
   void clearServers();                  // 0x4c31a8 (GUESS name 0.3)
   void deleteSelected();                // 0x4c36b0
   void onRemove();                      // 0x4c3204 (slot 14)
   void selectRow(int row);              // 0x4c3458 (GUESS name 0.3)
   void onKeyDown(const Event &event);   // 0x4c3764 (slot 59)
};

// 0x4c33e8
void GuiIRCServerFancyList::selectServer(const char *name)
{
   if (name && *name)
   {
      for (int i = 0; i < servers.size(); i++)
      {
         if (!stricmp(name, servers[i]->name))
         {
            selectedRow = i;
            return;
         }
      }
   }
}

// 0x4c3430
ServerEntry *GuiIRCServerFancyList::getSelected()
{
   if (selectedRow >= 0 && selectedRow < servers.size())
      return servers[selectedRow];
   return NULL;
}

// 0x4c347c
ServerEntry *GuiIRCServerFancyList::getServer(int row)
{
   if (row >= 0 && row < servers.size())
      return servers[row];
   return NULL;
}

// 0x4c31a8
void GuiIRCServerFancyList::clearServers()
{
   for (int i = 0; i < servers.size(); i++)
   {
      delete [] servers[i]->name;
      delete [] servers[i]->port;
      delete servers[i];
   }
   servers.clear();
   numRows = 0;
}

// 0x4c36b0: removes the selected server and re-sorts (virtual slot 66 = sort(), +0x108)
void GuiIRCServerFancyList::deleteSelected()
{
   if (selectedRow >= 0 && selectedRow < servers.size())
   {
      delete [] servers[selectedRow]->name;
      delete [] servers[selectedRow]->port;
      delete servers[selectedRow];
      servers.erase(selectedRow);
      selectedRow = -1;
      sort();
   }
}

// 0x4c3204 (slot 14)
void GuiIRCServerFancyList::onRemove()
{
   clearServers();
   GuiFancyList::onRemove();
   Console->evaluate("export(\"$client::*\",\"playerPrefs.cs\");", false, NULL, 0);
}

// 0x4c3458: selects a row (-1 = none) and fires the list's action
void GuiIRCServerFancyList::selectRow(int row)
{
   // retail 1.000: loads the count into ecx first and keeps the row in ecx for the store and the test; spellings tried (plain if, chained
   // assignment, a count local) all differ in that register order: DIFF at the stop rule
   if (row >= -1 && row < servers.size() && (selectedRow = row) >= 0)
      onAction();
}

// 0x4c3764 (slot 59)
void GuiIRCServerFancyList::onKeyDown(const Event &event)
{
   GuiFancyList::onKeyDown(event);
   onAction();
}

};
