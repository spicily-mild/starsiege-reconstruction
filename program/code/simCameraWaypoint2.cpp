// Reconstruction (partial file, Starsiege-only): retail 1.000 0x49045c-0x490904, the PosCode position coder (ctor 0x490884, 0x49045c, 0x490564,
// 0x49061c, 0x4908ac). File bounds: 0x490378-0x49045c is the Vector<CamSegment> triple of SimCameraSpline (not here); the end is the helper set
// helperSet_490904.cpp (0x490904, swapped). The members belong to PosCode (posCode_p.h, GUESS 0.2), not to the camera classes: callers are
// Vehicle/Projectile/ESBeam. The three ints at +0/+4/+8 are read through an int cast of the Point3F lastSent (posCode_p.h declares floats;
// HEADER REQUEST: lastSent as int zoneX, zoneY, z).
// STATE 2026-12-01 (camerawaypoi), funcdiff.py similarity: ctor 51.4%, terrainHeight 49.1%, sub_49045c 57.1%, sub_490564 100.0% (exact bytes, 182 B),
// sub_49061c 73.8%. sub_490564 swapped 140th as simCameraWaypoint2_p1.cpp (cut from here). See recon/notes/reports/camerawaypoi_2026-12-01.md. Constants 24576.0f, 64.0f, 1/64, 24576.0f at 0x49055c/0x490560/0x49087c/0x490880.
#include "simCameraWaypoint2_p.h"

// the three ints at PosCode +0..+8 (retail 0x49045c copies a local triple into them member by member and compares with an inline ==):
// GUESS 0.3 that the 1999 source had a small int triple type there (posCode_p.h declares lastSent as a Point3F; HEADER REQUEST)
inline bool sameInt(int a, int b) { return a == b; }

struct Int3
{
   int x, y, z;
   bool operator==(const Int3 &o) const { return sameInt(x, o.x) && sameInt(y, o.y) && sameInt(z, o.z); }
};

PosCode::PosCode()   // 0x490884
{
   Point3F *d = &decoded;
   terrain = 0;
   Int3 *l = (Int3 *)this;
   l->x = 0;
   l->y = 0;
   l->z = 0;
   d->x = 0;
   d->y = 0;
   d->z = 0;
}

// 0x4908ac (GUESS name 0.3): terrain height at pos (0 without terrain or surface)
// stand-in for the missing PosCode member (HEADER REQUEST: float PosCode::terrainHeight(const Point3F *pos) // 0x4908ac)
struct PosCodeH : PosCode
{
   float terrainHeight(const Point3F *pos);
};

float PosCodeH::terrainHeight(const Point3F *pos)
{
   if (terrain)
   {
      CollisionSurface surf;
      Point2F p;
      p.x = pos->x;
      p.y = pos->y;
      if (((SimTerrain *)terrain)->getSurfaceInfo(Point2F(p), &surf))
         return surf.position.z;
   }
   return 0.0f;
}

// 0x49045c (GUESS name 0.3): quantises pos into the three ints (x, y: (v + 24576) * 64; z: (z - ground) * 64 + 0x8000);
// moved: any of them changed; zoneChanged: bits 12-13 of x or y changed
void PosCode::sub_49045c(Point3F *pos, char *moved, char *zoneChanged)
{
   Int3 q;
   Int3 *last = (Int3 *)this;
   *zoneChanged = 0;
   q.x = (int)((pos->x + 24576.0f) * 64.0f);
   q.y = (int)((pos->y + 24576.0f) * 64.0f);
   q.z = (int)((pos->z - ((PosCodeH *)this)->terrainHeight(pos)) * 64.0f) + 0x8000;
   bool same = *last == q;
   if (same)
      *moved = 0;
   else
   {
      *moved = 1;
      if ((q.x & 0x3000) != (last->x & 0x3000))
         *zoneChanged = 1;
      else if ((q.y & 0x3000) != (last->y & 0x3000))
         *zoneChanged = 1;
   }
   *last = q;
}

// 0x490564 (GUESS name 0.3): writes x, y (22 bits when full, else the low 14) and z (sign flag + 16 bits, or the escape 0x1ffff + 32 bits)
void PosCode::sub_490564(BitStream *stream, bool full)
{
   int *last = (int *)this;
   if (stream->writeFlag(full))
   {
      stream->writeInt(last[0], 0x16);
      stream->writeInt(last[1], 0x16);
   }
   else
   {
      stream->writeInt(last[0], 0xe);
      stream->writeInt(last[1], 0xe);
   }
   int bits;
   if (!(last[2] < 0x10000 && -last[2] < 0x8000))
   {
      stream->writeInt(0x1ffff, 0x11);
      bits = 0x20;
   }
   else
      bits = 0x10;
   if (stream->writeFlag(last[2] < 0))
      stream->writeInt(-last[2], bits);
   else
      stream->writeInt(last[2], bits);
}

// 0x49061c (GUESS name 0.3): reads what 0x490564 wrote; the low 14 bits are merged into the last full value (the zone bits corrected by
// the carry), decoded = (v * 0.015625 - 24576, ..., ground + (z - 0x8000) * 0.015625)
void PosCode::sub_49061c(BitStream *stream)
{
   if (stream->readFlag())
   {
      ((Int3 *)this)->x = stream->readInt(0x16);
      decoded.x = (float)((Int3 *)this)->x * 0.015625f - 24576.0f;
      ((Int3 *)this)->y = stream->readInt(0x16);
      decoded.y = (float)((Int3 *)this)->y * 0.015625f - 24576.0f;
   }
   else
   {
      int v, w;
      v = stream->readInt(0xe);
      if ((v & 0x3000) != (((Int3 *)this)->x & 0x3000))
      {
         if ((v & 0xfff) < (((Int3 *)this)->x & 0xfff))
            ((Int3 *)this)->x = ((((Int3 *)this)->x >> 12) + 1) << 12;
         else
            ((Int3 *)this)->x = ((((Int3 *)this)->x >> 12) - 1) << 12;
      }
      ((Int3 *)this)->x = (((Int3 *)this)->x & 0xffffc000) | v;
      decoded.x = (float)((Int3 *)this)->x * 0.015625f - 24576.0f;
      w = stream->readInt(0xe);
      if ((w & 0x3000) != (((Int3 *)this)->y & 0x3000))
      {
         if ((w & 0xfff) < (((Int3 *)this)->y & 0xfff))
            ((Int3 *)this)->y = ((((Int3 *)this)->y >> 12) + 1) << 12;
         else
            ((Int3 *)this)->y = ((((Int3 *)this)->y >> 12) - 1) << 12;
      }
      ((Int3 *)this)->y = (((Int3 *)this)->y & 0xffffc000) | w;
      decoded.y = (float)((Int3 *)this)->y * 0.015625f - 24576.0f;
   }
   if (stream->readFlag())
      ((Int3 *)this)->z = -stream->readInt(0x10);
   else
      ((Int3 *)this)->z = stream->readInt(0x10);
   if (((Int3 *)this)->z == 0xffff0001)
   {
      if (stream->readFlag())
         ((Int3 *)this)->z = -stream->readInt(0x20);
      else
         ((Int3 *)this)->z = stream->readInt(0x20);
   }
   decoded.z = ((PosCodeH *)this)->terrainHeight(&decoded) + (float)(((Int3 *)this)->z - 0x8000) * 0.015625f;
}
