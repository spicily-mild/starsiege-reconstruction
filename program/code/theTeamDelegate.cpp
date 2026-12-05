// Reconstruction (retail 1.000), Starsiege-only: SimGui::TheTeamDelegate, retail 0x54aa48-0x54abe4. Names GUESSES (0.3). Layout: theTeamDelegate_p.h.
// Bounds (evidence): the file has no constructor of its own (inline in persistent.cpp's create, as the other small delegates); it starts at slot 32
// 0x54aa48, directly after TrainingDelegate's Responder thunk 0x54aa40 (trainingDelegate.cpp) and ends before TutorialDelegate::onMessage 0x54abe4.
// Its literals are "simCanvas" (0x6e6e3f) and "teamPic*.bmp" (0x6e6e49).
#include "theTeamDelegate_p.h"

namespace SimGui
{

// 0x54aa48 (slot 32): 0x1ff1f next picture, 0x1ff20 previous picture (wrapping)
DWORD TheTeamDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x1ff1f:
      current++;
      if (current >= pics.size())
         current = 0;
      showPicture();
      break;
   case 0x1ff20:
      current--;
      if (current < 0)
         current = pics.size() - 1;
      showPicture();
      break;
   }
   return Responder::onMessage(sender, msg);
}

// 0x54aaa4 (slot 13)
bool TheTeamDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   current = 0;
   return true;
}

// 0x54aae4 (slot 29): list the teamPic*.bmp files of the volumes and start at a random one
void TheTeamDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   FindMatch fm("teamPic*.bmp", 256);
   getResourceManager(manager)->findMatches(&fm);
   for (int i = 0; i < fm.numMatches(); i++)
      pics.push_back(stringTable.insert(fm.matchList[i], false));
   current = GetTickCount() % pics.size();
   showPicture();
}

// 0x54ab8c: show the current picture
void TheTeamDelegate::showPicture()
{
   GuiBitmapCtrl *picture = dynamic_cast<GuiBitmapCtrl *>(canvas->getContentControl()->findControlWithTag(0x223c6));
   if (current >= pics.size())
      current = 0;
   picture->setBitmap(pics[current]);
}

};
