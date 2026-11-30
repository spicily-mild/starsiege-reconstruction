// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiAddrList*.cpp: SimGui::GuiAddrList (run `addrlist1`, 2026-11-30).
// Nothing else includes it. Base SimGui::GuiTextList is used from guiTextEdit_p.h (the most complete declaration; sources.py GuiTextList showed
// guiTextEdit_p.h, inputConfigDelegate_p.h, saveLoadDelegate_p.h ... all re-declaring parts of it; no stand-in made here).
// Layout evidence: RTTI 776 B = 0x308, base GuiTextList 0x300, vtable 0x6d7c50 (68 slots), Responder vtable 0x6d7d68 at +0x6c (ctor 0x4e3bc0).
//   +0x300 int bmaTag (ctor sets 0x27110; setBitmapArray 0x4e3fa8 stores the tag it loaded)   +0x304 Resource<GFXBitmap> hBmpRow (loaded by tag
//   in setBitmapArray, flag |= 1 like GuiTextList::hBmpSelected; onRender draws it at the left of the selected row, and its width + 3 positions a
//   separator line).  Names GUESSES (0.3); sources.py showed no Tribes / fork / June 1999 name for them.
// The list is a list of addresses: Entry.text (+4) is the address string (searched by findEntry), Entry.data (+8, a strnew copy) the server name,
// drawn above the address by onRender (GUESS 0.3 from the two drawText calls: +8 first, then +4 one line lower).
#ifndef _GUIADDRLIST_P_H_
#define _GUIADDRLIST_P_H_

#include "guiTextEdit_p.h"

namespace SimGui
{

class GuiAddrList : public GuiTextList
{
private:
   typedef GuiTextList Parent;

public:
   Int32 bmaTag;                 // +0x300
   Resource<GFXBitmap> hBmpRow;  // +0x304

   GuiAddrList();                                           // 0x4e3bc0

   virtual void vfunc_68(Entry &entry);                     // slot 66, 0x4e3b9c: frees the text and the name
   virtual void onWake();                                   // slot 44, 0x4e3c14
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e3c58
   virtual bool onAdd();                                    // slot 13, 0x4e404c (twin file GuiAddrList_4e404c.cpp)

   void setBitmapArray(int tag);                            // 0x4e3fa8 (name from the twin file)
   void addAddress(const char *name, const char *address);  // 0x4e4070 (GUESS 0.3)
   void setSelectedAddress(const char *name, const char *address);   // 0x4e4114 (GUESS 0.3)
   const char *selectAddress(int index);                    // 0x4e4224 (GUESS 0.3)
   const char *selectName(int index);                       // 0x4e4238 (GUESS 0.3)
};

};

#endif
