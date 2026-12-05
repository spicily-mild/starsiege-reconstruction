// Private header of the vehw8 class run (2026-12-05): extras for Vehicle::playOrderSound, readPacketControlled, sub_470894, explode.
// Includes vehicle_p.h unchanged; every name here is a GUESS (confidence in the comment).
#ifndef VEHICLE_W8_P_H
#define VEHICLE_W8_P_H
#include "vehicle_p.h"

// 0x74c2d0/d4/d8: three global records with a byte at +0x10 (voice slots playing; GUESS 0.2, vehicle_p1.cpp head comment)
struct VoiceSlot { char pad[0x10]; char active; };
extern VoiceSlot *gVoice0, *gVoice1, *gVoice2;   // 0x74c2d0 / 0x74c2d4 / 0x74c2d8
extern bool squawkAll;                           // 0x6c5b11 (fearPlugin_cc.cpp, GUESS 0.2)
// the voice table of the pilot record: Obj9c4 +0x3c, one tag id per voice line (GUESS 0.2)
struct Obj9c4Voice { char pad[0x3c]; int tab[1]; };
// 0x467010 (chatHelpers_467010.cpp, there named chat467010SendDelayed): the pilot's voice line sent through the chat dispatcher
void chat467010SendDelayed(SimManager *manager, int sender, int target, const char *text, int x2, float delay);
// readPacketControlled: the controlling client's record host (Vehicle +0x2f8): +0x4c is the client object, whose ghost manager sits at +0x9e0 (vehicle_m4.h ClientObj; GUESS 0.2)
#include "netGhostManager.h"
struct ClientW8 { char pad[0x9e0]; Net::GhostManager *gm; };
struct RecHostW8 { char pad[0x4c]; ClientW8 *client; };
// ShieldUpdate::read 0x4669cc and ShieldState::applyRecord 0x466800 are not declared in vehicle_p.h (HEADER REQUEST: add both members, as shieldState.h has them);
// STAND-INS until then (free functions; funcdiff normalises the call target, the relink does not)
void shieldUpdateRead(ShieldUpdate *u, BitStream *stream, int focusBits, int levelBits, int rotationBits);   // 0x4669cc
void shieldApplyRecord(ShieldState *s, ShieldUpdate *rec, int focusBits, int levelBits, int rotationBits);   // 0x466800
#endif
