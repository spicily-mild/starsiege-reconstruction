// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x419e04-0x419e0c: notifyPlaybackOver (slot 28); matcher ppsc). A copy of the functions of
// playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h.
#include "playerPacketStream_p.h"

// 0x419e04 (slot 28)
void PlayerPacketStreamClient::notifyPlaybackOver()
{
   playbackOver = true;
}

