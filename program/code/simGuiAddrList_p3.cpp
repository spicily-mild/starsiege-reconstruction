// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiAddrList (run `addrlist1`), part p3 of simGuiAddrList.cpp: retail 0x4e4114-0x4e425f (setSelectedAddress, selectAddress, selectName). Bounds and evidence: simGuiAddrList.cpp. Names GUESSES (0.3).
#include <string.h>
#include "guiAddrList_p.h"

namespace SimGui
{

// 0x4e4114: replace the name and the address of the selected row
void GuiAddrList::setSelectedAddress(const char *name, const char *address)
{
   if (selectedRow >= 0 && selectedRow < getNumEntries())
   {
      if (textList[selectedRow].text)
         delete [] textList[selectedRow].text;
      if (textList[selectedRow].data)
         delete [] (char *)textList[selectedRow].data;
      char *nameCopy = new char[strlen(name) + 1];
      strcpy(nameCopy, name);
      textList[selectedRow].data = nameCopy;
      char *addressCopy = new char[strlen(address) + 1];
      strcpy(addressCopy, address);
      textList[selectedRow].text = addressCopy;
   }
}

// 0x4e4224
const char *GuiAddrList::selectAddress(int index)
{
   setSelected(index);
   return getSelectedText();
}

// 0x4e4238
const char *GuiAddrList::selectName(int index)
{
   setSelected(index);
   if (selectedRow == -1)
      return 0;
   return (const char *)textList[selectedRow].data;
}


};
