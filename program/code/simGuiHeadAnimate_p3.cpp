// Reconstruction (partial file p3 of simGuiHeadAnimate.cpp, retail 1.000 0x502a90-0x502c54: 0x502a90, 0x502b84). The constructor 0x501e34 (emits the vtable and thunks), onRender 0x502418 (DIFF, the inline getInt(max)) and inspectWrite 0x5029bc (its literals share a dword with p1) are not in a part.
// Bounds of the whole 1999 file, the layout evidence and the names (GUESSES 0.2-0.4): see simGuiHeadAnimate.cpp and guiHeadAnimate_p.h.
#include <string.h>
#include <stdlib.h>
#include "guiHeadAnimate_p.h"
#include "simGame.h"
#include "simWorld.h"
#include "simTagDictionary.h"

namespace SimGui
{

// 0x502a90 (slot 1)
Persistent::Base::Error GuiHeadAnimate::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(bitmapTag);
   sio.write(noFrame);
   return Parent::write(sio, version, user);
}

// 0x502b84 (slot 0)
Persistent::Base::Error GuiHeadAnimate::read( StreamIO &sio, int version, int user )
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
   sio.read(&bitmapTag);
   Int32 nf;
   sio.read(&nf);
   noFrame = nf;
   return Parent::read(sio, version, user);
}

};
