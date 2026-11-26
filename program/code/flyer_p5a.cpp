// Reconstruction (partial file; retail 1.000 0x43b194-0x43b1c4: three float getters of the vehicle definition). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x43b194, 0x43b1a4, 0x43b1b4 (GUESS 0.1: the definition floats at +0x220, +0x224, +0x228)
float Flyer::sub_43b194() { return ((FlyerDef *)def)->f220; }
float Flyer::sub_43b1a4() { return ((FlyerDef *)def)->f224; }
float Flyer::sub_43b1b4() { return ((FlyerDef *)def)->f228; }
