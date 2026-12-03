// Reconstruction (partial file, retail 1.000 0x454a78: StaticShape display-name helper, the tail of staticShape_p2; sshape2fix 2026-12-03)
#include "staticShape_p.h"
#include <string.h>
#include <tString.h>
#include <g_surfac.h>

// 0x4194c4 under the name its swapped definer uses (teamHost_p1.cpp: one name per address; staticShape_p.h calls it teamIndex(BYTE), was-name)
int sub_4194c4(char team);

// retail 0x454a78 (sshape2fix 2026-12-03): the hostile test is an inline helper taking BYTE parameters (keeps the int team in edi); the switch runs on a char local (al, not cl). GUESS name.
static inline bool hostileHelper(BYTE viewer, BYTE mine, const BYTE *mask)
{
   return (viewer == 0 || mine == 0) ? false : (mask[sub_4194c4(viewer)] & mine) == 0;
}
const char *StaticShape::sub_454a78(int team)
{
   if (team != -1)
   {
      if (!hostileHelper(team, queryId, hostileMask) && flag363 == 0)
         goto shortName;
   }
   if (tagName2)
      return tagName2;
   if (tagVal2 > 0)
      return SimTagDictionary::getString(tagVal2);
shortName:
   const char *name = tagName1;
   if (!name)
   {
      if (tagVal1 > 0)
         name = SimTagDictionary::getString(tagVal1);
      else if ((BitSet32(type) & 0x800000) != 0)
      {
         char qid = queryId;
         switch (qid)
         {
         case 1:
            name = SimTagDictionary::getString(0x1ff37);
            break;
         case 2:
            name = SimTagDictionary::getString(0x1ff39);
            break;
         case 4:
            name = SimTagDictionary::getString(0x1ff38);
            break;
         case 8:
            name = SimTagDictionary::getString(0x1ff3a);
            break;
         default:
            name = SimTagDictionary::getString(0x1fede);
         }
      }
      else
         name = 0;
   }
   return name;
}
