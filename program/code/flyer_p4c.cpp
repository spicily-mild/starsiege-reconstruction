// Reconstruction (partial file; retail 1.000 0x43ab60-0x43ab68: slot 55 setMode). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x43ab60 (slot 55, GUESS name setMode as Tank 0x432328: Flyer only forwards to the Vehicle version)
void Flyer::setMode(int newMode)
{
   Vehicle::setMode(newMode);
}
