// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part p5 of guiActiveList.cpp (the draft with the
// bounds, evidence and notes on the functions that differ): GuiActiveList scrollTo, write, read, inspectWrite, inspectRead, scroll_Line_V: retail 0x4f73dc-0x4f77fc. Layout and names (all GUESSES): guiActiveList.h.
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f73dc
void GuiActiveList::scrollTo(Control *ctrl)
{
   if (size() != 0)
   {
      int index = 0;
      iterator i;
      for (i = begin(); i < end(); i++, index++)
         if (*i == ctrl)
            break;
      RectI view(0, 0, parent->extent.x - 1, parent->extent.y - 1);
      if (orientation == 1)
      {
         Int32 top = starts[index] + position.y;
         Int32 bottom = ends[index] + position.y;
         if (top < view.upperL.y)
            position.y += view.upperL.y - top;
         if (bottom > view.lowerR.y)
            position.y += view.lowerR.y - bottom;
      }
      else
      {
         Int32 left = starts[index] + position.x;
         Int32 right = ends[index] + position.x;
         if (left < view.upperL.x)
            position.x += view.upperL.x - left;
         if (right > view.lowerR.x)
            position.x += view.lowerR.x - right;
      }
      resize(position, extent);
   }
}

// 0x4f74d4 (slot 1)
Persistent::Base::Error GuiActiveList::write( StreamIO &sio, int version, int user )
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
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(spacing);
   sio.write(orientation);
   return Parent::write(sio, version, user);
}

// 0x4f7610 (slot 0)
Persistent::Base::Error GuiActiveList::read( StreamIO &sio, int version, int user )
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
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&spacing);
   sio.read(&unused);
   orientation = unused;
   return Parent::read(sio, version, user);
}

// 0x4f771c (slot 12)
void GuiActiveList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, orientation == 1);
   insp->write(IDITG_ENUMERATE_LIST, spacing);
}

// 0x4f7784 (slot 11)
void GuiActiveList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Bool vertical;
   insp->read(IDITG_ENUMERATE_LIST, vertical);
   insp->read(IDITG_ENUMERATE_LIST, spacing);
   orientation = vertical ? 1 : 0;
   relayout();
}

// 0x4f77f4 (slot 48)
Int32 GuiActiveList::scroll_Line_V(RectI &)
{
   return spacing;
}

};
