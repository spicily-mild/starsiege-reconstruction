// Reconstruction (Starsiege-only; the input axis file, retail 1.000 0x4839e4-0x484464; every name is a GUESS, see taggedClassESDestroyEvent_p.h).
// File bounds (taggedclasse, 2026-11-27). The brief named Persistent::TaggedClass<ESDestroyEvent> (0x48398c-0x484464), but 0x48398c-0x4839e4 is the end block of the previous
// file (vehicleRenderImage: initPersistFields forwarder 0x48398c and the two deleting destructors 0x483994/0x4839bc, slot 2 of the TaggedClass vtable 0x6c6948).
// This file starts at 0x4839e4 with the inline helpers of the Axis class (clear, get = refresh + load) and ends at 0x484464, where Navigation's first function begins
// (navigation.cpp, bounds of 2026-11-23: 0x484010-0x484464 "shared helpers"). It is the file that defines CamAxis (the other files, camera/vehicle, hold copies of the helpers).
#include "taggedClassESDestroyEvent_p.h"
#include <math.h>

// 0x6c6954: the one data item of this file (a float 0.002f = 0x3b03126f; GUESS name 0.2: the rate the digital (key) axis moves per unit)
static float keyRate = 0.002f;

void CamAxis::clear() { value = 0; }
float CamAxis::get() { refresh(); return value; }

CamAxis::CamAxis()
{
   mode = 1;
   active = 0;
   c74 = 0;
   velocity = 0;
   value = 0;
   scale = 0;
   timer.reset();
   hold = 0;
   count = 0;
}

inline void enableRec(AxisRec *r, bool on) { r->setEnabled(on); }
void CamAxis::sub_483a8c(bool b, float x, float y)
{
   scale = x;
   limit = y;
   enableRec(&rec3, b);
   enableRec(&rec2, b);
   enableRec(&rec1, b);
}
void CamAxis::sub_483b04(bool b, float x, float y, float z)
{
   rec1.a = x; rec1.b = y; rec1.c = z;
   rec1.setEnabled(b);
   rec1.setBit(0x20000, x != 0);
   rec1.setBit(0x40000, y != 0);
   rec1.setBit(0x80000, z != 0);
}
void CamAxis::sub_483bd0(bool b, float x, float y, float z)
{
   rec3.a = x; rec3.b = y; rec3.c = z;
   rec3.setEnabled(b);
   rec3.setBit(0x20000, x != 0);
   rec3.setBit(0x40000, y != 0);
   rec3.setBit(0x80000, z != 0);
}
void CamAxis::sub_483c9c(bool b, float x, float y, float z)
{
   rec2.a = x; rec2.b = y; rec2.c = z;
   rec2.setEnabled(b);
   rec2.setBit(0x20000, x != 0);
   rec2.setBit(0x40000, y != 0);
   rec2.setBit(0x80000, z != 0);
}

inline bool tiny(float v) { return v * v < 1.0e-12f; }   // GUESS: the same test twice in retail, as a bool
// the clamp of an input value to -1..1 as retail has it (two locals, a pointer to the value that is kept); see 0x483d68
inline float clamp3(float v, float lo, float hi) { return v >= hi ? hi : (v <= lo ? lo : v); }

void axisSet(CamAxis *axis, int device, float value)
{
   if (device & 2) {
      float one = 1.0f;
      const float *p = value < one ? &value : &one;
      float m = -1.0f;
      if (!(*p > m)) p = &m;
      axis->sub_483e08((device & 8) == 0, *p);
   } else if (device & 4) {
      axis->sub_483fa4(value);
   } else {
      float one = 1.0f;
      const float *p = value < one ? &value : &one;
      float m = -1.0f;
      if (!(*p > m)) p = &m;
      axis->sub_483efc(*p);
   }
}

// a symmetric clamp (retail copies both arguments to the stack: an inline function with by-value arguments)
inline float clampAbs(float v, float m) { return v >= m ? m : (-m >= v ? -m : v); }

