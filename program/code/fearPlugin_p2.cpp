// Reconstruction (partial file 2 of fearPlugin.cpp; retail 1.000 0x4bb76c-0x4bb864: stripBlanks; collectObjects 0x4bb76c (DIFF, 211 B) stays in fearPlugin.cpp).
// Names GUESSES (0.3). The bounds and the evidence are in fearPlugin.cpp. 0x4bb864 and later are inline/RTTI emissions of the file
// (type descriptors, ~Image, ~Database) and are left to the delinked code.
#include "simBase.h"

// 0x4bb840 (GUESS name 0.3): copies src to dst without the blanks
void stripBlanks(char *dst, const char *src)
{
   int n = 0;
   char *p = dst;
   for (; *src; src++)
   {
      if (*src != ' ')
      {
         *p = *src;
         n++;
         p++;
      }
   }
   dst[n] = 0;
}
