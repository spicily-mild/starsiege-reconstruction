// Reconstruction (Starsiege-only; partial file p2 of the SimCameraEasy source, retail 1.000 0x409430-0x4095a8: updateSpeeds, onAdd, setTarget; no literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient (W-049: was a stand-in in simCameraOrbit.h)

static inline float axisOut(CamAxis *a) { return a->get() * a->scale; }   // inline in the 1999 source (GUESS)

// 0x409430 (GUESS name 0.3): the six axis values (times their gains) become the speeds (the orbit's updateAxes does three of these)
void SimCameraEasy::updateSpeeds()
{
   spd0 = axisOut(&ax0) * gain0;
   spd1 = axisOut(&ax1) * gain0;
   spd2 = axisOut(&ax2) * gain0;
   spd3 = axisOut(&ax3);
   spd4 = axisOut(&ax4);
   spd5 = axisOut(&ax5) * gain1;
}

// 0x4094d4 (slot 13)
bool SimCameraEasy::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(0x17);
   lastTime = manager->getCurrentTime();
   timer.reset();
   pm = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (pm)
      playback = pm->isPlayback();
   return true;
}

// 0x409554 (GUESS name 0.3): takes the transform of an object (query 0x401) and restarts the clock
void SimCameraEasy::setTarget(SimObject *t)
{
   if (t)
   {
      SimObjectTransformQuery q;
      if (t->processQuery(&q))
         tmat = q.tmat;
   }
   lastTime = manager->getCurrentTime();
   timer.reset();
}
