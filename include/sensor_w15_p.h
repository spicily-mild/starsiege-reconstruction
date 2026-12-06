// Reconstruction (retail 1.000), Starsiege-only; private header of sensor_w15*.cpp (nothing else includes it). Not a 1999 header.
// Retail 0x54ca0c-0x54dfc4 holds two units of one 1999 file family (each opens with a swapped helper set, 0x54c918 and 0x54d354):
//   unit A 0x54ca0c-0x54d354: the "energy registry" ShieldEffectList (recon/include/shieldEffectList_p.h names it, 8 B as far as Vehicle shows;
//     the constructor 0x54ca0c shows the real size 0x3c) + two object tables (0x74b830, 0x74b840) with their static init/exit;
//   unit B 0x54d448-0x54dfc4: a contact sort comparator, Sensor (sensor.h, constructor 0x54d550, 0x44 B), a hit-chance test 0x54d6d0,
//     Sensor::sub_54d938 (contact scan), the sensor table 0x74bc4c and the Random 0x74b850 (seed 0x8377).
// This header repeats sensor.h and shieldEffectList_p.h with the members those headers lack (a TU that includes it must not include them:
// requests list the additions). Member names beyond those headers are GUESSES (0.1-0.2); layouts are from the retail code of this range.
#ifndef _SENSOR_W15_P_H_
#define _SENSOR_W15_P_H_
#include <bitset.h>
#include <m_point.h>
#include <tvector.h>
#include <timer.h>
#include <m_random.h>

class Vehicle;
class BitStream;
namespace Net { class GhostManager; }

// the object a registry/sensor points at (Vehicle-like: +0xb4 and +0xb8 are floats the energy sums read; GUESS)
struct EnergyHost { int id; char pad04[0xb0]; float f_b4; float f_b8; };   // 0xc4 B; id +0 (0x54d06c compares it), +0x24 and +0xb0 set by the creator 0x54d0e0
// an entry of the table at 0x74b830 (first int = id; +0x18 and +0x1c floats, +0x20 byte; GUESS)
struct EnergySource { int id; char pad04[0x14]; float f18; float f1c; char off20; };
// the object a Sensor points at (retail +0xb4 float, then two 0x30 B mode records at +0xb8, indexed by Sensor::on; 0x54d6d0 and 0x54d938 read them;
// layout from those functions, member names GUESSES 0.1)
struct SensorMode { float base; float range; float w[10]; };   // +0xb8, +0xbc, +0xc0..+0xe4
struct SensorHost { int id; char pad04[0xb0]; float f_b4; SensorMode modes[2]; };
// the reply of query 0x493 (staticShape_p.h Query493 with the fields typed as the sensor reads them)
struct SensorQuery { int type; unsigned mask; char id; char pad9[3]; float sig; float g10; float g14; unsigned flags; };   // +0x18 flags
// one registered consumer: max amount (0 = unlimited), rate per second, the current-amount cell, the flag cell (+0xc), 16 B
struct EnergyUse { float max; float rate; float *current; bool *flag; };

class ShieldEffectList
{
public:
   EnergyHost    *ref;            // +0
   float          level;          // +4 (0..1)
   char           active;         // +8
   DeltaTimer     timer;          // +0xc (16 B)
   EnergyHost    *src1c;          // +0x1c
   EnergySource  *src;            // +0x20
   float          ratio;          // +0x24
   Vector<EnergyUse> uses;        // +0x28 (growth 5, array at +0x34)
   char           f38;            // +0x38
   char           pad39[3];

   ShieldEffectList();                                               // 0x54ca0c
   float sub_54ca58();                                               // 0x54ca58
   void sub_54cabc(float f);                                         // 0x54cabc
   char sub_54cb00();                                                // 0x54cb00
   float sub_54cb44();                                               // 0x54cb44
   void sub_54cb74(int a);                                           // 0x54cb74
   bool sub_54cbf0(float dt);                                        // 0x54cbf0 (timerStep of the herc/tank/flyer files; GUESS)
   void add(float *key, bool *flag, float value, float resource);    // 0x54ce24
   void remove(float *key);                                          // 0x54cea4
   void sub_54cf3c(Net::GhostManager *gm, DWORD mask, BitStream *stream);
   void sub_54cf98(Net::GhostManager *gm, BitStream *stream, bool initial);
   void sub_54d06c(int a, int b);                                    // 0x54d06c
};

class Sensor
{
public:
   struct Blip { float x, y, z; float dist; BitSet32 type; int id; unsigned char team; char pad19[0x1c - 0x19]; float score; };
   SensorHost *ref;               // +0 (0x54de0c / 0x54de90 read +0xb4)
   int        on;                 // +4
   float      sensorRange;        // +8
   float      f0c;                // +0xc
   DeltaTimer timer;              // +0x10
   char       flag20;             // +0x20
   Vector<Blip> contacts;         // +0x24 per sensor.h (the retail constructor builds it at param_1[9]; 0x54d5bc clears its count)
   char       queryCopy;          // +0x34
   char       pad35[3];
   int        pad38;
   EnergySource *src3c;           // +0x3c
   float      count40;            // +0x40 (float: retail multiplies by it with fmul m32)
   void sub_54de90();             // 0x54de90
   bool sub_54d6d0(SensorQuery *q, Point3F *delta, float dist);   // 0x54d6d0 (GUESS 0.2: does the sensor pick the contact up)
};
#endif
