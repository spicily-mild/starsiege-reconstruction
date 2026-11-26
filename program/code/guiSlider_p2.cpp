// Reconstruction (retail 1.000), Starsiege-only: part p2 of guiSlider.cpp, retail 0x4de7b4-0x4dea9f (GuiSlider::write, read, inspectRead, inspectWrite; no data).
// Bounds of the whole 1999 file and the layout evidence: see guiSlider.cpp and guiSlider_p.h. Names are GUESSES (0.3-0.4).
#include "guiSlider_p.h"

namespace SimGui
{

// 0x4de7b4 (slot 1)
Persistent::Base::Error GuiSlider::write( StreamIO &sio, int version, int user )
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
   sio.write(zero);
   sio.write(minVal);
   sio.write(midVal);
   sio.write(maxVal);
   return Parent::write(sio, version, user);
}

// 0x4de8d4 (slot 0)
Persistent::Base::Error GuiSlider::read( StreamIO &sio, int version, int user )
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
   sio.read(&minVal);
   sio.read(&midVal);
   sio.read(&maxVal);
   return Parent::read(sio, version, user);
}

// 0x4de9c0 (slot 11)
void GuiSlider::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x62251, minVal);
   insp->read(0x62251, midVal);
   insp->read(0x62251, maxVal);
}

// 0x4dea20 (slot 12)
void GuiSlider::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62251, minVal);
   insp->write(0x62251, midVal);
   insp->write(0x62251, maxVal);
}

};
