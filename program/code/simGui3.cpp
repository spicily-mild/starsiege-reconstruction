// Reconstruction (retail 1.000), Starsiege-only: SimGui::ProfileDelegate, retail 0x5302d4-0x530a30. Layout: recon/include/simGui3_p.h.
// Bounds (evidence): the file opens at 0x5302d4 (ProfileDelegate ctor, first user of vtable 0x6e2124; the helper set 0x5301e0 before it is the
// previous file's tail); the code ends with the 8-byte Responder thunk 0x530a28 (slot at 0x6e21b0+..), then the header helper set 0x530a30
// (swapped, helperSet_530a30.cpp); RecruitDelegate (0x530b24) follows. Data 0x6e20bc: the tag pair of showPage, "simCanvas", "campaign\\*",
// "Cybrid", "Human", "faces\\%s", "logos\\%s", "Dlg::Error", then the type descriptor and the vtables 0x6e2124 / 0x6e21b0. All names GUESSES.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simGui3_p.h"
#include "guiProfilePack_p.h"
#include "guiButton_p.h"
#include "SaveGame.h"
#include "simGuiTextEdit.h"
namespace SimGui { void playIntroCinematic(SimManager *manager, Canvas *canvas); }   // 0x53fb3c (spMainDelegate_p2.cpp)

namespace SimGui
{

// 0x5302d4 (C30: emits the vtables)
ProfileDelegate::ProfileDelegate()
{
}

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

// 0x530598 (slot 32; thunk 0x530a28 for the Responder). Tags (GUESSES 0.2): 0x232e6 face button, 0x232e7 logo button, 0x232e8 campaign combo,
// 0x232e9 player name edit, 0x232ea squad name edit, 0x232eb OK, 0x232ed / 0x232ee the face / logo pickers (GuiProfilePack), 0x232ef / 0x232f0 the
// two picker pages
DWORD ProfileDelegate::onMessage(SimObject *sender, DWORD msg)
{
   Control *content = canvas->getContentControl();
   switch (msg)
   {
      case 0x232e8:
      {
         GuiComboBox *combo = (GuiComboBox *) content->findControlWithTag(0x232e8);
         const char *sel = ((GuiTextList *) combo->getArrayCtrl())->getSelectedText();
         if (!sel)
            return msg;
         const char *training = SimTagDictionary::getString(0x1fddc);
         bool notTraining = strnicmp(sel, training, strlen(training)) != 0;
         ((GuiProfilePack *) content->findControlWithTag(0x232ed))->setAscending(notTraining);
         ((GuiProfilePack *) content->findControlWithTag(0x232ee))->setAscending(notTraining);
         return msg;
      }
      case 0x232e6:
      {
         showPage(0x232ef);
         GuiProfilePack *pack = (GuiProfilePack *) content->findControlWithTag(0x232ed);
         GuiButton *button = (GuiButton *) content->findControlWithTag(0x232e6);
         if (button->getBitmapName())
            pack->setSelected(button->getBitmapName());
         else if (pack->getSelected())
            button->setBitmap(pack->getSelected(), 0, 0);
         return msg;
      }
      case 0x232e7:
      {
         showPage(0x232f0);
         GuiProfilePack *pack = (GuiProfilePack *) content->findControlWithTag(0x232ee);
         GuiButton *button = (GuiButton *) content->findControlWithTag(0x232e7);
         if (button->getBitmapName())
            pack->setSelected(button->getBitmapName());
         else if (pack->getSelected())
            button->setBitmap(pack->getSelected(), 0x4a, 0x4a);
         return msg;
      }
      case 0x232ed:
      {
         Control *pageA = content->findControlWithTag(0x232ef);
         Control *pageB = content->findControlWithTag(0x232f0);
         if (!pageA->isVisible() && !pageB->isVisible())
            return msg;
         GuiProfilePack *pack = (GuiProfilePack *) content->findControlWithTag(0x232ed);
         GuiButton *button = (GuiButton *) content->findControlWithTag(0x232e6);
         if (pack->getSelected())
            button->setBitmap(pack->getSelected(), 0, 0);
         return msg;
      }
      case 0x232ee:
      {
         Control *pageA = content->findControlWithTag(0x232ef);
         Control *pageB = content->findControlWithTag(0x232f0);
         if (!pageA->isVisible() && !pageB->isVisible())
            return msg;
         GuiProfilePack *pack = (GuiProfilePack *) content->findControlWithTag(0x232ee);
         GuiButton *button = (GuiButton *) content->findControlWithTag(0x232e7);
         if (pack->getSelected())
            button->setBitmap(pack->getSelected(), 0x4a, 0x4a);
         return msg;
      }
      case 0x232eb:
      {
         GuiButton *faceButton = (GuiButton *) content->findControlWithTag(0x232e6);
         GuiButton *logoButton = (GuiButton *) content->findControlWithTag(0x232e7);
         TextEdit *nameEdit = (TextEdit *) content->findControlWithTag(0x232e9);
         TextEdit *squadEdit = (TextEdit *) content->findControlWithTag(0x232ea);
         GuiComboBox *combo = (GuiComboBox *) content->findControlWithTag(0x232e8);
         const char *face = faceButton->getBitmapName();
         const char *logo = logoButton->getBitmapName();
         const char *campaign = ((GuiTextList *) combo->getArrayCtrl())->getSelectedText();
         char name[256];
         char squad[256];
         char facePath[256];
         char logoPath[256];
         nameEdit->getText(name);
         squadEdit->getText(squad);
         int error = 0;
         if (!campaign)
            error = 0x1fe47;
         if (!logo)
            error = 0x1fe46;
         if (!face)
            error = 0x1fe45;
         bool any = false;
         for (const char *p = squad; *p; p++)
            if (*p != ' ')
            {
               any = true;
               break;
            }
         if (!any)
            error = 0x1fe44;
         any = false;
         for (const char *p = name; *p; p++)
            if (*p != ' ')
            {
               any = true;
               break;
            }
         if (!any)
            error = 0x1fe43;
         if (!error)
         {
            sprintf(facePath, "faces\\%s", face);
            sprintf(logoPath, "logos\\%s", logo);
            if (gSaveGame.loadCampaign(campaign, name, facePath, squad, logoPath, false))
            {
               gSaveGame.installCampaign();
               playIntroCinematic(manager, canvas);
            }
            else
               error = 0x1fe48;
         }
         if (error)
         {
            Console->setVariable("$Dlg::Error", SimTagDictionary::getString(manager, error));
            canvas->onMessage(0, 0x1adb4);
         }
         return msg;
      }
   }
   return Parent::onMessage(sender, msg);
}

};
