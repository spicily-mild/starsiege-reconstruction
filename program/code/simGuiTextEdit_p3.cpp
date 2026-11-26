// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p3 of simGuiTextEdit.cpp: retail 0x4e32c0-0x4e349b (sort, scroll_Line_V,
// write, read, inspectWrite, inspectRead, onRemove). The constructor 0x4e349c is not in a part (C30: it emits the vtable). Names GUESSES (0.3)
// unless guiTextEdit_p.h says. compareEntries_guess is the swapped twin of 0x4e2c90 (recon/twins/int/code/GuiTextList_4e2c90.cpp), its real name.
#include <string.h>
#include "guiTextEdit_p.h"
#include "m_qsort.h"

#define IDITG_ENUMERATE_LIST    1100029     // 0x10c8fd (as in guiActiveList.cpp)
#define IDITG_NO_DUPLICATES     1100030     // 0x10c8fe (GUESS name)

int _USERENTRY compareEntries_guess(const void *a, const void *b);   // 0x4e2c90 (swapped twin)

namespace SimGui
{

// 0x4e32c0
void GuiTextList::sort()
{
   if (getNumEntries() >= 2)
      m_qsort(textList.address(), textList.size(), sizeof(Entry), compareEntries_guess);
}

// 0x4e32ec (slot 48)
Int32 GuiTextList::scroll_Line_V()
{
   return cellHeight;
}

// 0x4e32f4 (slot 1)
Persistent::Base::Error GuiTextList::write( StreamIO &sio, int version, int user )
{
   bool e = enumerate;
   sio.write(e);
   bool n = noDuplicates;
   sio.write(n);
   return Parent::write(sio, version, user);
}

// 0x4e3350 (slot 0)
Persistent::Base::Error GuiTextList::read( StreamIO &sio, int version, int user )
{
   sio.read(&enumerate);
   sio.read(&noDuplicates);
   return Parent::read(sio, version, user);
}

// 0x4e33e8 (slot 12)
void GuiTextList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDITG_ENUMERATE_LIST, enumerate);
   insp->write(IDITG_NO_DUPLICATES, noDuplicates);
}

// 0x4e3440 (slot 11)
void GuiTextList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(IDITG_ENUMERATE_LIST, enumerate);
   insp->read(IDITG_NO_DUPLICATES, noDuplicates);
}

// 0x4e3488 (slot 14)
void GuiTextList::onRemove()
{
   clear();
   Parent::onRemove();
}

};
