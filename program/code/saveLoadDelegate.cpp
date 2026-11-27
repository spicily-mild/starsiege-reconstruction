// Reconstruction (retail 1.000), Starsiege-only: SimGui::SaveLoadDelegate, the save/load game screen. Whole-file draft, retail
// 0x541950-0x5424e4 (ctor .. thunk of slot 32, then the inline helper set 0x5423f0-0x5424e4) and data 0x6e62c7-0x6e64b4+.
// Bounds evidence (2026-11-27): the previous file is OmniwebDelegate (ctor 0x54155c, vtable 0x6e61e8, no literals, functions end at
// 0x541950); the next file begins with the DebriefDelegate constructor 0x5424e4 (its vtable 0x6e660c lies behind its own literals
// 0x6e6507-: vtable, literals, vtable = a TU boundary between 0x6e64b4+Responder vtable and 0x6e6507). Layout and names: saveLoadDelegate_p.h.
// Every function name is a GUESS (0.3-0.5); strings from the retail literal pool, the $Gui:: variables from the screen's 1999 scripts.
#include "saveLoadDelegate_p.h"

namespace SimGui
{

class GuiButton : public SimpleText { };    // RTTI 0x4c834c, 1052 B (the load / delete buttons; only its ActiveCtrl base is used here)

// 0x541950
SaveLoadDelegate::SaveLoadDelegate()
{
   canvas = 0;
}

// 0x541988 (slot 29): choose the page from $Gui::LoadGame, fill the lists, focus the name edit (save) or select the first file (load)
void SaveLoadDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (Console->getBoolVariable("$Gui::LoadGame", false))
      setPage(1);
   else
      setPage(0);
   showInfo(0);
   refreshFileList();
   canvas->rebuildTabList();
   Control *content = canvas->getContentControl();
   if (page == 0 && gSaveGame.flag16f0)
   {
      showInfo(&gSaveGame);
      Control *edit = content->findControlWithTag(0x23356);
      canvas->makeFirstResponder(edit);
   }
   if (page == 1)
   {
      GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
      if (list->getNumEntries() != 0)
      {
         list->setSelected(0);
         selectionChanged();
      }
   }
}

// 0x541a64 (slot 13)
bool SaveLoadDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   return true;
}

// 0x541aa0: show the controls of one page (0 = save: name edit, 1 = load: file list) and set the title text
void SaveLoadDelegate::setPage(int p)
{
   page = p;
   Control *ctrl;
   SimpleText *title;
   Control *content = canvas->getContentControl();
   switch (p)
   {
      case 0:
         ctrl = content->findControlWithTag(0x23353);
         ctrl->becomeFirstResponder();
         ctrl->setVisible(true);
         ctrl = content->findControlWithTag(0x23354);
         ctrl->setVisible(false);
         title = (SimpleText *) content->findControlWithTag(0x2335f);
         title->setText(SimTagDictionary::getString(manager, 0x1fe6f));
         break;
      case 1:
         ctrl = content->findControlWithTag(0x23353);
         ctrl->setVisible(false);
         ctrl = content->findControlWithTag(0x23354);
         ctrl->becomeFirstResponder();
         ctrl->setVisible(true);
         title = (SimpleText *) content->findControlWithTag(0x2335f);
         title->setText(SimTagDictionary::getString(manager, 0x1fe70));
         break;
   }
}

// 0x541b90: refill the file list with the names in savedGames\*
void SaveLoadDelegate::refreshFileList()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *content = canvas->getContentControl();
      GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
      list->clear();
      WIN32_FIND_DATA find;
      HANDLE h = FindFirstFile("savedGames\\*", &find);
      if (h != INVALID_HANDLE_VALUE)
      {
         do
         {
            if (find.cFileName[0] != '.')
               list->addEntry(find.cFileName);
         } while (FindNextFile(h, &find));
      }
      selectionChanged();
   }
}

// 0x541c34: the file name the player chose: the text of the name edit (save), the selected list entry (load); 0 when none
const char *SaveLoadDelegate::getFileName()
{
   Control *content = canvas->getContentControl();
   if (page == 0)
   {
      GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(content->findControlWithTag(0x23356));
      char *buffer = name;
      edit->getText(buffer);
      if (name[0] == 0)
         buffer = 0;
      return buffer;
   }
   else if (page == 1)
   {
      GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
      return list->getSelectedText();
   }
   return 0;
}

// 0x541cd4: fill the info panel from a save game (head bitmap, pilot name, campaign, last inventory name); 0 clears it
void SaveLoadDelegate::showInfo(SaveGame *game)
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *content = canvas->getContentControl();
      BitmapCtrl *head = dynamic_cast<BitmapCtrl *>(content->findControlWithTag(0x23357));
      SimpleText *pilot = dynamic_cast<SimpleText *>(content->findControlWithTag(0x23358));
      SimpleText *campaign = dynamic_cast<SimpleText *>(content->findControlWithTag(0x23359));
      SimpleText *inventory = dynamic_cast<SimpleText *>(content->findControlWithTag(0x2335a));
      if (game != 0)
      {
         head->setBitmap(game->pilot.headMedia);
         pilot->setText(game->pilot.name);
         campaign->setText(game->str16ec);
         inventory->setText(game->inventoryNames.size() != 0 ? game->inventoryNames.last() : 0);
      }
      else
      {
         head->setBitmap((const char *) 0);
         pilot->setText("");
         campaign->setText("");
         inventory->setText("");
      }
   }
}

