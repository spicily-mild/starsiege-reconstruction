// Reconstruction (retail 1.000), Starsiege-only: part p2 of simGuiYNButton.cpp, retail 0x4dbcd4-0x4dbfd0 (inspectRead .. read, 6 functions;
// data: ".sae" and the two "*" filters 0x6d675c-0x6d6765). It includes read 0x4dbf80, which the twin recon/twins/int/code/PaletteCtrl_4dbf80.cpp
// covered before (that swaps line is to be dropped). Bounds of the whole file, layout and names (GUESSES): simGuiYNButton.cpp, guiYNButton_p.h.
#include "guiYNButton_p.h"

namespace SimGui
{

// 0x4dbcd4 (slot 11)
void GuiYNButton::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x61a91, NULL, NULL, yesMessage);
   insp->read(0x61a92, NULL, NULL, noMessage);
}

// 0x4dbd40 (slot 12)
void GuiYNButton::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x61a91, true, "*", yesMessage);
   insp->write(0x61a92, true, "*", noMessage);
}

// 0x4dbdf0 (slot 13)
bool GuiYNButton::onAdd()
{
   fontNameTag = 0x24e15;
   fontNameTagHL = 0x24e14;
   textVPosDelta = -2;
   if (!Parent::onAdd())
      return false;
   loadBitmaps(0x29819);
   return true;
}

// 0x4dbe30 (GUESS 0.3): the seven frame bitmaps (bit 1 of every attribute word set); the control height is the bitmaps' height
void GuiYNButton::loadBitmaps(Int32 tag)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, tag);
         pba = rm->load(name, true);
         for (int i = 0; i < 7; i++)
            pba->getBitmap(i)->attribute |= 1;
         extent.y = pba->getBitmap(0)->height;
      }
   }
}

// 0x4dbf24 (slot 1)
Persistent::Base::Error GuiYNButton::write( StreamIO &sio, int version, int user )
{
   sio.write(yesMessage);
   sio.write(noMessage);
   return Parent::write(sio, version, user);
}

// 0x4dbf80 (slot 0; the twin recon/twins/int/code/PaletteCtrl_4dbf80.cpp, same code)
Persistent::Base::Error GuiYNButton::read( StreamIO &sio, int version, int user )
{
   sio.read(&yesMessage);
   sio.read(&noMessage);
   return Parent::read(sio, version, user);
}

};
