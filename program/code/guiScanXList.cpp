// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScanXList (0x50702c-0x507de4 + the compiler's thunk block). Layout and names
// (all GUESSES): guiScanXList.h. Bounds: the file starts at the constructor 0x50702c (first user of vtable 0x6dbfe0) and ends with the nine
// Responder thunks 0x507de4-0x507e24 and the 252 B inline block 0x507e24-0x507f20; 0x507f20 is the next file's constructor.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" after the tag table (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "SaveGame.h"
#include "guiScanXList.h"
#include <string.h>

// 0x6dbf84: tags of the sixteen icon bitmaps (icon[1]..icon[16])
static Int32 iconTags[16] = { 0x2713f, 0x27141, 0x2713d, 0x27197, 0x27199, 0x2719b, 0x2719d, 0x2719f,
                              0x271a1, 0x271a3, 0x271ab, 0x271ad, 0x271af, 0x271b1, 0x271b4, 0x271b6 };

namespace SimGui
{

// 0x50702c
GuiScanXList::GuiScanXList()
{
   numShown = 0;
   selected = 0;
}

// 0x50708c (slot 13)
bool GuiScanXList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadResources();
   active = true;
   return true;
}

// 0x5070b0
void GuiScanXList::loadResources()
{
   for (int i = 1; i < 17; i++)
   {
      icon[i] = SimResource::loadByTag(manager, iconTags[i - 1], true);
      icon[i]->attribute |= BMA_TRANSPARENT;
   }
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   font = SimResource::loadByTag(manager, 0x251df, true);
}

// 0x507174: the icon of an entry kind
GFXBitmap *GuiScanXList::iconFor(int tag)
{
   switch (tag)
   {
      case 0x1fe2b: return icon[1];
      case 0x1fe2c: return icon[2];
      case 0x1fe2d: return icon[3];
      case 0x1ffb8: return icon[4];
      case 0x1ffb9: return icon[5];
      case 0x1ffba: return icon[6];
      case 0x1ffbb: return icon[7];
      case 0x1ffbc: return icon[8];
      case 0x1ffbd: return icon[9];
      case 0x1ffbe: return icon[10];
      case 0x1fee3: return icon[11];
      case 0x1ffbf: return icon[12];
      case 0x1ffc0: return icon[13];
      case 0x1ffc1: return icon[14];
      case 0x1ff2d: return icon[15];
      case 0x1ff2e: return icon[16];
   }
   return 0;
}

// 0x507390: the string tag describing the selected entry's kind (0 = none)
int GuiScanXList::descriptionTag()
{
   if (scanXEntries.empty())
      return 0;
   switch (scanXEntries[selected]->type)
   {
      case 0x1fe2b: return 0x5ad26;
      case 0x1fe2c: return 0x5ad25;
      case 0x1fe2d: return 0x5ad24;
      case 0x1ffb8: return 0x5ad27;
      case 0x1ffb9: return 0x5ad28;
      case 0x1ffba: return 0x5ad29;
      case 0x1ffbb: return 0x5ad2a;
      case 0x1ffbc: return 0x5ad2b;
      case 0x1ffbd: return 0x5ad2c;
      case 0x1ffbe: return 0x5ad2d;
      case 0x1fee3: return 0x5ad2e;
      case 0x1ffbf: return 0x5ad2f;
      case 0x1ffc0: return 0x5ad30;
      case 0x1ffc1: return 0x5ad31;
      case 0x1ff2d: return 0x5ad32;
      case 0x1ff2e: return 0x5ad33;
   }
   return 0;
}

// 0x5074a4 (slot 44, Control::onWake): size the list to the entries the campaign has reached (ids between the two limits) and select the first
void GuiScanXList::onWake()
{
   int low = gSaveGame.campaign->intfe74;
   int high = gSaveGame.campaign->curDate;
   position.y = 0;
   extent.y = 0;
   extent.x = 0xd5;
   int i = 0;
   while (i < scanXEntries.size())
   {
      if (scanXEntries[i]->date >= low)
         break;
      extent.y += scanXEntries[i]->height;
      position.y = -extent.y;
      i++;
   }
   selected = i;
   numShown = i;
   while (numShown < scanXEntries.size())
   {
      if (scanXEntries[numShown]->date > high)
         break;
      extent.y += scanXEntries[numShown]->height;
      numShown++;
   }
   if (selected == numShown)
      selected--;
   if (extent.y < 100)
      extent.y = 100;
   resize(position, extent);
}

