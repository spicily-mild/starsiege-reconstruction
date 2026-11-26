// Reconstruction (partial file of simGuiTicker.cpp; ticker run 2026-11-26). Retail 1.000 0x4df7f4-0x4df968 (loadBitmaps, read; write 0x4df968 is exact too but its range would swallow the instance at 0x4dfa38, see the report). Functions cut from the draft simGuiTicker.cpp (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "tickerCtrl_p.h"
#include "inspect.h"
#include <windows.h>

namespace SimGui
{

// 0x6d7068: the sixteen icon bitmap tags (the data of this file, in front of the default-argument literals)
static const Int32 tickerIconTags[16] =
{
   0x2713e, 0x27140, 0x2713c, 0x27196, 0x27198, 0x2719a, 0x2719c, 0x2719e,
   0x271a0, 0x271a2, 0x271aa, 0x271ac, 0x271ae, 0x271b0, 0x271b3, 0x271b5
};

// 0x4df7f4
void GuiTickerControl::loadBitmaps()
{
   for (int i = 1; i < 17; i++)
   {
      icons[i] = SimResource::loadByTag(manager, tickerIconTags[i - 1], true);
      icons[i]->attribute |= 1;
   }
   frame = SimResource::loadByTag(manager, 0x2713a, true);
   font = SimResource::loadByTag(manager, 0x251e9, true);
}

// 0x4df8b8 (slot 0)
Persistent::Base::Error GuiTickerControl::read( StreamIO &sio, int version, int user )
{
   Int32 dummy;
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   return Parent::read(sio, version, user);
}

};
