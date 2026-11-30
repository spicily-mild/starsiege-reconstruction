// Reconstruction (retail 1.000, Starsiege-only; lead 2026-11-30), PART 3 of simGuiServerList.cpp: retail 0x4e4a64-0x4e4e9c (compareServers,
// exact). In the 1999 file it is `static`; here it is public so that part 4 (sort) can name it: static or not, the code is the same
// (strict try_func 100%). blockers.csv row of simGuiServerList.cpp: "a non-static stand-in (not tried)". See simGuiServerList.cpp for bounds.
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simGuiCanvas.h"
#include "simGuiServerList.h"
#include "simTagDictionary.h"
#include "console.h"
#include "m_qsort.h"

namespace SimGui
{

typedef ESCSDelegate::GameInfo GameInfo;

// a flag of a record that answered with the right game version (the same test sits inline in the comparator and in onRenderCell)
static inline bool flagSet(GameInfo *i, int f)
{
   return i->match ? (i->flags & f) != 0 : false;
}

// the sort of the list: retail 0x6d7ff0 / 0x6d7ff4, defined in simGuiServerList.cpp (not swapped); resolved by address in the relink
extern int gServerSortKey;
extern bool gServerSortInc;

// 0x4e4a64 (run 2: 99.0% under funcdiff with the static removed; EXACT since 2026-11-30 (lead: case 9 spelt `before = !b->b5e`, strict try_func 100% with the static removed; a char b5e did NOT help); conditions in parentheses, operands a < b, if/else for the status codes are what moved it from 86%): qsort comparator over GameInfo pointers; column ids as set by onAdd (0 name, 1 ping, 2 version, 3 address, 4 team play, 5 cpu speed,
// 6 players, 7 mission, 8 status, 9 favorite)
int _USERENTRY compareServers(const void *pa, const void *pb)
{
   GameInfo *a = *(GameInfo **)pa;
   GameInfo *b = *(GameInfo **)pb;
   bool done = false;
   bool equal = false;
   bool before = true;

   if (gServerSortKey > 3 && gServerSortKey < 8)
   {
      if (!a->match && !b->match)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (!a->match)
         return 1;
      else if (!b->match)
         return -1;
   }
   if (!done && (gServerSortKey != 0 && gServerSortKey < 8 && gServerSortKey != 3))
   {
      if (!a->valid && !b->valid)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (!a->valid)
         return 1;
      else if (!b->valid)
         return -1;
   }
   if (!done && (gServerSortKey > 3 && gServerSortKey < 8 && gServerSortKey != 6))
   {
      if (a->pingOnly && a->pingOnly)      // retail tests a's flag twice (0x4e4b66, 0x4e4b6b)
      {
         int c = stricmp(a->serverName, b->serverName);
         if (c == 0)
            equal = true;
         else
            before = c < 0;
         done = true;
      }
      else if (a->pingOnly)
         return 1;
      else if (b->pingOnly)
         return -1;
   }
   if (!done)
   {
      switch (gServerSortKey)
      {
         case 0:
         {
            int c = stricmp(a->serverName, b->serverName);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 1:
            if (a->ping == b->ping)
               equal = true;
            else
               before = a->ping < b->ping;
            break;
         case 2:
         {
            int c = stricmp(a->version, b->version);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 3:
         {
            int c = stricmp(a->address, b->address);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 4:
            if (a->teamPlay == b->teamPlay)
               equal = true;
            else
               before = a->teamPlay < b->teamPlay;
            break;
         case 5:
            if (a->cpuSpeed == b->cpuSpeed)
               equal = true;
            else
               before = a->cpuSpeed < b->cpuSpeed;
            break;
         case 6:
            if (a->numPlayers == b->numPlayers)
               equal = true;
            else
               before = a->numPlayers < b->numPlayers;
            break;
         case 7:
         {
            int c = stricmp(a->mission, b->mission);
            if (c == 0)
               equal = true;
            else
               before = c < 0;
            break;
         }
         case 8:
         {
            int sa, sb;
            if (a->b5f || a->pingOnly)
            {
               if (a->pingOnly && !a->match)
                  sa = 1;
               else
                  sa = 3;
            }
            else if (a->b60)
               sa = 4;
            else if (!a->valid)
               sa = 2;
            else
            {
               if (flagSet(a, 4))
                  sa = 5;
               else
                  sa = 6;
            }
            if (b->b5f || b->pingOnly)
            {
               if (b->pingOnly && !b->match)
                  sb = 1;
               else
                  sb = 3;
            }
            else if (b->b60)
               sb = 4;
            else if (!b->valid)
               sb = 2;
            else
            {
               if (flagSet(b, 4))
                  sb = 5;
               else
                  sb = 6;
            }
            equal = sa == sb;
            if (!equal)
               before = sa < sb;
            break;
         }
         case 9:
            equal = b->b5e == a->b5e;
            if (!equal)
               before = !b->b5e;   // 2026-11-30 lead: `!` gives retail's movsx/cmp 1/sbb/neg (the `== 0` and cast spellings give test/sete); bool kept, no header change
            break;
      }
   }
   if (equal)
   {
      int c = stricmp(a->serverName, b->serverName);
      if (c == 0)
         return 0;
      before = c < 0;
   }
   if (before)
      return gServerSortInc ? -1 : 1;
   return gServerSortInc ? 1 : -1;
}

} // namespace SimGui
