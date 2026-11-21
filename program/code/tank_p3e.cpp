// Reconstruction (partial file of the tail of the third Tank file, Starsiege-only; retail 1.000 0x436c48-0x436f40: processArguments, the recorded controls, and the end block of the file). A contiguous run of the functions of
// tank_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "tank_p.h"
#include "bitstream.h"
#include "streamio.h"
#include "console.h"
#include <lzhstrm.h>
#include <stdlib.h>

// the registration object of the class: Persistent::TaggedClass<Tank> at retail 0x6b9324 (tag 'TANK', 0x10b); its static initialiser and destructor,
// the type descriptor and the template functions create, dump and initFields are the end block 0x436e3c-0x436f40
Persistent::TaggedClass<Tank> Tank::t(FOURCC('T','A','N','K'), 0x10b);

// 0x436c48 (retail name Tank::processArguments): one argument, the base tag (the vehicle id)
bool Tank::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      CMDConsole::getLocked()->printf("Tank: one argment required (base tag)");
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
   for (i = 0, sdst = slotCopy, ssrc = d->slots; i < d->numSlots; i++, sdst++, ssrc++)
      *sdst = *ssrc;
   setVehicleType(atoi(argv[0]));
   return true;
}

// 0x436d04 (vtable slot 75, retail name Tank::writeRecordedControls): the heading, the angular velocity, +0x4f4, the aim x and the turn angle
void Tank::writeRecordedControls()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char one = 1;
      s->write(1, &one);
      float heading = tmatHeading(&xform);
      s->write(4, &heading);
      float a = aVelocity.z;
      s->write(4, &a);
      float b = unk4f4;
      s->write(4, &b);
      float c = aimVec.x;
      s->write(4, &c);
      float d = unkC88;
      s->write(4, &d);
   }
}

// 0x436dc4 (vtable slot 76, retail name Tank::readRecordedControls): reads the five floats back and marks the controls as read
void Tank::readRecordedControls(StreamIO *s)
{
   s->read(&rec.heading);
   s->read(&rec.b3c);
   s->read(&rec.b5c);
   s->read(&rec.b60);
   s->read(&rec.b64);
   flagBed = true;
}
