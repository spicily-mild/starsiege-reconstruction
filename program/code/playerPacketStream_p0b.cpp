// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x4199e4-0x419a58): the PlayerPacketStreamClient constructor,
// the first user of the class vtable 0x6b7550 and of the base Net::PacketStreamClient vtable 0x6b75d4 (written first by the inlined implicit base constructor).
// Bounds, layout and member names (GUESSES): playerPacketStream.cpp, playerPacketStream_p.h. Id 0x27c is PlayerPacketStreamClientId (esNavMarker_p.h; Tribes: id = PlayerPSCId).
// Initialisation order follows the retail stores (id, isServer, controlObject, cameraKind, camerasFound, timePos, recordStart, playbackOver, recordingOk, timeoutSeq, pos).
#include "playerPacketStream_p.h"

#define PlayerPacketStreamClientId 0x27c

// 0x4199e4
PlayerPacketStreamClient::PlayerPacketStreamClient(bool server)
{
   id = PlayerPacketStreamClientId;
   isServer = server;
   controlObject = 0;
   cameraKind = 0;
   camerasFound = false;
   timePos = -1;
   recordStart = -1.0f;
   playbackOver = false;
   recordingOk = true;
   timeoutSeq = 0;
   pos.set(0, 0, 0);
}
