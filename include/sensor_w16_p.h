// Reconstruction (retail 1.000), Starsiege-only; private header of sensor_w16*.cpp (nothing else includes it). Not a 1999 header.
// Copy of the Sensor part of sensor_w15_p.h (sensorw15; which a TU must not include together with this) plus what 0x54d938 needs:
// f38 as a float, sub_54d938/sub_54d884 declarations, SensorHit (a view of the hit SimObject/Vehicle at the offsets retail reads;
// SimObject keeps flags/id/type protected). Names GUESSES (0.1-0.2); layouts from retail 0x54d938.
#ifndef _SENSOR_W16_P_H_
#define _SENSOR_W16_P_H_
#include <bitset.h>
#include <m_point.h>
#include <tvector.h>
#include <timer.h>
#include <m_random.h>
#include <simBase.h>
#include <simContainer.h>
#include <simCollision.h>

class Vehicle;

// the object a registry/sensor points at (Vehicle-like: +0xb4 and +0xb8 are floats the energy sums read; GUESS)
   // 0xc4 B; id +0 (0x54d06c compares it), +0x24 and +0xb0 set by the creator 0x54d0e0
// an entry of the table at 0x74b830 (first int = id; +0x18 and +0x1c floats, +0x20 byte; GUESS)
struct EnergySource { int id; char pad04[0x14]; float f18; float f1c; char off20; };
// the object a Sensor points at (retail +0xb4 float, then two 0x30 B mode records at +0xb8, indexed by Sensor::on; 0x54d6d0 and 0x54d938 read them;
// layout from those functions, member names GUESSES 0.1)
struct SensorMode { float base; float range; float w[10]; };   // +0xb8, +0xbc, +0xc0..+0xe4
struct SensorHost { int id; char pad04[0xb0]; float f_b4; SensorMode modes[2]; };
// the reply of query 0x493 (staticShape_p.h Query493 with the fields typed as the sensor reads them)
struct SensorQuery { int type; unsigned mask; char id; char pad9[3]; float sig; float g10; float g14; unsigned flags; };   // +0x18 flags
// one registered consumer: max amount (0 = unlimited), rate per second, the current-amount cell, the flag cell (+0xc), 16 B



// a hit object as 0x54d938 reads it (offsets from retail: flags +0x10 byte (bits 0,1 = deleted/removed), id +0x3c, manager +0x44, type +0x48,
// Vehicle byte +0x5d4); GUESS 0.2 for the names
struct SensorHit { char pad00[0x10]; unsigned char flags; char pad11[0x3c-0x11]; int id; char pad40[4]; SimManager *manager; unsigned type; char pad4c[0x5d4-0x4c]; unsigned char f5d4; };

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
   float      f38;                // +0x38 (the source value +0x1c last seen by 0x54d938; GUESS 0.2)
   EnergySource *src3c;           // +0x3c
   float      count40;            // +0x40 (float: retail multiplies by it with fmul m32)
   void sub_54de90();             // 0x54de90
   void sub_54d884(SimContainer *o, Point3F *out);                 // 0x54d884 (GUESS 0.2: the contact's position; another agent's function)
   bool sub_54d938(Vehicle *v, char zero, Point3F pos, float dt);  // 0x54d938 (GUESS 0.2)
   bool sub_54d6d0(SensorQuery *q, Point3F *delta, float dist);   // 0x54d6d0 (GUESS 0.2: does the sensor pick the contact up)
};
#endif
