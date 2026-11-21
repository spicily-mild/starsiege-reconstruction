// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a4a58, 0x4a4a58, 0x4a4b14, 0x4a4bd4). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "herc_p.h"
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a4a58-t the registration object of the class: Persistent::TaggedClass<Herc> at retail 0x6c7c78 (tag 'HERC', 0x101); its static initialiser
// and destructor, the type descriptor and the template functions create, dump and initFields are the end block 0x4a4c4c-0x4a4d48
Persistent::TaggedClass<Herc> Herc::t(FOURCC('H','E','R','C'), 0x101);

// 0x4a4a58 (retail name Herc::processArguments; Tank twin 0x436c48): one argument, the base tag (the vehicle id)
bool Herc::processArguments(int argc, const char **argv)
{
   if (argc != 1)
   {
      Console->printf("Herc: one argment required (base tag)");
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

// 0x4a4b14 (vtable slot 75, retail name Herc::writeRecordedControls; Tank twin 0x436d04): the heading, the angular velocity, +0x4f4 and the
// two aim values
void Herc::writeRecordedControls()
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
      float d = aimVec.z;
      s->write(4, &d);
   }
}

// 0x4a4bd4 (vtable slot 76, retail name Herc::readRecordedControls; Tank twin 0x436dc4): reads the five floats back and marks the controls as read
void Herc::readRecordedControls(StreamIO *s)
{
   s->read(&rec3c);
   s->read(&rec40);
   s->read(&rec60);
   s->read(&rec64);
   s->read(&rec68);
   flagBf1 = true;
}
