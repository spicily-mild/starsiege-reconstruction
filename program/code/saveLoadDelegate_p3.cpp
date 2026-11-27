// Reconstruction (retail 1.000), Starsiege-only: SimGui::SaveLoadDelegate, part 3 of saveLoadDelegate.cpp: retail 0x541cd4-0x5423e8. showInfo .. preRender (without the thunk 0x5423e8); data 0x6e6300-0x6e641c.
// Cut out of the whole-file draft saveLoadDelegate.cpp (bounds, layout and names there and in saveLoadDelegate_p.h). The constructor
// 0x541950 (it emits the vtable, C30), setPage 0x541aa0 and getFileName 0x541c34 (stop rule, see the draft) stay in the draft.
#include "saveLoadDelegate_p.h"

namespace SimGui
{

class GuiButton : public SimpleText { };    // RTTI 0x4c834c, 1052 B (the load / delete buttons; only its ActiveCtrl base is used here)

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
