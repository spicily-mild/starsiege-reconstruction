// Reconstruction (partial file p2 of the HUD manager file A, Starsiege-only; retail 1.000 0x508e54-0x509120: HudLayout::read and the end block of the file: the static initialiser
// and destructor of the registration object HudLayout::t, the type descriptors, the TaggedClass functions create/dump/initFields, the inline virtuals processEvent/processQuery).
// Names are GUESSES (see hudManager_p.h). See hudManager.cpp for the file bounds and the evidence. Data: 0x6dc5c8 (t, 0x98 B) and 0x6dc660 (instance).
#define HUDMGR_A_ONLY
#include "hudManager_p.h"

namespace Hud
{

// 0x508e54 (slot 0)
Persistent::Base::Error HudLayout::read(StreamIO &sio, int a, int b)
{
   int count;
   int version;
   sio.read(&version);
   if (version > 2)
      return Ok;
   sio.read(&count);
   for (int i = 0; i < count; i++)
   {
      if (i < 18)
      {
         sio.read(&entry[i].visible);
         sio.read(&entry[i].pos.x);
         sio.read(&entry[i].pos.y);
         sio.read(0x14, &entry[i].kind);
      }
   }
   sio.read(&layoutFlags);
   return Ok;
}

// 0x6dc5c8: the registration object (static initialiser 0x508f60, destructor 0x508fa8)
Persistent::TaggedClass<HudLayout> HudLayout::t(FOURCC('E','S','h','l'));
HudLayout *HudLayout::instance = 0;

};
