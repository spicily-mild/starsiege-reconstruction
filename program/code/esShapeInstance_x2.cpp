// Reconstruction (retail 1.000), Starsiege-only, PART x2 of ESShapeInstance (retail 0x4bc248-0x4bc2e5, no data; see esShapeInstance.cpp). Name is a GUESS.
// Compiler note: the || / && return forms (not if-return-true) give retail's xor/jmp/mov eax,1 bool materialisation.
#include <string.h>
#include <ctype.h>
#include <g_bitmap.h>
#include "esShapeInstance.h"

using namespace TS;

// 0x4bc248
bool ESShapeInstance::wildMatch(const char *pat, const char *str)
{
   switch (*pat) {
      case 0:
         return *str == 0;
      case '*':
         return wildMatch(pat + 1, str) || (*str && wildMatch(pat, str + 1));
      case '?':
         return *str && wildMatch(pat + 1, str + 1);
      default:
         return tolower(*str) == *pat && wildMatch(pat + 1, str + 1);   // retail 0x4bc2be calls 0x6ad448 = tolower (adds 0x20 to an upper-case letter); was toupper (2026-12-03)
   }
}
