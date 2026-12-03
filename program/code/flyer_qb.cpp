// Reconstruction (partial file of the Flyer; retail 1.000 0x43c3cc: sub_43c3cc). Names are GUESSES (see flyer_q.h).
#include "flyer_p.h"   // was code/flyer_q.h (merged into flyer_p.h, 154th R10)


// 0x43c3cc (GUESS 0.2: put the vehicle at its own transform again, passed by value)
void Flyer::sub_43c3cc()
{
   setPosition(xform, true);
}
