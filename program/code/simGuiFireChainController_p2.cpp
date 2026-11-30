// Reconstruction (retail 1.000): part 2 of simGuiFireChainController.cpp (whole-file draft: bounds, evidence, layout): write 0x4fcc24, read 0x4fcce4,
// inspectWrite 0x4fcd88, inspectRead 0x4fcd90. No data. A part has no constructor, so it emits no vtable.
#include "guiFireChainController_p.h"
#include <string.h>

namespace SimGui
{

// 0x4fcc24 (slot 1)
Persistent::Base::Error GuiFireChainController::write( StreamIO &sio, int version, int user )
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
   return Parent::write(sio, version, user);
}

// 0x4fcce4 (slot 0)
Persistent::Base::Error GuiFireChainController::read( StreamIO &sio, int version, int user )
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
   return Parent::read(sio, version, user);
}

// 0x4fcd88 (slot 12)
void GuiFireChainController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
}

// 0x4fcd90 (slot 11)
void GuiFireChainController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
}

};
