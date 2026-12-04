// Reconstruction (retail 1.000), Starsiege-only: SimGui::RecPlayerDelegate, the delegate of the recordings screen (list of recordings/*.rec,
// play, delete). Names are GUESSES (RTTI "SimGui::RecPlayerDelegate" verified; the $RecPlayer:: and $Gui::Rec* variables are in the strings).
// Bounds (evidence, decided from the code and the data; the brief's "file, at least" 0x53bbac-0x53f1f0 is TWO 1999 files):
//  * file 1 (waitRoomDelegate.cpp) ends with its Responder thunk 0x53ea48 (8 B, vfunc_32 of the wait room, in the Responder table 0x6e5538
//    that closes its data 0x6e50d4-0x6e5578); this file starts with the RecPlayerDelegate constructor 0x53ea50 (first vtable user).
//  * its literals start at 0x6e557c with ".dtb" ".dtf" ".sae" (default-argument literals of grdBlock.h / grdFile.h / simAction.h: the first literal
//    of a 1999 file, as in optionsDelegate.cpp), end at 0x6e5818; vtable 0x6e5824 (33 slots), RTTI words 0x6e58a8, Responder table 0x6e58b0 whose
//    slot 14 points at the thunk 0x53f1f0 (8 B: add eax,-0x4c / jmp 0x53ec98) that closes the code of this file at 0x53f1f8.
//  * 0x53f1f8 (a float getter, "mov edx,[eax]; fld [edx+0x154]") is another file's code (the neighbour with its own helper set).
// Slot 5 (getClass 0x52ce38-ish) and slot 7 (destructor) are out of line in the Persistent blocks 0x52ce00.. (other file): only declared.
#include "simAction.h"          // for their literals only (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "waitRoomDelegate_p.h"
#include "dustManager.h"               // DustManager::get 0x45bbb8 / clearPools 0x45c3d0 (were the stand-ins isDemoPlaying / stopDemo, 2026-12-04)
#include <windows.h>

namespace SimGui
{

class RecPlayerDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                          // +0x58
   float lastTime;                          // +0x5c (GUESS: the time of the last list refresh / mouse movement)
   Point2I mouse;                           // +0x60 (the cursor position when last polled)
   float timeOut;                           // +0x68 ($pref::NextRecordingTimeOut)

   RecPlayerDelegate();                     // 0x53ea50
   bool onAdd();                            // slot 13, 0x53ebc0
   void preRender();                        // slot 23, 0x53edc4
   Int32 onDialogPop(Control *dialogGui, Int32 message);        // slot 28, 0x53f198
   void onNewContentControl(Control *oldGui, Control *newGui);  // slot 29, 0x53ea88
   DWORD onMessage(SimObject *sender, DWORD msg);               // slot 32, 0x53ec98 (Responder::onMessage override)

   void stripExtension(char *name);         // 0x53efec
   void playSelected();                     // 0x53f01c
   void fillList();                         // 0x53f0a4
};

// 0x53ea88 (slot 29): the recordings screen became the content control
void RecPlayerDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   startShellMusic();
   if (newGui->getTag() == 0x186b5)
   {
      setMusicList("multiplayer;campaign\\human;campaign\\cybrid (Advanced)");
      Console->setIntVariable("$Gui::MainMenuTab", 0x22ab1);
      Console->evaluate("clientCursorOn();", true);
      Control *playButton = newGui->findControlWithTag(0x1fbdd);
      Control *deleteButton = newGui->findControlWithTag(0x1fe2a);
      if (playButton && deleteButton)
      {
         if (Console->getBoolVariable("Gui::RecorderMain", false))
         {
            playButton->setVisible(true);
            deleteButton->setVisible(false);
         }
         else
         {
            playButton->setVisible(false);
            deleteButton->setVisible(true);
         }
      }
      fillList();
      if (((GuiTextList *) canvas->getContentControl()->findControlWithTag(0x222e6))->getSelectedIndex() == -1)
      {
         GuiButton *button = (GuiButton *) canvas->getContentControl()->findControlWithTag(0x1fbfb);
         button->active = false;
         button->setUpdate();
         button = (GuiButton *) canvas->getContentControl()->findControlWithTag(0x1fc28);
         button->active = false;
         button->setUpdate();
      }
      SimGui::hudSetMode(true, false);
      DustManager *dust = DustManager::get(manager);   // 0x45bbb8 (was isDemoPlaying / stopDemo, stand-ins, 2026-12-04)
      if (dust)
         dust->clearPools();
   }
}

// 0x53ebc0 (slot 13)
bool RecPlayerDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   canvas->flag33d = false;
   lastTime = manager->getCurrentTime();
   if (Console->getBoolVariable("$Gui::PlayRecImm", false))
   {
      lastTime -= 14.0f;
      Console->setBoolVariable("$Gui::PlayRecImm", false);
   }
   mouse = canvas->getCursorPos();
   timeOut = Console->getFloatVariable("$pref::NextRecordingTimeOut", 15.0f);
   return true;
}

