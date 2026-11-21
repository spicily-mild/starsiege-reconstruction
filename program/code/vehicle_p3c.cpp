// Reconstruction (partial file of the Vehicle net/persist file, Starsiege-only; retail 1.000 0x481380-0x481388: getClass, vtable slot 5). A contiguous run of the functions of
// vehicle_p3.cpp (read that file for the bounds and the evidence; all names are GUESSES, see vehicle_p.h). The object Vehicle::t is defined by vehicle_p3b.cpp.
#include "vehicle_p.h"

// 0x481380 (vtable slot 5, retail name Vehicle::getClass): the registration object of the class (IMPLEMENT_PERSISTENT_TAG's first half)
Persistent::AbstractTaggedClass *Vehicle::getClass()
{
   return &Vehicle::t;
}
