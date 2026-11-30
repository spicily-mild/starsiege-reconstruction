// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41a4dc-0x41a6b0: beginRecording and the
// two float constants of its tail; literals 0x6b73d5-0x6b7414, mid-dword start; lead 2026-11-29). A copy of the function of playerPacketStream.cpp,
// which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "playerPacketStream_p.h"
#include <string.h>
#include "simGame.h"

// 0x41a4dc (ESCSDelegate::addStreamClients calls it as sub_41a4dc): writes the header of a recording and posts the timeout event
void PlayerPacketStreamClient::beginRecording()
{
   if (!isServer && owner->getStreamMode() == Net::PacketStream::RecordMode && recordingOk)
   {
      StreamIO *s = owner->getRecorderStream(this);
      if (s->getStatus() != STRM_OK)
      {
         Console->printf("ERROR: recording file error, not recording");
         recordingOk = false;
      }
      else
      {
         unsigned char b = 1;
         s->write(1, &b);
         const char *version = recordingVersion;
         unsigned char len = strlen(version);
         s->write(1, &len);
         s->write(strlen(version), version);
         float zero = 0;
         timePos = s->getPosition();
         s->write(zero);
         s->write(zero);
         SimGame::isRecording = true;
         float timeout = Console->getFloatVariable("pref::RecordTimeOut");
         if (timeout != 0.0f)
         {
            timeoutSeq++;
            // 2026-11-29: the manager as a SimObject * local (postEvent is SimObject's virtual) keeps it in a stack slot as retail does and
            // makes the function identical after normalisation (a SimManager * local took ebp: 94.2%); the time is read through manager
            SimObject *mgr = manager;
            int seq = timeoutSeq;
            float when = 60.0f * timeout + manager->getCurrentTime();
            RecordingTimeoutEvent *ev = new RecordingTimeoutEvent(seq, when);
            mgr->postEvent(ev, false);
         }
      }
   }
}
