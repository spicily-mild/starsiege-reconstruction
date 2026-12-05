// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x444100 inspectRead (600 B), 0x444358 inspectWrite (480 B), 0x444538 packUpdate (748 B), slots 11, 12 and 25). Names are GUESSES (turret_w7_p.h).
// The inspector rows (retail 1.000, tag ids 0x61abc.., decimal 400060..): a string row (the definition string, 80 chars), then nine RealF rows
// (Inspect type 4 = RealF; the Turret fields +0xff8, +0x1028, +0x1024, +0xffc, +0x1000, +0xf84, +0xf88, +0xf8c, +0xf94 hold floats; the persist code
// read/write moves them as raw dwords) and the weapon array's own rows, then an action button. Model: Herc/Tank inspect code (herc_p1c.cpp).
#include "turret_w7_p.h"
#include "inspect.h"
#include <string.h>
#include "bitstream.h"
#include "streamio.h"

// 0x444100
void Turret::inspectRead(Inspect *insp)
{
   StaticShape::inspectRead(insp);
   sub_4431b0();
   insp->readDivider();
   char name[84];
   insp->read(400060, name);
   insp->read(400062, fld_ff8);
   insp->read(400063, fld_1028);
   insp->read(400064, fld_1024);
   insp->read(400065, fld_ffc);
   insp->read(400066, fld_1000);
   insp->read(400071, fld_f84);
   insp->read(400072, fld_f88);
   insp->read(400073, shotWindow);
   insp->read(400074, fld_f94);
   weapons->inspectRead(insp);
   for (int i = 0; i < def->mountCount; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0)
         slots[i].id = w->data->id;
      else
         slots[i].id = 0;
   }
   if (stricmp(name, defString))
   {
      defString = strnew(name);
      sub_4461e0(name);
   }
   setMaskBits(0x3d00080);
   timers[0].set(fld_f84, true, 0);
   timers[1].set(fld_f88, true, 0);
   timers[2].set(shotWindow, true, 0);
   timers[4].set(fld_f94, false, 0);
}

// 0x444358
void Turret::inspectWrite(Inspect *insp)
{
   StaticShape::inspectWrite(insp);
   insp->writeDivider();
   insp->write(400060, (Inspect::IString)defString);
   insp->write(400062, (RealF)fld_ff8);
   insp->write(400063, (RealF)fld_1028);
   insp->write(400064, (RealF)fld_1024);
   insp->write(400065, (RealF)fld_ffc);
   insp->write(400066, (RealF)fld_1000);
   insp->write(400071, (RealF)fld_f84);
   insp->write(400072, (RealF)fld_f88);
   insp->write(400073, (RealF)shotWindow);
   insp->write(400074, (RealF)fld_f94);
   weapons->inspectWrite(insp);
   insp->writeActionButton(400081, this, 0);
}

// 0x444538
DWORD Turret::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   stream->writeFlag((mask & 0x2000000) != 0);
   DWORD ret = StaticShape::packUpdate(gm, mask, stream);
   if (stream->writeFlag((mask & 0x80000000) != 0))
   {
      ret |= 0x100000;
      ret |= 0x1000000;
      ret |= 0x200000;
      ret |= 0x400000;
      ret |= 0x800000;
      mask &= ~0x100000;
      mask &= ~0x1000000;
      mask &= ~0x200000;
      mask &= ~0x400000;
      mask &= ~0x800000;
      ((StreamIO *)stream)->write(4, &defId);
   }
   if (stream->writeFlag((mask & 0x100000) != 0))
      weapons->writeIds(stream);
   if (stream->writeFlag((mask & 0x1000000) != 0))
      weapons->writeAmmo(stream);
   if (stream->writeFlag((mask & 0x200000) != 0))
   {
      stream->writeFlag((firedMask & 1) != 0);
      stream->writeFlag((firedMask & 2) != 0);
      stream->writeFlag((firedMask & 4) != 0);
      stream->writeFlag((firedMask & 8) != 0);
      firedMask = 0;
   }
   if (stream->writeFlag((mask & 0x400000) != 0))
   {
      float f1 = (angA + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      int v1 = (int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f);
      stream->writeInt(v1, 16);
      float f2 = (angB + 3.14159265358979323846) * (1.0L / 6.283185307179586);
      int v2 = (int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f);
      stream->writeInt(v2, 16);
   }
   if (stream->writeFlag((mask & 0x800000) != 0))
   {
      char b = flagFE0;
      stream->writeBits(8, &b);
   }
   return ret;
}
