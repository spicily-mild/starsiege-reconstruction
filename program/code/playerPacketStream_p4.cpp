// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41a6b0-0x41a860: notifyRecordOver (slot 29) and setCamera; matcher ppsc). A copy of the functions of
// playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "playerPacketStream_p.h"
#include "simGame.h"

// 0x41a6b0 (slot 29): the recording is over: the length goes back into the header
void PlayerPacketStreamClient::notifyRecordOver()
{
   StreamIO *s = owner->getRecorderStream(this);
   int cur = s->getPosition();
   s->setPosition(timePos);
   float length = manager->getCurrentTime() - recordStart;
   s->write(length);
   s->setPosition(cur);
   unsigned char b = 2;
   s->write(1, &b);
   SimGame::isRecording = false;
}

// 0x41a730: the camera in use changes (the target is the object it looks at; its ghost index goes into the recording)
void PlayerPacketStreamClient::setCamera(SimObject *cam, SimNetObject *target)
{
   if (!camerasFound)
      findCameras();
   if (isServer || owner->getStreamMode() != Net::PacketStream::RecordMode || !recordingOk)
      cameraKind = cameraKindOf(cam);
   else
   {
      StreamIO *s = owner->getRecorderStream(this);
      if (cameraKind == 0)
      {
         int cur = s->getPosition();
         s->setPosition(timePos);
         float length = manager->getCurrentTime() - recordStart;
         s->write(length);
         timePos = s->getPosition();
         s->setPosition(cur);
      }
      cameraKind = cameraKindOf(cam);
      unsigned char b = 3;
      s->write(1, &b);
      unsigned char k = cameraKind;
      s->write(1, &k);
      if (target)
      {
         int index = target->getNetIndex();
         s->write(4, &index);
      }
      else
      {
         int zero = 0;
         s->write(4, &zero);
      }
   }
}

