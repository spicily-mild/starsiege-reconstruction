// Reconstruction (retail 1.000): the 8-byte element of StaticShape's targets (+0x758) and of Vehicle's contact list (+0x31c).
// Evidence: both vectors grow through the same Vector<T>::resize instance 0x4575dc (callers 0x45148a StaticShape::onTargeteurChangedEvent
// and 0x46b50a in the Vehicle contact handler 0x46b4cc), so 1999 used one element type for both; the Vehicle side pushes {id, controlType}
// (controlType is the value at obj+0x314 that StaticShape stores). The other 8-byte pair of Vehicle (PairB, +0x718) has its own resize 0x47a7b0.
// Names: GUESS 0.3 (struct), 0.3 (members).
#ifndef _TARGETENTRY_H_
#define _TARGETENTRY_H_
struct TargetEntry
{
   int id;
   int value;
};
#endif
