// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPreviewWin, 0x4e101c-0x4e12e4 (part 2 of simGuiPreviewWin.cpp: onAdd and setBitmap; the parts before it, onPreRender/onRender/loadFrame, wait in the main file) (a framed window that shows a .bmp picture and
// loads its .pal into the world palette). Layout and names: guiPreviewWin_p.h (member and helper names GUESSES).
// Bounds (evidence): the previous GUI file (simGuiTicker_p1.cpp, GuiTitleWin) ends with its Responder thunks 0x4e07d4-0x4e0814 (the GUI
// file-end marker) and says 0x4e081c is a Control::setUpdate thunk of the next file; 0x4e081c is vtable 0x6d4b04 slot 43. The class
// vtable's slot 13 (0x4e101c) and slot 30 (0x4e0824) are in range; 0x4e12e4 is GuiPaletteCtrl::onWake, the next file. Own literals:
// "%s.pal" and "%s.bmp" (0x6d736d-0x6d7378 in the brief). The constructor is not here (0x4d3948, a TaggedClass ctor elsewhere).
#include "guiPreviewWin_p.h"

namespace SimGui
{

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
