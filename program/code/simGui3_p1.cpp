// Part 1 of simGui3.cpp (retail 0x530304-0x530598: dtor, onAdd, slot 29, showPage; the ctor 0x5302d4 stays out, C30: it emits the vtables).
// Reconstruction (retail 1.000), Starsiege-only: SimGui::ProfileDelegate, retail 0x5302d4-0x530a30. Layout: recon/include/simGui3_p.h.
// Bounds (evidence): the file opens at 0x5302d4 (ProfileDelegate ctor, first user of vtable 0x6e2124; the helper set 0x5301e0 before it is the
// previous file's tail); the code ends with the 8-byte Responder thunk 0x530a28 (slot at 0x6e21b0+..), then the header helper set 0x530a30
// (swapped, helperSet_530a30.cpp); RecruitDelegate (0x530b24) follows. Data 0x6e20bc: the tag pair of showPage, "simCanvas", "campaign\\*",
// "Cybrid", "Human", "faces\\%s", "logos\\%s", "Dlg::Error", then the type descriptor and the vtables 0x6e2124 / 0x6e21b0. All names GUESSES.
#include <windows.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simGui3_p.h"

namespace SimGui
{

// 0x530304
ProfileDelegate::~ProfileDelegate()
{
}

// 0x530338
bool ProfileDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x530374 (slot 29): fills the combo box of tag 0x232e8 with the sub-directories of campaign\ (names starting with "Cybrid" and "Human" are
// sorted to the front, in that order), selects "Human"
void ProfileDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   GuiComboBox *combo = (GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x232e8);
   GuiTextList *list = (GuiTextList *) combo->getArrayCtrl();
   Vector<const char *> humans(5);
   Vector<const char *> cybrids(5);
   WIN32_FIND_DATA fd;
   HANDLE h = FindFirstFile("campaign\\*", &fd);
   if (h != INVALID_HANDLE_VALUE)
   {
      do
      {
         if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.')
         {
            if (!strnicmp(fd.cFileName, "Cybrid", 6))
               cybrids.push_back(stringTable.insert(fd.cFileName, true));
            else if (!strnicmp(fd.cFileName, "Human", 5))
               humans.push_back(stringTable.insert(fd.cFileName, true));
            else
               list->addEntry(fd.cFileName);
         }
      } while (FindNextFile(h, &fd));
      FindClose(h);
   }
   for (int i = cybrids.size() - 1; i >= 0; i--)
      list->insertEntry(cybrids[i]);
   for (int i = humans.size() - 1; i >= 0; i--)
      list->insertEntry(humans[i]);
   int index = list->findEntry("Human");
   if (index >= 0)
   {
      list->setSelected(index);
      combo->updateFromArrayCtrl();
   }
   showPage(0);
}

// 0x53054c
void ProfileDelegate::showPage(int tag)
{
   static int tags[2] = { 0x232ef, 0x232f0 };
   for (int i = 0; i < 2; i++)
   {
      Control *c = canvas->getContentControl()->findControlWithTag(tags[i]);
      c->setVisible(tag == tags[i]);
   }
   canvas->rebuildTabList();
}

};
