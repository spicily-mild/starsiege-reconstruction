// Reconstruction (private header of vehicle_w14*.cpp = the event handlers of the Vehicle file A, retail 1.000 0x46a88c-0x46c4d0 (processEvent, baseMessageEvent, baseActionEvent);
// nothing else includes it; matcher vehw14, 2026-12-05). Everything here is a GUESS (0.1-0.3) read off the retail code at the addresses named. Extends vehicle_m5.h without moving a member.
#ifndef _VEHICLE_W14_P_H_
#define _VEHICLE_W14_P_H_
#include "vehicle_m5.h"
// processEvent case 0x446 (0x46aac9; GUESS 0.3): an event that carries a whole transform (13 dwords at +0x20): setPosition(tm, true), then stored at Vehicle +0x478
struct VehTransformEvent : public SimEvent { TMat3F tm; };   // +0x20
// processEvent case 0x419 (0x46aa89; GUESS 0.2): an event with a selector at +0x20 (0x1f) and a flag byte at +0x24
struct VehSelectEvent : public SimEvent { int what; bool value; };   // +0x20, +0x24
extern bool gFlag6b8f98;   // 0x6b8f98 (a byte global; name GUESS 0.1; as hercf_w9_p.h, which declares it too)
// 0x4abc20/0x4abc30/0x4abc90/0x4abca8 are Vehicle members of the order file (vehicleOrders.h: onNavigationStopped, onLocalNavigationArrived, onLocalNavigationTimedOut,
// onIssueOrderEvent), which declares its own Vehicle and cannot be included. Free stand-ins (this in eax, the event in edx) until vehicle_p.h declares the members (REQUEST).
bool sub_4abc20(Vehicle *v, const SimEvent *ev);   // 0x4abc20 Vehicle::onNavigationStopped
bool sub_4abc30(Vehicle *v, const SimEvent *ev);   // 0x4abc30 Vehicle::onLocalNavigationArrived
bool sub_4abc90(Vehicle *v, const SimEvent *ev);   // 0x4abc90 Vehicle::onLocalNavigationTimedOut
bool sub_4abca8(Vehicle *v, const IssueOrderEvent *ev);   // 0x4abca8 Vehicle::onIssueOrderEvent
bool sub_471e88(Vehicle *v, const SimEvent *ev);   // 0x471e88 (event 0x453; GUESS)
#endif
