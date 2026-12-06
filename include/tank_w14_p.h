// Reconstruction (private header of tank_w14*.cpp, Tank, retail 1.000 0x4316a4 and 0x435e5c; nothing else includes it).
// tank_p.h is shared and not edited in this run: where a Tank member has no name for the bytes a function reads, a view struct from the retail
// offsets is used (as tank_w7_p.h does). All names are GUESSES (0.2-0.3).
// REQUEST (tank_p.h): rec (TankRecorded, +0xb34) to hold the whole 0x34 B zone: time34 +0xb34, heading +0xb38, b3c +0xb3c, pos40 (Point3F) +0xb40,
// v4c (Point3F) +0xb4c, b58 +0xb58, b5c +0xb5c, b60 +0xb60, b64 +0xb64 (unpackUpdate 0x435e5c reads them); and a member `char flagC28` for
// padc28[0] (+0xc28: unpackUpdate sets it to 1 on the first, manager-less unpack).
#ifndef _TANK_W14_P_H_
#define _TANK_W14_P_H_
#include "tank_p.h"
#include <netGhostManager.h>
struct W14Rec { float time34, heading, b3c; Point3F pos40, v4c; float b58, b5c, b60, b64; };   // +0xb34..+0xb68 (0x34 B)
struct W14Tail { char pad[0xc28]; char flagC28; };                                          // Tank +0xc28
struct W14Mid { char pad[0x2fc]; char flag2fc; };                                          // Vehicle +0x2fc (vehicle_p.h flag2fc)
struct W14Gm { char pad[0x44]; Net::PacketStream *owner; };   // Net::GhostManager +0x44 (retail; the Tribes header has getOwner() at +0x4c: HEADER REQUEST, see the report)
typedef char W14Rec_size_check[sizeof(W14Rec) == 0x34 ? 1 : -1];
#endif
