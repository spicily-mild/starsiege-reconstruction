// Reconstruction (retail 1.000, Starsiege-only; sensorw15 draft, placed 2026-12-05 189th). Part 1 of sensor_w15.cpp (bounds: sensor_w15_p.h, unit B
// 0x54d354-0x54dfc4 after the swapped helper set helperSet_54d354.cpp): blipCompare 0x54d448 and the file's first data byte 0x6e720c. Names GUESSES.
// blipCompare became exact with qsort's `const void *` parameters cast to locals in order (189th; Blip pointers as parameters load b first).
#include "sensor_w15_p.h"

unsigned char gTeam6e720c = 0;               // 0x6e720c (the first byte of this file's data, 0x54d938 stores Sensor::queryCopy into it; GUESS 0.2)
extern unsigned char hostileMask[];          // 0x71e074 (per team the hostile mask; hudBase_w15_p.h)
int sub_4194c4(char team);                   // 0x4194c4 (1, 2, 4, 8 -> 0..3)
static unsigned sortKeyA;                    // 0x74bc5c (file-local scratch of the comparator; GUESS)
static unsigned sortKeyB;                    // 0x74bc60

// an inline of the 1999 headers (GUESS 0.1): is the contact's team hostile to the local team
inline bool hostileTo(unsigned char mine, unsigned char other)
{
   if (mine == 0 || other == 0)
      return false;
   return (hostileMask[sub_4194c4(mine)] & other) != 0;
}

// 0x54d448 (GUESS 0.2): the contact sort order of Sensor::contacts (a cdecl compare function): hostile first, then nearer first.
// Blip type bit 0x40000 (+0x12 bit 4) = "a team member"; the key is 0 hostile to the local team, 1 not, 2 neutral (no team bit).
int __cdecl blipCompare(const void *pa, const void *pb)
{
   const Sensor::Blip *a = (const Sensor::Blip *) pa;
   const Sensor::Blip *b = (const Sensor::Blip *) pb;
   if ((a->type & 0x40000) != 0)
      sortKeyA = hostileTo(gTeam6e720c, a->team) ? 0 : 1;
   else
      sortKeyA = 2;
   if ((b->type & 0x40000) != 0)
      sortKeyB = hostileTo(gTeam6e720c, b->team) ? 0 : 1;
   else
      sortKeyB = 2;
   if (sortKeyA < sortKeyB)
      return -1;
   if (sortKeyA > sortKeyB)
      return 1;
   if (a->dist < b->dist)
      return -1;
   if (a->dist > b->dist)
      return 1;
   return 0;
}
