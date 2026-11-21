// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x4308fc-0x430918: onSimObjectTransformQuery). A contiguous run of the exact functions of
// tank_p1.cpp (read that file for the file bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x4308fc (processQuery case 0x401): bring the vehicle up to date, then the base answers
bool Tank::onSimObjectTransformQuery(SimQuery *q)
{
   stepIfDue();
   return Vehicle::processQuery(q);
}
