// Reconstruction (partial file 4b; retail 1.000 0x442618-0x442998: processArguments, recorded controls, the end block). A GUESSED file split (bounds evidence: the Tank twin
// has the same tail layout, A sim/events, B eye/camera/shape nodes, C net and persist): file C of Flyer is taken to start at 0x43f948 or earlier (net
// functions packUpdate 0x4409dc, unpackUpdate 0x440d30, packets 0x44181c-0x441d04) and ends with the TaggedClass<Flyer> block at 0x44289c-0x44297c, after
// which 0x442998 is another class (Turret's Persistent::Base_vfunc_5 at 0x442abc follows). Names are GUESSES (see flyer_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "flyer_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x44289c.. the registration object Persistent::TaggedClass<Flyer> at retail 0x6b966c (tag 'FLYR' = 0x52594c46, 0x112)
Persistent::TaggedClass<Flyer> Flyer::t(FOURCC('F','L','Y','R'), 0x112);

// the id tables setVehicleType passes to Damage::hasPart/getPart (retail 0x6b9704 and 0x6b9714; values read from the retail data; GUESS names)
static const int podPartIds[4] = { 0x2a, 0x2c, 0x2b, 0x2d };
static const int bodyPartIds[4] = { 0x2e, 0x30, 0x2f, 0x31 };


// 0x442618 (retail name Flyer::processArguments)
bool Flyer::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      CMDConsole::getLocked()->printf("Flyer: one argment required (base tag)");
      return false;
   }
   VehicleDef *d = findDef(atoi(argv[0]));
   WeaponList wl;
   wl.count = d->numBytes;
   unsigned char *dst = wl.ids;
   unsigned char *src = d->bytes;
   int i;
   for (i = 0; i < wl.count; i++, dst++, src++)
      *dst = *src;
   weapons->setSelection(&wl);
   short *sdst;
   short *ssrc;
   for (i = 0, sdst = slotCopy, ssrc = d->slots; i < d->slotList.getCount(); i++, sdst++, ssrc++)
      *sdst = *ssrc;
   setVehicleType(atoi(argv[0]));
   return true;
}

// 0x4426d4 (slot 75): the heading euler, the angular velocity and the aim x, y
void Flyer::writeRecordedControls()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char one = 1;
      s->write(1, &one);
      EulerF e;
      e.set(xform);
      float a = e.x;
      s->write(4, &a);
      float b = e.y;
      s->write(4, &b);
      float c = e.z;
      s->write(4, &c);
      float d = aVelocity.x;
      s->write(4, &d);
      float f = aVelocity.y;
      s->write(4, &f);
      float g = aVelocity.z;
      s->write(4, &g);
      float h = aimVec.x;
      s->write(4, &h);
      float k = aimVec.y;
      s->write(4, &k);
   }
}

// 0x4427e8 (slot 76): six floats
void Flyer::readRecordedControls(StreamIO *s)
{
   s->read(&rec.f40);
   s->read(&rec.f44);
   s->read(&rec.f48);
   s->read(&rec.f4c);
   s->read(&rec.f50);
   s->read(&rec.f54);
   s->read(&recB70);
   s->read(&recB74);
   flagC41 = 1;
}
