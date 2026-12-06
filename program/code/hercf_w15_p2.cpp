// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49c5b0, 636 B). Names GUESSES (0.3).
// The Herc twin of Tank::sub_432cd8 (tank_p4.cpp): the per-step server/ghost work called from Herc::tick. A ghost runs the client-side recorded-control
// steps (by flagBf1); the server side hands the navigator its order unless the followed vehicle is not the player's (then it holds); the speed steps
// follow; the handler of the animation table 0x6c79b4 (slot 0 server, slot 1 ghost) runs by the state at +0xc54. Differs from the Tank: the dead-band
// clamp of the turn rate (+0x9b4 against def +0x84), the table handler, the ground test 0x49e22c.
#include "hercf_w15_p.h"

extern bool missionStarted;       // 0x6b764c (PlayerManager.cpp)
extern bool unk6c5b04;            // 0x6c5b04 (tank4 GUESS 0.1)
extern int  unk6c5b14;            // 0x6c5b14 (tank4 GUESS 0.1: compared with Vehicle +0x214)

// The followed object's +0x48 word is SimObject::type, read through the inline getType() (recon/include/simBase.h:314 `BitSet32 getType() const`; the
// matched esShapeInstance2 parts use the same inline: the word is copied to a stack temporary). NavTarget is a stand-in (herc_p.h, a Vehicle, GUESS 0.2)
// that lacks the inline: this view adds it until the headers owner gives NavTarget getType() (request in the 190th log entry).
// 2026-12-06 (190th): retail fetches nav->target TWICE (reload of +0x2f4, then `mov eax,ecx / add eax,0x48 / mov edx,[eax] / test dh,2 / mov [esp],edx`):
// no named local for the target, and `getType() & 0x200`, not `.test()` (which gives setne/and/test). With a named `NavTarget *t` Borland keeps nav in eax
// (93.4%); with the two inline fetches the function is strict SAME-SHAPE (try_func.py, 11 spellings: work/t190/lead/herc, variant j).
struct NavObj : NavTarget { BitSet32 getType() const { return flags48; } };

void Herc::sub_49c5b0()
{
   bool hold = false;
   if (isGhost())
   {
      if (flagBf1)
         sub_49eb08();
      else
         sub_49e6b4();
   }
   else if (missionStarted && !unk6c5b04 && mode == 0)
   {
      if (nav->getManeuver() == 7 && unk214 != unk6c5b14)
      {
         if (!(((NavObj *)((HercF15 *)this)->followed())->getType() & 0x200) || ((HercF15 *)this)->followed()->unk214 != unk6c5b14)
         {
            hold = true;
            goto done;
         }
      }
      nav->sub_429e54((int)&unkD04, 0);
   }
done:
   if (!hold && mode == 0)
   {
      ((HercF15 *)this)->sub_49d1fc();
      ((HercF9 *)this)->sub_49d620();
   }
   else
      unk4f0 = unk4f4 = 0.0f;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (hold)
      {
         ((HercF15 *)this)->sub_478eb0();
         ((HercF15 *)this)->dv()->hold = 1;
      }
      else
      {
         if (((HercF15 *)this)->dv()->hold && nav->maneuver == 7)
            ((HercF15 *)this)->sub_478f90();
         ((HercF15 *)this)->dv()->hold = 0;
         if (unk9b4 < ((HercF15 *)this)->dw()->f84 && -((HercF15 *)this)->dw()->f84 < unk9b4)
            unk9b4 = 0.0f;
         ((HercF15 *)this)->runHandler();
         ((HercF9 *)this)->sub_49cd10();
      }
   }
   else
   {
      ((HercF8 *)this)->sub_49c82c();
      if (unk9b4 < ((HercF15 *)this)->dw()->f84 && -((HercF15 *)this)->dw()->f84 < unk9b4)
         unk9b4 = 0.0f;
      ((HercF15 *)this)->runHandler();
   }
   ((HercF9 *)this)->sub_49e22c();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_4a3534();
}
