// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 0x401e4c-0x401f48 (onIdle, onExit). All names GUESSES (evidence in esMain.cpp's first comment).
#include "netStats_p.h"
void ESMain::onIdle()
{
   double before = game->getTime();
   game->startFrame();
   double now = game->getTime();
   bool jump = syncTime && before + stepLimit < now;
   if (jump)
   {
      now = before + stepLimit;
      game->forceSetTime(now, true);
   }
   game->advanceToTime(now);
   game->render();
   game->endFrame();
}

void ESMain::onExit()
{
   shutdownA();
   missionBriefFlush();
   missionBriefSetVolumes(SimGame::get()->getManager(SimGame::CLIENT));
   shutdownD();
   shutdownE();
   delete game;
   game = 0;
   freeGridPolyStore();
   CloseHandle(hSem);
}