// 0x53ec98 (slot 32, the Responder::onMessage override): the buttons of the recordings screen
DWORD RecPlayerDelegate::onMessage(SimObject *sender, DWORD msg)
{
   lastTime = manager->getCurrentTime();
   switch (msg)
   {
   case 0x1fbfb:
      playSelected();
      break;
   case 0x1fc28:
      {
      GuiTextList *list = (GuiTextList *) canvas->getContentControl()->findControlWithTag(0x222e6);
      if (list->getSelectedText())
      {
         char buf[256];
         sprintf(buf, "Are you sure you want to delete %s?", list->getSelectedText());
         Console->setVariable("$Dlg::Confirm", buf);
         sprintf(buf, "recordings\\%s.rec", list->getSelectedText());
         Console->setVariable("$RecPlayer::FileToDelete", buf);
         Console->setBoolVariable("$RecPlayer::DeleteConfirmed", false);
         canvas->onMessage(this, 0x1adb9);
      }
      }
      break;
   case 0x186ad:
      Console->getIntVariable("$Gui::MainMenuTab", 0x22ab1);
      Console->setBoolVariable("$Gui::RecLoading", false);
      SimGui::hudSetMode(false, false);
      break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x53edc4 (slot 23): carry out a confirmed delete; play the selected recording after the time-out without input
void RecPlayerDelegate::preRender()
{
   if (Console->getBoolVariable("$RecPlayer::DeleteConfirmed", false))
   {
      Console->setBoolVariable("$RecPlayer::DeleteConfirmed", false);
      GuiTextList *list = (GuiTextList *) canvas->getContentControl()->findControlWithTag(0x222e6);
      const char *file = Console->getVariable("$RecPlayer::FileToDelete");
      if (file && *file)
      {
         if (DeleteFile(file))
         {
            int selected = list->getSelectedIndex();
            list->removeSelected();
            list->setSelected(list->getNumEntries() <= selected ? selected - 1 : selected);
            if (list->getSelectedIndex() == -1)
            {
               GuiButton *button = (GuiButton *) canvas->getContentControl()->findControlWithTag(0x1fbfb);
               button->active = false;
               button->setUpdate();
               button = (GuiButton *) canvas->getContentControl()->findControlWithTag(0x1fc28);
               button->active = false;
               button->setUpdate();
            }
         }
         else
         {
            LPVOID text;
            FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(), 0x400, (LPSTR) &text, 0, NULL);
            Console->setVariable("$Dlg::Error", (const char *) text);
            LocalFree(text);
            canvas->onMessage(this, 0x1adb4);
         }
         Console->setVariable("$RecPlayer::FileToDelete", "");
      }
   }
   Control *content = canvas->getContentControl();
   if (content && content->getTag() != 0x186b5)
      return;
   if (mouse != canvas->getCursorPos())
   {
      lastTime = manager->getCurrentTime();
      mouse = canvas->getCursorPos();
   }
   float elapsed = manager->getCurrentTime();
   elapsed -= lastTime;
   if (elapsed > timeOut)
      playSelected();
}

// 0x53efec: cut a trailing ".rec" off a file name
void RecPlayerDelegate::stripExtension(char *name)
{
   int len = strlen(name);
   if (len >= 4 && !stricmp(&name[len - 4], ".rec"))
      name[len - 4] = 0;
}

// 0x53f01c: start the selected recording
void RecPlayerDelegate::playSelected()
{
   Console->setBoolVariable("$Gui::RecLoading", true);
   lastTime = manager->getCurrentTime();
   GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x222e6));
   const char *name = list->getSelectedText();
   if (name)
   {
      Console->setVariable("Gui::LastMoviePlayed", name);
      Console->evaluatef("playDemo(\"recordings\\\\%s.rec\");", name);
   }
}

// 0x53f0a4: fill the list with the recordings folder's files and select the one played last (or the first)
void RecPlayerDelegate::fillList()
{
   GuiTextList *list = dynamic_cast<GuiTextList *>(canvas->getContentControl()->findControlWithTag(0x222e6));
   WIN32_FIND_DATA find;
   HANDLE handle = FindFirstFile("recordings/*.rec", &find);
   if (handle != INVALID_HANDLE_VALUE)
   {
      do
      {
         char name[256];
         strcpy(name, find.cFileName);
         stripExtension(name);
         list->addEntry(name);
      } while (FindNextFile(handle, &find));
   }
   const char *last;
   int index = 0;
   if ((last = Console->getVariable("Gui::LastMoviePlayed")) && *last)
   {
      index = list->findEntry(last) + 1;
      if (index >= list->getNumEntries())
         index = 0;
   }
   if (index < 0)
      index = 0;
   list->setSelected(index);
}

// 0x53f198 (slot 28): the answer of the "delete this recording?" dialog
Int32 RecPlayerDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
   case 0x1adb9:
      if (message == 0x1adb1)
         Console->setBoolVariable("$RecPlayer::DeleteConfirmed", true);
      else
      {
         Console->setBoolVariable("$RecPlayer::DeleteConfirmed", false);
         Console->setVariable("$RecPlayer::FileToDelete", "");
      }
   }
   return 0;
}

};
