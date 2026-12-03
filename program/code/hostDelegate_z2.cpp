// Reconstruction (retail 1.000), Starsiege-only: part z2 of the host-game screen file (hostDelegate.cpp): the file-local qsort comparator
// compareNames, 0x530f68 (wd_host_a 2026-12-03; the first function after the Axis/Timer helper set, used by the three button builders).
#include <windows.h>
#include "recruitDelegate_p.h"

// the {id, name} pair the button builders sort by name
struct NamedEntry
{
   int id;
   const char *name;
};

// 0x530f68: file-local qsort comparator, a case-blind compare of the names (null names sort first)
static int __cdecl compareNames(const void *pa, const void *pb)
{
   NamedEntry a = *(const NamedEntry *) pa;
   NamedEntry b = *(const NamedEntry *) pb;
   if (a.name && b.name)
      return stricmp(a.name, b.name);
   if (!a.name && !b.name)
      return 0;
   if (!a.name)
      return -1;
   return 1;
}
