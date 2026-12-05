// Reconstruction (partial file of the Herc float file 3, slot-1 animation handlers; retail 1.000 0x4a0b7c-0x4a11ec). Names GUESSES (0.2-0.3).
// Bounds: the file starts with the swapped helperSet_4a0a88 (0x4a0a88-0x4a0b7c) and ends before helperSet_4a1b08. The handlers are the twins of
// hercf_w10_p2.cpp's slot-0 handlers (0x49f520, 0x49f6c8, 0x49f764, 0x49f7b8, 0x49f8b4, 0x49fb54..) with the turn input at +0x504 / other speeds.
#include "hercf_w11_p.h"

void sub_49f438(Herc *self, bool restart);   // 0x49f438 (hercf_w10_p1.cpp)

static inline bool tiny(float v) { return v * v < 1e-12f; }   // two-layer bool and a spilled copy of the argument in retail

void HercF11::anim_4a0b7c()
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
         if (unk500 != 0.0f && !tiny(bv()->fB5c))
            s = 0;
         else if (a > 0.01f && (isRemote() || !tiny(bv()->fB60)))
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

void HercF11::anim_4a0d84()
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

void HercF11::anim_4a0e20()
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
   vCf8.set(0, 0, 0);
   av()->timeScale = 1.0f;
   sub_49f0b0(s);
}

void HercF11::anim_4a0e8c()
{
   av()->f9b4 = 0.0f;
   unk500 = 0.0f;
   vCf8.set(0, 0, 0);
   av()->timeScale = 1.0f;
   sub_49f0b0(-1);
}

void HercF11::sub_4a0ec4(float *rate, int *next)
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

void HercF11::anim_4a1144()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk504;
   sub_49f0b0(s);
}

void HercF11::anim_4a117c()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk504;
   sub_49f0b0(s);
}

void HercF11::anim_4a11b4()
{
   int s = -1;
   float f;
   sub_49f8b4(&f, &s);
   av()->timeScale = f * unk504;
   sub_49f0b0(s);
}
