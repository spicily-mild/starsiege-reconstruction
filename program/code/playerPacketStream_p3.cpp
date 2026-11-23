// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41a444-0x41a498: recordChat (called by the chat dispatcher 0x558490); matcher ppsc). A copy of the functions of
// playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "playerPacketStream_p.h"

// 0x41a444 (called by the chat dispatcher 0x558490): a chat line goes into the recording
void PlayerPacketStreamClient::recordChat(ChatEvent *event)
{
   if (!isServer && owner->getStreamMode() == Net::PacketStream::RecordMode && recordingOk)
   {
      StreamIO *s = owner->getRecorderStream(this);
      unsigned char k = 9;
      s->write(1, &k);
      sub_557824(event, s);
   }
}

