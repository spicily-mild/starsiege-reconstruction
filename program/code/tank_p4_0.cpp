// Reconstruction (partial file of the Tank float file; retail 1.000 0x432cd8, 376 B: Tank::sub_432cd8 alone, cut out of the draft tank_p4.cpp, which
// keeps the old spelling as history). Names GUESSES (0.3).
#include "tank_p.h"
#include "console.h"
#include <m_dot.h>
extern bool missionStarted;       // 0x6b764c (PlayerManager.cpp: set when onMissionStart has run)
extern bool unk6c5b04;            // 0x6c5b04 (tank4 GUESS 0.1)
extern int  unk6c5b14;            // 0x6c5b14 (tank4 GUESS 0.1: compared with Vehicle +0x214)
extern bool hudExtra;             // 0x74d85c (GUESS 0.2)

// The followed object's +0x48 word is SimObject::type, read through the inline getType() (recon/include/simBase.h:314; see hercf_w15_p2.cpp, the Herc
// twin 0x49c5b0, where the form was found 2026-12-06): no named local for the target, two inline fetches of nav->target, `getType() & 0x200`.
// tank_p4.cpp's draft (`DWORD fl; ... (fl = t->flags48.mask()) & 0x200`) read 88.2%; this form is strict SAME-SHAPE (try_func.py).
struct NavObj : NavTarget { BitSet32 getType() const { return flags48; } };

// 0x432cd8 (GUESS name, 0.3; the per-step server/ghost work of the vehicle, called from tick): a ghost runs the client-side steps (the recorded-control
// steps by flagBed); the server side hands the navigator its (empty) order unless the followed vehicle is the player's
void Tank::sub_432cd8()
{
   bool hold = false;
   if (isGhost())
   {
      if (flagBed)
         sub_434bf0();
      else
         sub_434788();
   }
   else if (missionStarted && !unk6c5b04 && mode == 0)
   {
      if (nav->getManeuver() == 7 && unk214 != unk6c5b14)
      {
         if (!(((NavObj *)nav->getTarget())->getType() & 0x200) || nav->getTarget()->unk214 != unk6c5b14)
         {
            hold = true;
            goto done;
         }
      }
      nav->sub_429e54(0, 0);
   }
done:
   if (!hold && mode == 0)
   {
      sub_4338c8();
      sub_433d9c();
   }
   else
      unk4f0 = unk4f4 = 0.0f;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (hold)
      {
         sub_478eb0();
         flagCec = 1;
      }
      else
      {
         if (flagCec && nav->maneuver == 7)
            sub_478f90();
         flagCec = 0;
         sub_42e37c();
      }
   }
   else
   {
      sub_43337c();
      sub_435110();
   }
   sub_434784();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_43579c();
}
