// Private header of the "input axis" file, retail 1.000 0x4839e4-0x484464 (taggedclasse, 2026-11-27). Reconstruction; all names are GUESSES.
// Sources first: scripts/sources.py Axis showed simCameraOrbit.h CamAxis (0x78 B, from the camera's constructor copy) and the three vehicle
// pads "Axis". This header is the same class with the member types the code of 0x483a8c-0x484428 shows (floats where simCameraOrbit.h has
// ints), under the same name CamAxis so mangled names agree with the swapped camera parts. Nothing else includes it.
// Layout (retail 0x4839fc constructor and the 0x483e08-0x484010 state machine): mode +0 (1 idle, 2 to target, 4 to zero, 8 braking); active +4
// (points at rec1 +8, rec2 +0x18 or rec3 +0x28); three AxisRec (flags, three floats); target +0x38, limit +0x3c, velocity +0x40, value +0x44,
// scale +0x48, Timer +0x4c, count +0x64, hold flag +0x68, hold time +0x6c, saved value +0x70, byte +0x74.
#ifndef TAGGEDCLASS_ESDESTROYEVENT_P_H
#define TAGGEDCLASS_ESDESTROYEVENT_P_H
#include <timer.h>

struct AxisRec
{
   unsigned int flags;   // bit 16 enabled, 17/18/19: the floats a/b/c are nonzero (GUESS)
   float a, b, c;
   AxisRec() { flags = 0; clear(); }
   void clear() { flags = 0; a = 0; b = 0; c = 0; }
   void setBit(unsigned int mask, bool on) { flags = (on ? mask : 0) | (flags & ~mask); }
   int isOn() { return (flags & 0x10000) != 0; }   // (int result: retail 0x483efc converts it with setne/and 1/test)
   unsigned int isEnabled() { return (flags & 0x10000) != 0; }   // bit tests as inline bool functions (retail: setne/and 1/test)
   unsigned int hasA() { return (flags & 0x20000) != 0; }
   unsigned int hasB() { return (flags & 0x40000) != 0; }
   unsigned int hasC() { return (flags & 0x80000) != 0; }
   void setEnabled(bool on) { setBit(0x10000, on); }
};
struct CamAxis
{
   int       mode;            // +0
   AxisRec  *active;          // +4
   AxisRec   rec1;            // +8
   AxisRec   rec2;            // +0x18
   AxisRec   rec3;            // +0x28
   float     target;          // +0x38
   float     limit;           // +0x3c
   float     velocity;        // +0x40
   float     value;           // +0x44
   float     scale;           // +0x48
   Timer     timer;           // +0x4c
   int       count;           // +0x64
   char      hold;            // +0x68
   float     holdTime;        // +0x6c
   float     saved;           // +0x70
   char      c74;             // +0x74
   CamAxis();                                          // 0x4839fc
   void clear();                                       // 0x4839e4
   float get();                                        // 0x4839ec (refresh 0x484010, then the value)
   void sub_483a8c(bool b, float x, float y);          // 0x483a8c
   void sub_483b04(bool b, float x, float y, float z); // 0x483b04
   void sub_483c9c(bool b, float x, float y, float z); // 0x483c9c
   void sub_483bd0(bool b, float x, float y, float z); // 0x483bd0
   void sub_483e08(bool b, float v);                   // 0x483e08
   void sub_483efc(float v);                           // 0x483efc
   void sub_483fa4(float v);                           // 0x483fa4
   void refresh();                                     // 0x484010
   void sub_484428();                                  // 0x484428
   void sub_4843b0(float a, float b);                  // 0x4843b0
   void sub_4843e0(float a, float b);                  // 0x4843e0
};
extern void axisSet(CamAxis *axis, int device, float value);   // 0x483d68
#endif
