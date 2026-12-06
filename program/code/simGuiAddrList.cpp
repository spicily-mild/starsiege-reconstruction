// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiAddrList, run `addrlist1` 2026-11-30 (file name a GUESS).
// Bounds: retail 0x4e3b9c-0x4e42b0. Starts at the first vtable slot (66, 0x4e3b9c); the three functions and ten thunks at 0x4e3a64-0x4e3b94 are the
// end of the previous file (GuiTextList thunks); the helper set 0x4e42b0-0x4e43a4 (helperSet_4e42b0.cpp) closes this 1999 file; 0x4e43a4 is
// GuiPlayerList. onAdd 0x4e404c is the swapped twin recon/twins/int/code/GuiAddrList_4e404c.cpp. The two functions 0x4e4114 / 0x4e4224 are real
// starts (the brief's "more starts"; each ends in ret + nop padding).
// Names are GUESSES (0.3). Layout and evidence: guiAddrList_p.h.
#include <string.h>
#include "guiAddrList_p.h"

namespace SimGui
{

// 0x4e3b9c (slot 66)
void GuiAddrList::vfunc_68(Entry &entry)
{
   if (entry.text)
      delete [] entry.text;
   if (entry.data)
      delete [] (char *)entry.data;
}

// 0x4e3bc0
GuiAddrList::GuiAddrList()
{
   bmaTag = 0x27110;
   hBmpRow = 0;
   noDuplicates = false;
}

// 0x4e3c14 (slot 44)
// 186th round: strict 86.4% -> 90.9% (cellHeight += form; the retail add ecx,4 / add ecx,ecx / add ecx,6 chain stays on a register, ours goes through memory: 74 B vs 66 B). Tried 10 spellings of (h+4)*2+6.
void GuiAddrList::onWake()
{
   if (bool(hFont))
   {
      cellHeight = hFont->getHeight() + 4;
      cellHeight += cellHeight;
      cellHeight += 6;
   }
}

// 186th round: strict 76.5% -> 98.0% (pt.set(...) and pt = cur; pt.x += bmp width + 3; pt.y -= 1; lineB.set(fMax.x-1, pt.y) moved it; 844 B vs 846 B).
// Left: retail's bool(hBmpRow) test goes through lea eax,[ebx+0x304] and loads [eax] twice (ours caches the handle in edx); ~10 spellings (ref, pointer, const, T* cast, early return) did not move it.
// 0x4e3c58 (slot 30): like GuiTextList::onRender, with the name above the address and a bitmap frame
void GuiAddrList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (textList.size() != 0)
   {
   bool ok = bool(hBmpRow);
   if (ok)
   {
      extent.y = getNumEntries() * cellHeight;
      int topEdge = updateRect.fMin.y - offset.y;
      int bottomEdge = updateRect.fMax.y - offset.y;
      int firstRow = topEdge / cellHeight;
      int lastRow = bottomEdge / cellHeight;
      if (firstRow >= textList.size())
         firstRow = textList.size() - 1;
      if (lastRow >= textList.size())
         lastRow = textList.size() - 1;

      Point2I cur(offset.x, offset.y);
      cur.y += firstRow * cellHeight;
      Point2I pt, lineB;

      for (int row = firstRow; row <= lastRow; row ++)
      {
         pt.set(cur.x + 13, cur.y + textVPosDelta + 4);
         if (row == selectedRow && this == root->getFirstResponder())
         {
            if (bool(hFontHL) && textList[row].text)
            {
               sfc->drawText_p(hFontHL, &pt, (const char *)textList[row].data);
               pt.x += 10;
               pt.y += hFontHL->getHeight() + 4;
               sfc->drawText_p(hFontHL, &pt, textList[row].text);
            }
         }
         else
         {
            if (bool(hFont) && textList[row].text)
            {
               sfc->drawText_p(hFont, &pt, (const char *)textList[row].data);
               pt.x += 10;
               pt.y += hFontHL->getHeight() + 4;
               sfc->drawText_p(hFont, &pt, textList[row].text);
            }
         }
         if (row == selectedRow)
         {
            pt.x = cur.x;
            pt.y = cur.y + 20;
            sfc->drawBitmap2d(hBmpRow, &pt);
         }
         cur.y += cellHeight;
         pt = cur;
         pt.x += hBmpRow->width + 3;
         pt.y -= 1;
         lineB.set(updateRect.fMax.x - 1, pt.y);
         if (pt.y < updateRect.fMax.y)
            sfc->drawLine2d(&pt, &lineB, 0xf0);
      }
   }
   }
}

// 0x4e3fa8: load the row bitmap of the given tag from the tag dictionary's resource manager
void GuiAddrList::setBitmapArray(int tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         hBmpRow = rm->load(name, true);
         if (bool(hBmpRow))
         {
            hBmpRow->attribute |= BMA_TRANSPARENT;
            bmaTag = tag;
         }
      }
   }
}

// 186th round: strict 88.1% unchanged (8 spellings of the copy/store); left: retail has address in edi and name in ebp (ours swapped) and an xor eax,eax before pop ecx.
// 0x4e4070: add an address under its name unless the same address is listed with the same name
void GuiAddrList::addAddress(const char *name, const char *address)
{
   int index = findEntry(address);
   if (index < 0 || stricmp(selectName(index), name) != 0)
   {
      int count = getNumEntries();
      addEntry(address);
      if (count != getNumEntries())
      {
         char *copy = new char[strlen(name) + 1];
         strcpy(copy, name);
         textList[getNumEntries() - 1].data = (void *)copy;
      }
   }
}

// 0x4e4114: replace the name and the address of the selected row
void GuiAddrList::setSelectedAddress(const char *name, const char *address)
{
   if (selectedRow >= 0 && selectedRow < getNumEntries())
   {
      if (textList[selectedRow].text)
         delete [] textList[selectedRow].text;
      if (textList[selectedRow].data)
         delete [] (char *)textList[selectedRow].data;
      char *nameCopy = new char[strlen(name) + 1];
      strcpy(nameCopy, name);
      textList[selectedRow].data = nameCopy;
      char *addressCopy = new char[strlen(address) + 1];
      strcpy(addressCopy, address);
      textList[selectedRow].text = addressCopy;
   }
}

// 0x4e4224
const char *GuiAddrList::selectAddress(int index)
{
   setSelected(index);
   return getSelectedText();
}

// 0x4e4238
const char *GuiAddrList::selectName(int index)
{
   setSelected(index);
   if (selectedRow == -1)
      return 0;
   return (const char *)textList[selectedRow].data;
}

};
