// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part p3 of guiActiveList.cpp (the draft with the
// bounds, evidence and notes on the functions that differ): write, read, inspectWrite, inspectRead, scroll_Line_V of GuiActiveArray: retail 0x4f6b3c-0x4f6f20. Layout and names (all GUESSES): guiActiveList.h.
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f6b3c (slot 1)
Persistent::Base::Error GuiActiveArray::write( StreamIO &sio, int version, int user )
{
   // retail 1.000: seven unused Int32s first
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   Int32 act = autoAction;
   sio.write(act);
   sio.write(gap.x);
   sio.write(gap.y);
   sio.write(cellSize.x);
   sio.write(cellSize.y);
   sio.write(numCols);
   return Parent::write(sio, version, user);
}

// 0x4f6c90 (slot 0)
Persistent::Base::Error GuiActiveArray::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   Int32 act;
   sio.read(&act);
   autoAction = act != 0;
   sio.read(&gap.x);
   sio.read(&gap.y);
   sio.read(&cellSize.x);
   sio.read(&cellSize.y);
   sio.read(&numCols);
   return Parent::read(sio, version, user);
}

// 0x4f6da8 (slot 12)
void GuiActiveArray::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, numCols);
   insp->write(IDITG_ENUMERATE_LIST, gap);
   insp->write(IDITG_ENUMERATE_LIST, cellSize);
   insp->write(IDITG_ENUMERATE_LIST, autoAction);
}

// 0x4f6e60 (slot 11)
void GuiActiveArray::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_ENUMERATE_LIST, numCols);
   insp->read(IDITG_ENUMERATE_LIST, gap);
   insp->read(IDITG_ENUMERATE_LIST, cellSize);
   insp->read(IDITG_ENUMERATE_LIST, autoAction);
   layoutAll();
}

// 0x4f6f18 (slot 48)
Int32 GuiActiveArray::scroll_Line_V(RectI &)
{
   return cellSize.y;
}

};
