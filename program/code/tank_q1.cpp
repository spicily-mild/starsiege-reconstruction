// Reconstruction (Starsiege-only; 152nd run, agent we_tank). Partial file: Tank::sub_435110 (0x435110, 872 B), the tread animation step
// of the third Tank file (file C, see tank_p3.cpp), the function the 0x435478 start-up (sequences) feeds. All names are GUESSES (tank_p.h).
// Evidence: retail 0x435110: AdvanceTime of the flashlight thread (+0xc78), then, when the tread sequences exist (+0xc55), the speeds
// s = unk9b4 * def->0x18c and t = unk500 * def->0x190; with +0xc54 clear the three threads get timescale -s+t, s+t, t; otherwise the
// sequence of each tread thread is switched among the forward/reverse/stand sequences (+0xc64..+0xc74) by the sign of the speeds.
#include "tank_p.h"
#include <ts_shape.h>

// The two definition floats this function reads (+0x18c, +0x190: the tread speed scales, GUESS names 0.2). tank_p.h has them inside
// slotsTail[10]; HEADER REQUEST (in the report): name them as floats in VehicleDef (tank_p.h) instead of this overlay.
struct TankDefTreadView { char pad[0x18c]; float scaleA, scaleB; };

void Tank::sub_435110()
{
   if (unkC78)
      unkC78->AdvanceTime(stepDelta);
   if (treads.haveAny)
   {
      float a = unk9b4 * ((TankDefTreadView *)def)->scaleA;
      float b = unk500 * ((TankDefTreadView *)def)->scaleB;
      if (!treads.haveBoth)
      {
         if (treads.left)
         {
            treads.left->setTimeScale(-a + b);
            treads.left->AdvanceTime(stepDelta);
         }
         if (treads.right)
         {
            treads.right->setTimeScale(a + b);
            treads.right->AdvanceTime(stepDelta);
         }
         if (treads.rear)
         {
            treads.rear->setTimeScale(b);
            treads.rear->AdvanceTime(stepDelta);
         }
      }
      else
      {
         const TS::Shape &sh = obj594->getShape();
         if (a == 0.0f)
         {
            if (b == 0.0f)
            {
               if (treads.left->getSequence().getIndex(sh) != treads.seqStand)
                  treads.left->SetSequence(treads.seqStand, 0.0f, true);
               if (treads.right->getSequence().getIndex(sh) != treads.seqStand)
                  treads.right->SetSequence(treads.seqStand, 0.0f, true);
            }
            else if (b > 0.0f)
            {
               if (treads.left->getSequence().getIndex(sh) != treads.seqLeft)
                  treads.left->SetSequence(treads.seqLeft, 0.0f, true);
               if (treads.right->getSequence().getIndex(sh) != treads.seqRight)
                  treads.right->SetSequence(treads.seqRight, 0.0f, true);
            }
            else
            {
               if (treads.left->getSequence().getIndex(sh) != treads.seqLeftRev)
                  treads.left->SetSequence(treads.seqLeftRev, 0.0f, true);
               if (treads.right->getSequence().getIndex(sh) != treads.seqRightRev)
                  treads.right->SetSequence(treads.seqRightRev, 0.0f, true);
            }
         }
         else
         {
            float l = -a + b;
            if (l > 0.0f)
            {
               if (treads.left->getSequence().getIndex(sh) != treads.seqLeft)
                  treads.left->SetSequence(treads.seqLeft, 0.0f, true);
            }
            else
            {
               if (treads.left->getSequence().getIndex(sh) != treads.seqLeftRev)
                  treads.left->SetSequence(treads.seqLeftRev, 0.0f, true);
            }
            float r = a + b;
            if (r > 0.0f)
            {
               if (treads.right->getSequence().getIndex(sh) != treads.seqRight)
                  treads.right->SetSequence(treads.seqRight, 0.0f, true);
            }
            else
            {
               if (treads.right->getSequence().getIndex(sh) != treads.seqRightRev)
                  treads.right->SetSequence(treads.seqRightRev, 0.0f, true);
            }
         }
         treads.left->setTimeScale(-a + b);
         treads.left->AdvanceTime(stepDelta);
         treads.right->setTimeScale(a + b);
         treads.right->AdvanceTime(stepDelta);
      }
   }
}