void CamAxis::sub_483e08(bool b, float v)
{
   if (&rec1 != active) {
      if (active == &rec2) {
         hold = 1;
         saved = value;
      }
      active = &rec1;
      velocity = 0;
   }
   if (tiny(v)) {
      if (b) {
         count--;
         if (count < 0) count = 0;
         if (count != 0) return;
      }
      if (rec1.isEnabled()) {
         if (rec1.hasB()) {
            mode = 4;
            target = 0;
         } else {
            mode = 1;
            velocity = 0;
            value = 0;
            target = 0;
         }
      } else if (mode != 1 && (rec1.hasB())) {
         mode = 8;
      } else {
         mode = 1;
         velocity = 0;
         target = 0;
      }
   } else {
      mode = 2;
      target = v;
      if (b) count++;
   }
}

void CamAxis::sub_483efc(float v)
{
   if (hold) {
      if (fabs(v - saved) <= holdTime) return;
      hold = 0;
   }
   if (&rec2 != active && v * v < 1.0e-12f) return;
   active = &rec2;
   if (tiny(v)) {
      if (rec2.isEnabled() != 0) {
         mode = 4;
         target = 0;
      } else {
         mode = 1;
         velocity = 0;
         target = 0;
      }
   } else {
      mode = 1;
      value = v;
   }
}

void CamAxis::sub_483fa4(float v)
{
   active = &rec3;
   mode = 1;
   velocity = 0;
   value = v * keyRate + value;
   value = clamp3(value, -1.0f, 1.0f);
}

void CamAxis::refresh()
{
   float acc = 0;
   float dt = timer.getElapsed();
   timer.reset();
   if (!active) return;
   float dir;
   if (target == value) dir = 0;
   else dir = target > value ? 1.0f : -1.0f;
   AxisRec *r;
   switch (mode) {
   case 1:
      return;
   case 2:
      r = active;
      if (r->hasA()) {
         if (dir * velocity < 0) acc = (r->a + r->b) * dir;
         else acc = dir * r->a;
      } else if (r->hasC()) {
         velocity = dir * r->c;
      } else {
         velocity = 0;
         value = target;
         mode = 1;
      }
      break;
   case 4:
      r = active;
      if (r->hasB()) {
         if (dir * velocity < 0) acc = (r->a + r->b) * dir;
         else acc = dir * r->b;
      } else if (r->hasC()) {
         velocity = dir * r->c;
      } else {
         velocity = 0;
         value = 0;
         mode = 1;
      }
      break;
   case 8:
      acc = -velocity / dt;
      acc = clampAbs(acc, active->b);
      break;
   default:
      return;
   }
   if (acc != 0) {
      float step = velocity * dt + 0.5f * acc * dt * dt;
      if ((mode == 2 || mode == 4) && fabs(value - target) < fabs(step)) {
         mode = 1;
         value = target;
      } else value = step + value;
      if (mode == 8 && fabs(velocity) < fabs(acc * dt)) {
         mode = 1;
         velocity = 0;
         count = 0;
      } else velocity = acc * dt + velocity;
      velocity = clampAbs(velocity, limit);
   } else if (velocity != 0) {
      velocity = clampAbs(velocity, limit);
      value = velocity * dt + value;
   }
   if (value >= 1.0f || value <= -1.0f) {
      mode = 1;
      velocity = 0;
   }
   value = clamp3(value, -1.0f, 1.0f);
}

void CamAxis::sub_4843b0(float b, float a)
{
   mode = 1;
   hold = 1;
   saved = value;
   holdTime = a;
   velocity = 0;
   value = b;
   target = b;
}

void CamAxis::sub_4843e0(float b, float a)
{
   if (b == value) {
      sub_4843b0(b, 0.25f);
   } else {
      active = &rec1;
      mode = 2;
      target = b;
      hold = 1;
      saved = value;
      holdTime = a;
   }
}

void CamAxis::sub_484428()
{
   if (&rec1 == active) count = 0;
   mode = 1;
   hold = 1;
   saved = value;
   holdTime = 0.25f;
   velocity = 0;
   value = 0;
   target = 0;
   timer.reset();
}
