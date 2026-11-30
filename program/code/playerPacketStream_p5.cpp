// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41ab00-0x41ab38: cacheTickSeconds and its constant 0.001 (a long double in the code, 0x41ab2c); matcher ppsc).
// A copy of the function of playerPacketStream.cpp, which holds the bounds and the evidence. All names are GUESSES, see playerPacketStream_p.h. The file's two variables
// (0x6b7324 bool, 0x6b7328 float 0.01f) are data of the file head: both stay retail data (the float is read by the Vehicle code at 0x469fa0).
#include "playerPacketStream_p.h"

extern float packetTickSeconds;         // 0x6b7328 = 0.01f (GUESS name 0.2), defined by playerPacketStream.cpp. 2026-11-30: no longer defined here: the file's data head
                                        // (0x6b7324 flag, 0x6b7328 float) precedes the literals of part p6 (0x6b7414) while p6's code precedes this part, and the
                                        // placement check needs data in code order

// 0x41ab00: the stream's update delay in seconds
void PlayerPacketStreamClient::cacheTickSeconds()
{
   packetTickSeconds = owner->getUpdateDelay() * 0.001L;
}
