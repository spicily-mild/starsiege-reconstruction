// Reconstruction (retail 1.000), Starsiege-only: retail 0x4bd928-0x4bdadc. Bounds and evidence: the brief named this range after
// Persistent::TaggedClass<ESPalette>, but that class ends in esPalette.cpp (0x4bd8f8 initFields, deleting dtor to 0x4bd924). This range
// is one function, 0x4bd928 (436 B, float code, calls nothing), plus its 24 B of literals 0x4bdac4-0x4bdadc (float 1e-12, double 0.1,
// floats 0, 1, 0.5); fearGuiIRCActiveTextEdit.cpp starts at 0x4bdadc. It is the update method of the detail controllers
// (sceneryDetailCtl/vehicleDetailCtl/fxDetailCtl of esMain_bp1.cpp, names GUESSES 0.2). Class name DetailCtl is kept from there so the
// callers' mangled name matches. Not a TaggedClass member.
#include "taggedClassESPalette_p.h"

void DetailCtl::update(float t, float k, float s)
{
   float x = lastValue;
   float y = value;
   float d = x - y;
   float lim, v, u, mid;
   bool moved = d * d < 1e-12f;
   if (!moved || lastTime + 0.1 <= t)
   {
      lastValue = value;
      lastTime = t;
      DetailEntry *e = entries;
      for (int i = 0; i < count; i++, e++)
      {
         e->offset = e->rate * k * s + e->offset;
         lim = e->maxStep * s;
         if (e->offset > lim)
            e->offset = lim;
         else if (e->offset < 0.0f)
            e->offset = 0.0f;
         v = value + e->offset;
         if (v > 1.0f)
            v = 1.0f;
         if (e->lo < 0.0f)
         {
            if (v >= e->hi)
               *(char *)e->out = 1;
            else
               *(char *)e->out = 0;
         }
         else if (v < e->lo)
            *e->out = e->outLo;
         else if (v > e->hi)
            *e->out = e->outHi;
         else
         {
            mid = (e->lo + e->hi) * 0.5f;
            if (v > mid)
            {
               u = (v - mid) / (e->hi - mid);
               *e->out = u * e->outHi + (1.0f - u) * e->outMid;
            }
            else
            {
               u = (v - e->lo) / (mid - e->lo);
               *e->out = u * e->outMid + (1.0f - u) * e->outLo;
            }
         }
      }
   }
}
