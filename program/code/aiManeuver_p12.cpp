// Reconstruction (partial file p12 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d8f0-0x42d904: findInt, an instance of a
// find-in-range template (shape copied from twin job03 findInt_guess; the last code of the file, after its static initialiser/exit pair 0x42d8c0/0x42d8e0).
// Written as a plain function: an explicit instantiation of the template emits nothing here. GUESS name 0.2.
#include <ml.h>

// 0x42d8f0
int *findInt(int *first, int *last, int *value)
{
   for (; first != last && *value != *first; first++)
   {
   }
   return first;
}
