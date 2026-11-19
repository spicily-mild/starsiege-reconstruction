// Reconstruction (retail 1.000, PlayerManager block 0x41b64c-0x420f90): the priority-message dialog, 0x41fa10 and 0x41fb34.
// NOT swapped: compile and per-function diff only. Layout as in PlayerManager_wpma.cpp (the queue of messages at +0x4dc).
// Every name here is a GUESS (confidence in each comment); IDDLG names are the 1999 tags (tables/tag_refs_retail.csv).
#include "simBase.h"
#include "simEv.h"
#include "console.h"
#include "tVector.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"

#define IDDLG_PRIORITY_MESSAGE          0x1adbc
#define IDDLG_PRIORITY_MESSAGE_HUD      0x1adbd

class PlayerManager : public SimObject
{
   typedef SimObject Parent;
public:
   char pad4c[0x4dc - 0x4c];
   VectorPtr<char *> messageQueue;       // +0x4dc (PlayerManager_wpma.cpp)

   void dequeueMessage();                // 0x41b9a0
   void showPriorityMessageDialog();     // 0x41fa10
   void onPriorityMessageClosed();       // 0x41fb34
};

// reconstruction (retail 1.000, 0x41fa10, 288 B): runs on timer message 8. Unless the priority-message dialog is already the top
// dialog, puts the first queued message in $Dlg::PriorityMesg and opens the dialog (the HUD form when object 0x28b exists);
// while messages are queued it checks again 0.1 s later. Name GUESS (0.4).
void PlayerManager::showPriorityMessageDialog()
{
   if (!messageQueue.size())
      return;
   SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
   SimGui::Control *top = canvas->getTopDialog();
   if (!top || top->getTag() != IDDLG_PRIORITY_MESSAGE)
   {
      Console->setVariable("$Dlg::PriorityMesg", messageQueue.front());
      if (manager->findObject(0x28b))
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE_HUD);
      else
         canvas->onMessage(NULL, IDDLG_PRIORITY_MESSAGE);
   }
   if (messageQueue.size())
      SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
}

// reconstruction (retail 1.000, 0x41fb34, 160 B): called by SimGui::GuiPriorityDlgCtrl (0x500380) when the dialog closes:
// drops the message shown and schedules the next. Name GUESS (0.4).
void PlayerManager::onPriorityMessageClosed()
{
   if (messageQueue.size())
   {
      dequeueMessage();
      if (messageQueue.size())
         SimMessageEvent::post(this, manager->getCurrentTime() + 0.1f, 8);
   }
}
