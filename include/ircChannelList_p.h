// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/fearGuiIRCChannelList.cpp, SimGui::GuiIRCChannelFancyList
// (the IRC "join channel" dialog's channel table: Tribes FearGui::FGIRCChannelList, tribes/program/code/fearGuiIRCChannelList.cpp, is a much
// earlier form on another base) and SimGui::GuiIRCChannelScrollList (its scroll wrapper; only onWake 0x4c0864 is in this file).
// RTTI (verified, tables/rtti_classes_retail.csv): GuiIRCChannelFancyList 912 B (0x390), base SimGui::GuiFancyList (864 B, simGuiFancyList.h),
// vtable 0x6cd9d0 (73 slots), Responder vtable 0x6cdafc at +0x6c; GuiIRCChannelScrollList 476 B, vtable 0x6d3c24.
// Layout from the constructor 0x4bff9c / destructor 0x4c0060 (member names GUESS 0.4, from the Tribes file's `channels` and `show` vectors):
//   +0x360 Resource<GFXBitmap> markBmp (tag 0x27110, the selected-row marker drawn left of the name)
//   +0x364 Vector<Channel *> channels (chunk 5; count +0x364, array +0x370)   +0x374 Vector<Channel *> show (count +0x374, array +0x380)
//   +0x384 / +0x388 / +0x38c Resource<GFXFont> normal / selected / inactive row font (tags 0x251d5 / 0x251d4 / 0x251d8, loaded by onAdd)
//   Channel (8 B): const char *name +0, const char *topic +4 (the retail entry has no ownership flag: the Tribes `fOwnsStrings` is gone).
// Inherited members set by the constructor (names of simGuiFancyList.h / SimpleText): numColumns +0x2e4 = 2, fontNameTag* +0x1bc.. = 0x251d6,
// cellHeight +0x2e8 = 16, numRows +0x2fc = 0, sortKey +0x324 = 0, sortIncreasing +0x328 = 0, varPrefix +0x33c = "$client::IRCChannelList".
#ifndef _IRCCHANNELLIST_P_H_
#define _IRCCHANNELLIST_P_H_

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

class GuiIRCChannelFancyList : public GuiFancyList
{
   typedef GuiFancyList Parent;
public:
   struct Channel                         // the retail type descriptor 0x4c0b40 names it SimGui::GuiIRCChannelFancyList::Channel (as in Tribes)
   {
      const char *name;                   // +0
      const char *topic;                  // +4
   };
   Resource<GFXBitmap> markBmp;           // +0x360
   Vector<Channel *> channels;         // +0x364
   Vector<Channel *> show;             // +0x374
   Resource<GFXFont> fontNormal;          // +0x384
   Resource<GFXFont> fontSelected;        // +0x388
   Resource<GFXFont> fontInactive;        // +0x38c

   GuiIRCChannelFancyList();              // 0x4bff9c
   virtual ~GuiIRCChannelFancyList();     // slot 7, 0x4c0060
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5bcc, another file)
   bool onAdd();                          // slot 13, 0x4c01b8
   void onRemove();                       // slot 14, 0x4c0528
   void clear();                          // 0x4c03b4 (Tribes clear)
   void showMatches(const char *text);    // 0x4c03f4 (Tribes showMatches)
   void sort();                           // slot 66, 0x4c0550
   void addChannel(const char *name, const char *topic, bool ownsStrings = true);   // 0x4c059c (Tribes addChannel; retail ignores the 4th, stack, argument: ret 4)
   const char *getSelectedChannel();      // 0x4c0630 (Tribes getSelectedChannel)
   void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);   // slot 72, 0x4c0654
};

class GuiIRCChannelScrollList : public GuiFancyScrollList
{
   typedef GuiFancyScrollList Parent;
public:
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5 (0x4c5bd4, another file)
   virtual ~GuiIRCChannelScrollList();    // slot 7 (0x4cbd94, another file)
   void onWake();                         // slot 44, 0x4c0864
};

};

#endif
