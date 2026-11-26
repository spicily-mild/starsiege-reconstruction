// Reconstruction (partial file, twin integration). Retail 1.000 0x43760c-0x43762a (1 function, 31 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06, verified SAME-SHAPE by scripts/twin_verify.py); 2026-11-26 (69th) moved onto flyer_p.h:
// 0x43760c is Flyer's vtable slot 18 (function_names_retail: Flyer::onDeleteNotify, vtable-sibling 75), the member at +0xce4 is
// Flyer::notifyCE4 (FlyerTrack, flyer_p.h), its callee 0x440008 FlyerTrack::onDeleteNotify (flyer_p6b), the base call Vehicle::onDeleteNotify 0x46a71c.
// was: class SelectionSet : VehicleBase, member ObjectList objectList, callees ObjectList::removeStable / VehicleBase::onDeleteNotify
// (twin stand-ins; tables/placeholder_names.csv). File name kept (swaps.txt). FlyerTrack and its members are GUESSES (0.2).
#include "flyer_p.h"

// 0x43760c
void Flyer::onDeleteNotify(SimObject *obj)
{
   notifyCE4.onDeleteNotify(obj);
   Vehicle::onDeleteNotify(obj);
}