// 0x50759c (slot 30)
void GuiScanXList::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (scanXEntries.empty() || !parent)
      return;
   {
      int rowTop = position.y;
      int rowBottom = scanXEntries[0]->height + rowTop;
      int index = 0;
      while (rowBottom <= 0)
      {
         index++;
         rowTop = rowBottom;
         rowBottom += scanXEntries[index]->height;
      }
      while (index < numShown && rowTop < parent->extent.y)
      {
         Point2I pt(offset.x + 6, offset.y + rowTop - position.y + 8);
         ScanXEntry *entry = scanXEntries[index];
         GFXBitmap *bmp = iconFor(entry->type);
         if (bmp)
            sfc->drawBitmap2d(bmp, &pt, GFX_FLIP_NONE);
         pt.x += 0x34;
         pt.y += -5;
         char line[256];
         makeFileName(entry->date, line);
         sfc->drawText_p(font, &pt, line);
         pt.y += font->getHeight();
         for (int i = 0; i < entry->lineCount; i++)
         {
            strncpy(line, entry->longTxt + entry->lineStart[i], entry->lineLen[i]);
            line[entry->lineLen[i]] = 0;
            sfc->drawText_p(font, &pt, line);
            pt.y += font->getHeight();
         }
         if (selected == index)
         {
            RectI sel(offset.x, offset.y + rowTop - position.y, extent.x + offset.x - 1, offset.y + rowBottom - position.y - 1);
            drawSelection(sfc, sel);
         }
         index++;
         if (numShown <= index)
            return;
         rowTop = rowBottom;
         rowBottom += scanXEntries[index]->height;
      }
   }
}

// 0x507844: the frame around the selected row, four flipped corner bitmaps and four edges
void GuiScanXList::drawSelection(GFXSurface *sfc, RectI r)
{
   sfc->drawBitmap2d(frame, &r.upperL, GFX_FLIP_NONE);
   Point2I p2;
   p2.x = r.upperL.x;
   p2.y = r.lowerR.y - frame->height;
   sfc->drawBitmap2d(frame, &p2, GFX_FLIP_Y);
   Point2I p3;
   p3.x = r.lowerR.x - frame->width;
   p3.y = r.upperL.y;
   sfc->drawBitmap2d(frame, &p3, GFX_FLIP_X);
   Point2I p4;
   p4.x = r.lowerR.x - frame->width;
   p4.y = r.lowerR.y - frame->height;
   sfc->drawBitmap2d(frame, &p4, GFX_FLIP_XY);
   RectI left;
   left.upperL.set(r.upperL.x, frame->height + r.upperL.y);
   left.lowerR.set(r.upperL.x + 1, r.lowerR.y - frame->height);
   sfc->drawRect2d(&left, 0xec);
   RectI right;
   right.upperL.set(r.lowerR.x - 1, frame->height + r.upperL.y);
   right.lowerR.set(r.lowerR.x - 2, r.lowerR.y - frame->height);
   sfc->drawRect2d(&right, 0xec);
   Point2I a(frame->width + r.upperL.x, r.upperL.y);
   Point2I b(r.lowerR.x - frame->width, r.upperL.y);
   sfc->drawLine2d(&a, &b, 0xec);
   Point2I c(frame->width + r.upperL.x, r.lowerR.y - 1);
   Point2I d(r.lowerR.x - frame->width, r.lowerR.y - 1);
   sfc->drawLine2d(&c, &d, 0xec);
}

// 0x507a5c (slot 54)
void GuiScanXList::onMouseDown(const Event &event)
{
   if (stateOver)
   {
      mouseLock();
      root->makeFirstResponder(this);
      stateDepressed = true;
   }
   setUpdate();
   if (scanXEntries.empty())
      return;
   Point2I local = globalToLocalCoord(event.ptMouse);
   int rowEnd = scanXEntries[0]->height;
   selected = 0;
   for (; selected < numShown - 1 && rowEnd < local.y; rowEnd += scanXEntries[selected]->height)
      selected++;
   onAction();
}

// 0x507b0c (slot 55)
void GuiScanXList::onMouseUp(const Event &)
{
   mouseUnlock();
   if (stateDepressed)
      stateDepressed = false;
   setUpdate();
}

// 0x507b40 (slot 59)
void GuiScanXList::onKeyDown(const Event &event)
{
   if (event.diKeyCode == DIK_UP || event.diKeyCode == DIK_DOWN)
   {
      if (scanXEntries.empty())
         return;
      if (event.diKeyCode == DIK_UP)
      {
         selected--;
         if (selected < 0)
            selected = 0;
      }
      if (event.diKeyCode == DIK_DOWN)
      {
         selected++;
         if (numShown <= selected)
            selected = numShown - 1;
         if (selected < 0)
            selected = 0;
      }
      scrollToSelection();
      onAction();
   }
   else
      Parent::onKeyDown(event);
}

// 0x507bd0: scroll so that the selected row is inside the parent
void GuiScanXList::scrollToSelection()
{
   if (scanXEntries.empty() || !parent)
      return;
   {
      int top = 0;
      int bottom = scanXEntries[0]->height;
      int i = 0;
      while (i < selected)
      {
         i++;
         top = bottom;
         bottom += scanXEntries[i]->height;
      }
      if (parent->extent.y < position.y + bottom)
         position.y = parent->extent.y - bottom;
      if (position.y + top < 0)
         position.y = -top;
      resize(position, extent);
   }
}

// 0x507c64 (slot 0): nine unused ints, then the parent
Persistent::Base::Error GuiScanXList::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   return Parent::read(sio, version, user);
}

// 0x507d14 (slot 1)
Persistent::Base::Error GuiScanXList::write( StreamIO &sio, int version, int user )
{
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   return Parent::write(sio, version, user);
}

};
