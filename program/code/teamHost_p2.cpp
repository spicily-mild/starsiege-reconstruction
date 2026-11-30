// PARTIAL FILE 2 (retail 0x419748-0x41977c: inspectReadTeam; DIFF at the stop rule, not swapped). See teamHost_p1.cpp for bounds.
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

// 0x419748 (GUESS 0.4): the matching read; the list is skipped ("eat it up") and the low four bits of the stored value returned
int inspectReadTeam(Inspect *insp)
{
   unsigned val;
   insp->read(IDITG_TEAM, (int &)val, 5, (Inspect::SimTagValPair *)0);
   return val & 0xf;
}
