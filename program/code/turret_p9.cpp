// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x446c90-0x446dcc: onIssueOrderEvent and its five order handlers).
// File bounds: see turret.cpp (not written; decided in recon/notes/reports/turret_2026-11-24.md). All names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x446c90 (retail name Turret::onIssueOrderEvent; processEvent case 0x464)
bool Turret::onIssueOrderEvent(TurretOrderEv *ev)
{
   switch (ev->order)
   {
   case 2: return orderSetTarget(ev);
   case 0x10000000: return orderAutoFire(ev);
   case 0x8000000:  return orderFlagA(ev);
   case 0x40000000: return orderActive(ev);
   case 0x80000000: return orderFlagB(ev);
   }
   return false;
}

// 0x446ce4
bool Turret::orderSetTarget(TurretOrderEv *ev)
{
   setTarget(ev->arg1);
   return true;
}

// 0x446cf0
bool Turret::orderAutoFire(TurretOrderEv *ev)
{
   orderFlags.set(0x4, ev->arg2 != 0);
   return true;
}

// 0x446d1c
bool Turret::orderFlagA(TurretOrderEv *ev)
{
   orderFlags.set(0x400, ev->arg2 != 0);
   return true;
}

// 0x446d4c
bool Turret::orderActive(TurretOrderEv *ev)
{
   orderFlags.set(0x100, ev->arg2 != 0);
   sensorEA0.sub_54d5bc(orderFlags.test(0x100) ? 0 : 1);
   return true;
}

// 0x446d9c
bool Turret::orderFlagB(TurretOrderEv *ev)
{
   orderFlags.set(0x800, ev->arg2 != 0);
   return true;
}