// 0x541e64: validate the name and write the global save game; on success leave the screen to SPMain, else show the error dialog
void SaveLoadDelegate::doSave()
{
   const char *file = getFileName();
   if (validateSaveName(file, canvas))
   {
      if (gSaveGame.saveToFile(file))
      {
         refreshFileList();
         leave(true);
         return;
      }
      canvas->onMessage(0, 0x1adb4);
   }
}

// 0x541eb8: the selection of the file list changed: copy the name into the edit (save) or show the info of the file (load)
void SaveLoadDelegate::selectionChanged()
{
   Control *content = canvas->getContentControl();
   GuiTextList *list = dynamic_cast<GuiTextList *>(content->findControlWithTag(0x23355));
   if (page == 0)
   {
      GuiTextEdit *edit = dynamic_cast<GuiTextEdit *>(content->findControlWithTag(0x23356));
      const char *file = list->getSelectedText();
      if (file)
      {
         edit->setText(file);
         edit->setUpdate();
      }
      list->setSelected(-1);
   }
   if (page == 1)
   {
      GuiButton *loadButton = dynamic_cast<GuiButton *>(content->findControlWithTag(0x2335b));
      GuiButton *deleteButton = dynamic_cast<GuiButton *>(content->findControlWithTag(0x2335d));
      const char *file = list->getSelectedText();
      if (file)
      {
         SaveGame game;
         if (game.loadFromFile(file))
         {
            showInfo(&game);
            loadButton->active = true;
            deleteButton->active = true;
         }
         else
         {
            showInfo(0);
            loadButton->active = false;
            deleteButton->active = false;
         }
      }
      else
      {
         loadButton->active = false;
         deleteButton->active = false;
      }
      loadButton->setUpdate();
      deleteButton->setUpdate();
   }
}

// 0x5420bc: the save button: no name = error; an existing file asks for confirmation (dialog 0x1adb9), else save
void SaveLoadDelegate::onSave()
{
   const char *file = getFileName();
   if (file)
   {
      char path[64];
      sprintf(path, "savedGames\\%s", file);
      bool exists = GetFileAttributes(path) != 0xffffffff;
      if (exists)
      {
         Console->setBoolVariable("$Gui::SaveLoadConfirmDelete", false);
         Console->setVariable("Dlg::Confirm", SimTagDictionary::getString(manager, 0x1fe92));
         canvas->onMessage(0, 0x1adb9);
      }
      else
         doSave();
   }
   else
   {
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fe8d));
      canvas->onMessage(0, 0x1adb4);
   }
}

// 0x542174: the load button: read the file into the global save game and install its campaign, else show the error dialog
void SaveLoadDelegate::onLoad()
{
   const char *file = getFileName();
   if (file)
   {
      bool ok = gSaveGame.loadFromFile(file);
      if (ok)
         ok = gSaveGame.installCampaign();
      if (ok)
      {
         leave(false);
         return;
      }
      Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fe90));
      canvas->onMessage(0, 0x1adb4);
   }
}

// 0x5421e4: the delete button: ask for confirmation (the dialog answer is handled in onDialogPop)
void SaveLoadDelegate::onDelete()
{
   if (getFileName())
   {
      Console->setBoolVariable("$Gui::SaveLoadConfirmDelete", true);
      Console->setVariable("Dlg::Confirm", SimTagDictionary::getString(manager, 0x1fe91));
      canvas->onMessage(0, 0x1adb9);
   }
}

// 0x542238: leave the screen: to the single-player main screen after a save, else through the helper of the previous screen
void SaveLoadDelegate::leave(bool toMain)
{
   if (toMain)
      Console->evaluate("guiLoad(\"SPMain.gui\");", true);
   else
      leaveSaveLoad(manager, canvas);
}

// 0x542260: the cancel button (message from the page's cancel control)
void SaveLoadDelegate::onCancel()
{
   Int32 msg = 0;
   if (page == 0)
      msg = 0x186b6;
   else if (page == 1)
      msg = 0x186ad;
   canvas->onMessage(0, msg);
}

// 0x54228c (slot 32; thunk 0x5423e8 for the Responder)
DWORD SaveLoadDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x2335e:
         onCancel();
         break;
      case 0x23355:
         selectionChanged();
         break;
      case 0x2335c:
         if (page == 0)
            onSave();
         break;
      case 0x2335b:
         if (page == 1)
            onLoad();
         break;
      case 0x2335d:
         if (page == 1)
            onDelete();
         break;
      case 0x23356:
         if (page == 0)
            onSave();
         break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x542330 (slot 28): the answer of the delete / overwrite confirmation (dialog 0x1adb9, button 0x1adb1)
Int32 SaveLoadDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   if (dialogGui->getTag() == 0x1adb9 && message == 0x1adb1)
   {
      bool confirmDelete = Console->getBoolVariable("$Gui::SaveLoadConfirmDelete", false);
      bool delayedSave = !confirmDelete;
      if (confirmDelete)
      {
         char path[64];
         sprintf(path, "savedGames\\%s", getFileName());
         DeleteFile(path);
         refreshFileList();
      }
      if (delayedSave)
         Console->setBoolVariable("$Gui::SaveLoadDelayedSave", true);
   }
   return 0;
}

// 0x5423b4 (slot 23): a save confirmed by the overwrite dialog is done here, after the dialog has closed
void SaveLoadDelegate::preRender()
{
   if (Console->getBoolVariable("$Gui::SaveLoadDelayedSave", false))
   {
      Console->setBoolVariable("$Gui::SaveLoadDelayedSave", false);
      doSave();
   }
}

};
