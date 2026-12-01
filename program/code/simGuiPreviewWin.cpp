// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPreviewWin, 0x4e081c-0x4e12e4 (a framed window that shows a .bmp picture and
// loads its .pal into the world palette). Layout and names: guiPreviewWin_p.h (member and helper names GUESSES).
// Bounds (evidence): the previous GUI file (simGuiTicker_p1.cpp, GuiTitleWin) ends with its Responder thunks 0x4e07d4-0x4e0814 (the GUI
// file-end marker) and says 0x4e081c is a Control::setUpdate thunk of the next file; 0x4e081c is vtable 0x6d4b04 slot 43. The class
// vtable's slot 13 (0x4e101c) and slot 30 (0x4e0824) are in range; 0x4e12e4 is GuiPaletteCtrl::onWake, the next file. Own literals:
// "%s.pal" and "%s.bmp" (0x6d736d-0x6d7378 in the brief). The constructor is not here (0x4d3948, a TaggedClass ctor elsewhere).
#include "guiPreviewWin_p.h"

namespace SimGui
{

// 0x4e081c (slot 43)
void GuiPreviewWin::onPreRender()
{
   setUpdate();
}

// 0x4e0824 (slot 30)
void GuiPreviewWin::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if ((bool)hFont)
   {
      GFXBitmap *a = frame->getBitmap(0);
      sfc->drawBitmap2d(a, &offset, GFX_FLIP_NONE);
      Point2I p(offset.x + extent.x - 1 - a->getWidth(), offset.y);
      sfc->drawBitmap2d(a, &p, GFX_FLIP_X);
      a = frame->getBitmap(1);
      Int32 yb = offset.y + extent.y - 1 - a->getHeight();
      p.x = offset.x;
      p.y = yb;
      sfc->drawBitmap2d(a, &p, GFX_FLIP_NONE);
      p.x = offset.x + extent.x - 1 - a->getWidth();
      sfc->drawBitmap2d(a, &p, GFX_FLIP_X);
      RectI r(offset.x, frame->getBitmap(0)->getHeight() + offset.y, offset.x + 1,
              offset.y + extent.y - 2 - frame->getBitmap(1)->getHeight());
      sfc->drawRect2d_f(&r, 0xf4);
      r.upperL.x = offset.x + extent.x - 3;
      r.lowerR.x = offset.x + extent.x - 2;
      sfc->drawRect2d_f(&r, 0xf4);
      GFXBitmap *c = frame->getBitmap(0);
      r.upperL.x = offset.x + c->getWidth();
      r.upperL.y = offset.y;
      r.lowerR.x = offset.x + extent.x - c->getWidth() - 2;
      r.lowerR.y = offset.y + 15;
      sfc->drawRect2d_f(&r, 0xf0);
      Int32 tw = hFont->getStrWidth(text);
      Point2I tp((r.lowerR.x - r.upperL.x - tw) / 2 + r.upperL.x,
                 (r.lowerR.y - r.upperL.y - hFont->getHeight()) / 2 + r.upperL.y + textVPosDelta);
      sfc->drawText_p(hFont, &tp, text);
      GFXBitmap *d = frame->getBitmap(1);
      r.upperL.x = offset.x + d->getWidth();
      r.upperL.y = extent.y + offset.y - 3;
      r.lowerR.x = offset.x + extent.x - d->getWidth() - 2;
      r.lowerR.y = extent.y + offset.y - 2;
      sfc->drawRect2d_f(&r, 0xf4);
      Int32 top = frame->getBitmap(0)->getHeight() + 2;
      Point2I ext(extent.x - 11, extent.y - top - 6);
      Point2I pos(offset.x + 5, top + offset.y);
      if ((bool)preview)
      {
         sfc->drawBitmap2d(preview, &pos, &ext, GFX_FLIP_NONE);
      }
      else if ((bool)hFontHL)
      {
         const char *s1 = SimTagDictionary::getString(manager, 0x1fc21);
         Point2I q(0, (ext.y >> 1) + pos.y - hFontHL->getHeight());
         if (s1)
         {
            q.x = (ext.x - hFontHL->getStrWidth(s1) >> 1) + pos.x;
            sfc->drawText_p(hFontHL, &q, s1);
         }
         const char *s2 = SimTagDictionary::getString(manager, 0x1fc22);
         q.y += hFontHL->getHeight();
         if (s2)
         {
            q.x = (ext.x - hFontHL->getStrWidth(s2) >> 1) + pos.x;
            sfc->drawText_p(hFontHL, &q, s2);
         }
      }
   }
}

// 0x4e0f5c
void GuiPreviewWin::loadFrame(Int32 tag)
{
   if (manager)
   {
      ResourceManager *res = SimResource::get(manager);
      if (res)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         frame = res->load(name, true);
         for (int i = 0; i < 2; i++)
            frame->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x4e101c (slot 13)
bool GuiPreviewWin::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadFrame(0x2981e);
   return true;
}

// 0x4e1040
bool GuiPreviewWin::setBitmap(const char *name)
{
   char base[256];
   char file[256];
   setUpdate();
   if (!manager || !name)
   {
      palRes = (ResourceObject *)0;
      preview = (ResourceObject *)0;
      return false;
   }
   strcpy(base, name);
   for (int i = strlen(base) - 1; i >= 0; i--)
   {
      if (base[i] == '.')
      {
         base[i] = 0;
         break;
      }
   }
   ResourceManager *res = SimResource::get(manager);
   if (res)
   {
      sprintf(file, "%s.pal", base);
      palRes = res->load(file, true);
      sprintf(file, "%s.bmp", base);
      preview = res->load(file, true);
   }
   if (!((bool)palRes && (bool)preview))
   {
      palRes = (ResourceObject *)0;
      preview = (ResourceObject *)0;
      return false;
   }
   Resource<GFXPalette> pal = SimGame::get()->getWorld()->getPalette();
   if ((bool)pal)
   {
      for (int i = 10; i <= 99; i++)
      {
         pal->palette[0].color[i].peRed = palRes->palette[0].color[i].peRed;
         pal->palette[0].color[i].peGreen = palRes->palette[0].color[i].peGreen;
         pal->palette[0].color[i].peBlue = palRes->palette[0].color[i].peBlue;
      }
      SimGame::get()->getWorld()->setPalette(pal, -1);
   }
   return true;
}

};
