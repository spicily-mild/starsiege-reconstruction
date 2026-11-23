// Reconstruction (partial file p5 of the ActionCoordinator file, Starsiege-only; retail 1.000 0x459b98-0x459be8: endPlaybackIfPlaying). Data-free run: no literals of its own.
// Names are GUESSES (see actionCoordinator.h and actionCoordinator.cpp for the file bounds and the evidence).
#include "actionCoordinator.h"
#include "netPacketStream.h"


// 0x459b98 (GUESS name 0.3): during a playback (recording shown) the action ends it
void ActionCoordinator::endPlaybackIfPlaying()
{
   StreamClientView *client = (StreamClientView *) manager->findObject(0x27c);
   if (client)
   {
      if (client->isPlayback())
      {
         Net::PacketStream *ps = (Net::PacketStream *) manager->findObject(0x800);
         if (ps)
            ps->endPlayback();
      }
   }
}

