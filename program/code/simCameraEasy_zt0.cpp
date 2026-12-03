// Draft, NOT exact (80.4% port_file-style similarity by try_func, 2 rounds): SimCameraEasy::tickMode0 0x4098cc (GUESS name 0.3), free flight from the axes. Retail frame is 0x100, here 0xa0..0xac (about 0x54 B of temporaries lacking: retail keeps the sincos pairs of the third rotation in extra locals), the bool tiny/live temps sit in dl/eax. Mapping from retail: preRotateY(dt*spd4), preRotateX(dt*spd3), postRotateZ(dt*spd5) on a TMat3F whose p was zeroed, vel = spd*tmat, p += dt*spd*tmat; getFloatVariable("EasyCameraSpeed", 100.0f)*0.2777778; "alt" (default 1.0) keeps the camera above the terrain.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "playerPacketStream_p.h"
#include "simTerrain.h"
#include "console.h"
#include <m_trig.h>
#include <m_mul.h>

extern float gEasyGain0;
extern float gEasyGain1;
extern float gEasyUnk;

void SimCameraEasy::tickMode0(float dt)
{
   bool tiny = dt * dt < 1e-12f;
   if (tiny)
      return;
   bool live = pm && pm->isRecording();
   if ((!live && !playback) || recordOnly)
      updateSpeeds();
   gain0 = CMDConsole::getLocked()->getFloatVariable("EasyCameraSpeed", gEasyGain0);
   gain0 = 0.2777778f * gain0;
   gain1 = gEasyGain1;
   if (toggle)
   {
      gain0 = gEasyUnk * gain0;
      gain1 = gEasyUnk * gain1;
   }
   Point3F oldp = tmat.p;
   tmat.p.set(0, 0, 0);
   tmat.preRotateY(dt * spd4);
   tmat.preRotateX(dt * spd3);
   tmat.postRotateZ(dt * spd5);
   m_mul(*(Point3F *)&spd0, tmat, &vel);
   Point3F step;
   step.x = dt * spd0;
   step.y = dt * spd1;
   step.z = dt * spd2;
   Point3F d;
   m_mul(step, tmat, &d);
   tmat.p = oldp;
   tmat.p.x = d.x + tmat.p.x;
   tmat.p.y = d.y + tmat.p.y;
   tmat.p.z = d.z + tmat.p.z;
   float h = 0;
   bool found = false;
   SimTerrain *terr = dynamic_cast<SimTerrain *>(manager->findObject(8));
   if (terr)
   {
      Point2F p2;
      p2.x = tmat.p.x;
      p2.y = tmat.p.y;
      CollisionSurface surf;
      if (terr->getSurfaceInfo(p2, &surf))
      {
         h = surf.position.z;
         found = true;
      }
   }
   float alt = CMDConsole::getLocked()->getFloatVariable("alt", 1.0f);
   if (tmat.p.z - h < alt && found)
      tmat.p.z = alt + h;
}
