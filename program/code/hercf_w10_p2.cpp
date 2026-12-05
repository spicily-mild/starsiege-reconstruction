// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x49f520-0x49fbfc: the handlers of the animation state table at
// 0x6c79b4 and the walk state machine). Names GUESSES (0.2-0.3).
#include "hercf_w10_p.h"

void sub_49f438(Herc *self, bool restart);   // 0x49f438 (hercf_w10_p1.cpp)

void HercF10::anim_49f520()
{
   int s = -1;
   float rate = av()->rates[2];
   switch (av()->thread->getState())
   {
      case 1:
      {
         if (unkC58 != 2)
         {
            sub_49f438(this, false);
            return;
         }
         float a = av()->f9b4 > 0.0f ? av()->f9b4 : -av()->f9b4;
         if (unk500 != 0.0f && av()->fCd0 != 0.0f)
            s = 0;
         else if (a > 0.01f)
         {
            if (a > ((DefV *)def)->f194)
               unkC58 = 5;
            else
               unkC58 = 4;
            sub_49f438(this, true);
            return;
         }
         if (flags5d4.test(0x10))
            s = 3;
         break;
      }
      case 2:
         break;
      case 3:
         switch (unkC58)
         {
            case 0: case 1: case 7:
               if ((unk500 < 0.0f && av()->fCdc > 0.0f) || (unk500 > 0.0f && av()->fCdc < 0.0f))
                  unk500 = -unk500;
         }
         rate = av()->f84 > 0.0f ? av()->f84 : -av()->f84;
         break;
   }
   av()->timeScale = rate * unk500;
   sub_49f0b0(s);
}

void HercF10::anim_49f6c8()
{
   int s = -1;
   float rate;
   switch (av()->thread->getState())
   {
      case 1:
         if (unkC58 != 3)
         {
            sub_49f438(this, false);
            return;
         }
         if (!flags5d4.test(0x10))
            s = 2;
         break;
      case 2:
         break;
      case 3:
         rate = av()->f84 > 0.0f ? av()->f84 : -av()->f84;
         break;
   }
   unk500 = 0.0f;
   av()->fCd8 = 0.0f;
   av()->f9b4 = 0.0f;
   av()->timeScale = 1.0f;
   sub_49f0b0(s);
}

void HercF10::anim_49f764()
{
   int s = -1;
   float rate;
   switch (av()->thread->getState())
   {
      case 1:
         if (unkC58 != 9)
         {
            sub_49f438(this, false);
            return;
         }
         s = 2;
         break;
      case 2:
         break;
      case 3:
         rate = av()->f84;
         break;
   }
   av()->f9b4 = 0.0f;
   unk500 = 0.0f;
   av()->timeScale = 1.0f;
   sub_49f0b0(s);
}

void HercF10::anim_49f7b8()
{
   av()->f9b4 = 0.0f;
   av()->timeScale = 1.0f;
   sub_49f0b0(-1);
}

int HercF10::sub_49f7d4()
{
   if (unkC54 == 0 && flags5d4.test(0x10))
      return 2;
   if ((av()->fCd0 == 0.0f || (((HercW *)this)->isBit2() && unk500 == 0.0f)) && (unkC54 == 0 || unkC54 == 2))
      return 2;
   if (av()->fCd0 >= av()->lim[1] && unk500 >= av()->lim[1])
      return 7;
   if (av()->fCd0 >= av()->lim[0] && unk500 >= av()->lim[0])
      return 1;
   if (unk500 <= av()->lim[0])
      return 0;
   return unkC54;
}

// 0x49f8b4 (GUESS 0.3): the walk state machine step: the rate for the current state, and (through `next`) the state the speeds ask for; it also
// eases the forward speed (+0x500) up to the limit of the state about to start
void HercF10::sub_49f8b4(float *rate, int *next)
{
   *next = -1;
   *rate = av()->rates[unkC54];
   switch (av()->thread->getState())
   {
      case 1:
      {
         if (unkC58 != unkC54)
         {
            if (unkC58 == 2)
            {
               unk500 = av()->fCd8 = 0.0f;
            }
            sub_49f438(this, false);
            return;
         }
         int n = sub_49f7d4();
         if (n != unkC54)
         {
            *next = n;
            if (0.5f < manager->getCurrentTime() - av()->fCf0)
            {
               if (n == 2)
               {
                  if (flags5d4.test(0x10))
                     unk500 = unk500 > 0.0f ? av()->lim[0] : -av()->lim[0];
                  else
                     unk500 = unk500 > 0.0f ? def->aimRate : -def->aimRate;
               }
               else if (unk500 > 0.0f && av()->lim[unkC54] > av()->lim[n] && unk500 < av()->lim[n])
                  unk500 = av()->lim[n];
            }
         }
         break;
      }
      case 2:
      {
         int n = sub_49f7d4();
         if (n != unkC58)
         {
            sub_49f1b8();
            sub_49f8b4(rate, next);
            return;
         }
         if (unkC58 == 2)
            unk500 = av()->fCdc;
         else if (unk500 > 0.0f && av()->lim[unkC54] > av()->lim[n] && unk500 < av()->lim[n])
            unk500 = av()->lim[n];
         break;
      }
      case 3:
         if (unkC58 == 2)
            unk500 = av()->fCdc;
         *rate = av()->f84 > 0.0f ? av()->f84 : -av()->f84;
         break;
   }
   if (av()->fCd0 > 0.0f && unk500 > 0.0f && unk500 < def->aimRate)
      unk500 = def->aimRate;
}

void HercF10::anim_49fb54()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk500;
   sub_49f0b0(s);
}

void HercF10::anim_49fb8c()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk500;
   sub_49f0b0(s);
}

void HercF10::anim_49fbc4()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk500;
   sub_49f0b0(s);
}
