// Reconstruction (partial file; retail 1.000 0x4381b4-0x4381cc: onRemove). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x4381b4 (slot 14, GUESS name onRemove, 0.5: ends with Vehicle::onRemove)
void Flyer::onRemove()
{
   sub_4379bc(0);
   Vehicle::onRemove();
}
