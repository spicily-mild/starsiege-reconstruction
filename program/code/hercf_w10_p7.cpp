// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x49fbfc, 692 B). Names GUESSES (0.2-0.3).
// Handler of the animation table (0x6c79b4) slot 0 of state 4 (the turn in place): keeps the turn speed from the definition (+0x194) with the
// sign of +0xce0, restarts the sequence (sub_49f1b8) and runs itself again when the turn is over, else starts the next state.
#include "hercf_w10_p.h"

void sub_49f438(Herc *self, bool restart);   // 0x49f438 (hercf_w10_p1.cpp)

void HercF10::anim_49fbfc()
{
   int s = -1;
   float rate = av()->rates[4];
   float speed = av()->f9b4;
   switch (av()->thread->getState())
   {
   case 1:
   {
      if (unkC58 != unkC54)
      {
         if (unkC58 == 2)
            ;
         sub_49f438(this, false);
         return;
      }
      if (av()->f9b4 == 0.0f || av()->fCd0 != 0.0f)
      {
         s = 2;
         if (av()->fCe0 >= 0.0f)
            speed = ((DefV *)def)->f194;
         else
            speed = -((DefV *)def)->f194;
      }
      else
      {
         if ((av()->f9b4 > 0.0f ? av()->f9b4 : -av()->f9b4) > ((DefV *)def)->f194)
            s = 5;
      }
      break;
   }
   case 2:
   {
      switch (unkC58)
      {
         case 2:
            if (av()->f9b4 != 0.0f && av()->fCd0 == 0.0f)
            {
               sub_49f1b8();
               anim_49fbfc();
               return;
            }
            if (av()->fCe0 >= 0.0f)
               speed = ((DefV *)def)->f194;
            else
               speed = -((DefV *)def)->f194;
            break;
         case 5:
            if (av()->f9b4 != 0.0f)
            {
               if ((av()->f9b4 > 0.0f ? av()->f9b4 : -av()->f9b4) > ((DefV *)def)->f194)
                  break;
            }
            sub_49f1b8();
            anim_49fbfc();
            return;
      }
      break;
   }
   case 3:
   {
      if (unkC58 == 2 && av()->f9b4 < ((DefV *)def)->f84 && -((DefV *)def)->f84 < av()->f9b4)
         speed = av()->fCe0 >= 0.0f ? ((DefV *)def)->f194 : -((DefV *)def)->f194;
      rate = av()->f84;
   }
   }
   unk500 = 0.0f;
   if (rate == 0.0f)
   {
      if (av()->fCe0 > 0.0f)
         av()->timeScale = 1.0f;
      else
         av()->timeScale = -1.0f;
   }
   else
      av()->timeScale = rate * speed;
   sub_49f0b0(s);
}
