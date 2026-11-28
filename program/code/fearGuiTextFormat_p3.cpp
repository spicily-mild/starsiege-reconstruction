// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextWrap, part 3 of the 1999 file A: retail 0x4ffbf4-0x4ffef4 (inspectRead, inspectWrite, write, read,
// onMouseDown, onMouseUp; no literals). Bounds, layout, names: fearGuiTextFormat_p1.cpp, fearGuiTextFormat_p.h.
#include "fearGuiTextFormat_p.h"
#include "darkstar.strings.h"
#include "editor.strings.h"

namespace SimGui
{

// 0x4ffbf4 (slot 11)
void GuiTextWrap::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_ALIGNMENT, textVPosDelta);
}

// 0x4ffc30 (slot 12)
void GuiTextWrap::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ALIGNMENT, textVPosDelta);
}

// 0x4ffc70 (slot 1): nine dwords the retail code writes as zero (members removed in 1.000; each a copy of one zero, the compiler keeps it in a register), then textVPosDelta
Persistent::Base::Error GuiTextWrap::write( StreamIO &sio, int version, int user )
{
   Int32 z = 0;
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(Int32(z));
   sio.write(textVPosDelta);
   return Parent::write(sio, version, user);
}

// 0x4ffd5c (slot 0)
Persistent::Base::Error GuiTextWrap::read( StreamIO &sio, int version, int user )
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
   sio.read(&textVPosDelta);
   return Parent::read(sio, version, user);
}

// 0x4ffe20 (slot 54)
void GuiTextWrap::onMouseDown(const Event &event)
{
   if (ignoreMouse)
   {
      Point2I local = globalToLocalCoord(event.ptMouse);
      if (inHitArea(local))
         stateDepressed = true;
      (void) &event;     // register allocation only: retail keeps `event` in esi from the start (an address-taken parameter does that)
   }
   else
   {
      Parent::onMouseDown(event);
      onAction();
   }
}

// 0x4ffe70 (slot 55)
void GuiTextWrap::onMouseUp(const Event &event)
{
   if (ignoreMouse)
   {
      if (stateDepressed)
      {
         stateDepressed = false;
         onAction();
      }
   }
   else
   {
      if (!active)
      {
         Parent::onMouseUp(event);
         return;
      }
      if (root->getMouseLockedControl() == this)
      {
         root->mouseUnlock();
         root->rootMouseMove(event);
      }
      if (stateDepressed)
         stateDepressed = false;
      setUpdate();
   }
}

};
