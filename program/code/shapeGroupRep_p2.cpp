// Reconstruction (partial file p2 of the ShapeGroupRep file; Starsiege-only; retail 1.000 0x44fb88-0x44fe80: getClass, read, write and the generated end block of the
// registration object t). The constructor, onAdd and bestMember stay in shapeGroupRep.cpp. File bounds: see shapeGroupRep.cpp.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "shapeGroupRep_p.h"
#include "simBase.h"

Persistent::TaggedClass<ShapeGroupRep> ShapeGroupRep::t(FOURCC('S','G','R','E'), 0x108);

// 0x44fb88 (slot 5)
Persistent::AbstractTaggedClass *ShapeGroupRep::getClass()
{
   return &t;
}

// 0x44fb90 (slot 0)
Persistent::Base::Error ShapeGroupRep::read(StreamIO &sio, int version, int user)
{
   return SimShapeGroupRep::read(sio, version, user);
}

// 0x44fbb4 (slot 1)
Persistent::Base::Error ShapeGroupRep::write(StreamIO &sio, int version, int user)
{
   return SimShapeGroupRep::write(sio, version, user);
}
