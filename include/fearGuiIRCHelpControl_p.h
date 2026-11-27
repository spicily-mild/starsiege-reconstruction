// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/fearGuiIRCHelpControl.cpp (NAME IS THE QUEUE'S, THE CONTENT IS NOT
// A HELP CONTROL: the brief's Tribes files fearGuiIRCHelpControl.cpp / fearGuiIRCActiveTextFormat.cpp belong to retail 0x4c1d3c.. and 0x4c28e0.. (other
// files); the file at 0x4c2d18-0x4c3a18 is the IRC server list, SimGui::GuiIRCServerFancyList + GuiIRCServerScrollList, no Tribes counterpart).
// Same shape as ircChannelList_p.h (sources.py: GuiIRCChannelFancyList, the sibling file that is swapped); layout from ctor 0x4c2db0 / dtor 0x4c2e64:
//   RTTI GuiIRCServerFancyList 896 B (0x380), base GuiFancyList (864 B), vtable 0x6ce580 (73 slots), Responder vtable 0x6ce6ac at +0x6c.
//   +0x360 Resource<GFXBitmap> markBmp (tag 0x27110)  +0x364 Vector<Entry *> servers (count +0x364, array +0x370)
//   +0x374 / +0x378 / +0x37c Resource<GFXFont> normal / selected / inactive row font (tags 0x251d5 / 0x251d4 / 0x251d8, loaded by onAdd)
//   Entry (8 B, strnew copies, deleted by clearServers): char *name +0, char *port +4. Names are GUESSES (0.4) except the RTTI names.
#ifndef _FEARGUIIRCHELPCONTROL_P_H_
#define _FEARGUIIRCHELPCONTROL_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simAction.h"
#include "simGuiFancyList.h"
#include "simGuiCanvas.h"
#include "simResource.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include "m_qsort.h"
#include <string.h>

namespace SimGui
{

struct ServerEntry { char *name; char *port; };

class GuiIRCServerFancyList : public GuiFancyList
{
   typedef GuiFancyList Parent;
public:
   Resource<GFXBitmap> markBmp;           // +0x360
   Vector<ServerEntry *> servers;         // +0x364
   Resource<GFXFont> fontNormal;          // +0x374
   Resource<GFXFont> fontSelected;        // +0x378
   Resource<GFXFont> fontInactive;        // +0x37c

   GuiIRCServerFancyList();               // 0x4c2db0
   virtual ~GuiIRCServerFancyList();      // slot 7, 0x4c2e64
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5c2c, another file)
   bool onAdd();                          // slot 13, 0x4c2fac
   void onRemove();                       // slot 14, 0x4c3204
   void clearServers();                   // 0x4c31a8 (GUESS name 0.3)
   void sort();                           // slot 66, 0x4c322c
   void addServer(const char *name, const char *port);   // 0x4c32a8
   void selectServer(const char *name);   // 0x4c33e8
   ServerEntry *getSelected();            // 0x4c3430
   int getSelectedIndex();                // 0x4c3450
   void selectRow(int row);               // 0x4c3458 (GUESS name 0.3)
   ServerEntry *getServer(int row);       // 0x4c347c
   void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // slot 72, 0x4c3498
   int getCount();                        // 0x4c36a8
   void deleteSelected();                 // 0x4c36b0
   void onKeyDown(const Event &event);    // 0x4c3764 (the Responder thunk 0x4c3968 reaches it)
};

class GuiIRCServerScrollList : public GuiFancyScrollList
{
   typedef GuiFancyScrollList Parent;
public:
   void onWake();                         // slot 44, 0x4c377c
};

};

#endif
