// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 1 of waitRoomDelegate.cpp: retail 0x53bb40-0x53bbac (compareEntries, 105 B + 3 B pad; no data).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

// 0x53bb40: sort order of the list entries (by name, entries without a name first); the sort call passes it as a code address
int _USERENTRY compareEntries(const void *a, const void *b)
{
   ListEntry x = *(const ListEntry *) a;
   ListEntry y = *(const ListEntry *) b;
   if (x.name && y.name)
      return stricmp(x.name, y.name);
   if (!x.name && !y.name)
      return 0;
   if (!x.name)
      return -1;
   return 1;
}
