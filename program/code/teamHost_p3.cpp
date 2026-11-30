// PARTIAL FILE 3 (retail 0x41977c-0x419840: printHostilities with the literals ".dtb .dtf .sae" run, "%s: ", " "). See teamHost_p1.cpp for bounds.
#include "simBase.h"
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include "console.h"
#include "simTagDictionary.h"
#include <inspect.h>
#include <string.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char BYTE;
class SimManager;
class BitStream;
extern unsigned char hostileMask[];     // 0x71e074 (another file's .bss; teamMask in staticShape_p.h)

#define IDITG_TEAM 400057      // 0x61ab9 (staticShape_p.h)

extern BYTE hostilitiesChanged;
int sub_4194c4(char team);
const char *getTeamName(BYTE team, SimManager *manager);

// 0x41977c (GUESS 0.3): console dump of the hostility table, one line per team
void printHostilities()
{
   char line[0x100];
   for (int i = 0; i < 4; i++)
   {
      sprintf(line, "%s: ", getTeamName(1 << i, 0));
      for (int j = 0; j < 4; j++)
      {
         BYTE a = 1 << i, b = 1 << j;
         bool hostile;
         if (a == 0 || b == 0)
            hostile = false;
         else
            hostile = (hostileMask[sub_4194c4(a)] & b) != 0;
         if (hostile)
         {
            strcat(line, getTeamName(1 << j, 0));
            strcat(line, " ");
         }
      }
      Console->printf(line);
   }
}
