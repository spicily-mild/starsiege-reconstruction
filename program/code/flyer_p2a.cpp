// Reconstruction (partial file; retail 1.000 0x43760c-0x43762c: onDeleteNotify). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// 0x43760c (slot 18, retail name Flyer::onDeleteNotify; twin SelectionSet::onDeleteNotify)
void Flyer::onDeleteNotify(SimObject *obj)
{
   notifyCE4.onDeleteNotify(obj);
   Vehicle::onDeleteNotify(obj);
}
