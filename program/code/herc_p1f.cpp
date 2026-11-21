// Reconstruction (partial file of the Herc head, Starsiege-only; retail 1.000 0x49c3d0-0x49c3ec: onSimObjectTransformQuery). A contiguous run of the exact functions of
// herc_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>

// 0x49c3d0 (processQuery case 0x401): bring the vehicle up to date, then the base answers
bool Herc::onSimObjectTransformQuery(SimQuery *q)
{
   stepIfDue();
   return Vehicle::processQuery(q);
}
