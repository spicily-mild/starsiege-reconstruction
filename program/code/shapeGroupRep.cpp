// Reconstruction (Starsiege-only; draft of the ShapeGroupRep file, retail 1.000 0x44fa30-0x44fe80). All names are GUESSES, see shapeGroupRep_p.h.
//
// File bounds (evidence). Start 0x44fa30: the constructor, the first user of the ShapeGroupRep vtable 0x6ba0ac; 0x44fa18-0x44fa30 before it is header helper A
// (swapped as helperSet_44fa18.cpp, files open with their helpers). End 0x44fe80: the next file's header helper set (helperSet_44fe80.cpp); between the last
// own function (0x44fdd0, the AbstractTaggedClass destructor thunk) and it lie only type descriptors. Order (1999 order): constructor, onAdd, processQuery,
// resetUpdateRegions, _addObject/_removeObject (twin ShapeGroupRep_44fb18.cpp), bestMember, getClass, read, write, then the generated end block: the static
// initialiser 0x44fbd8 (table 0x6b9fd0, tag 'SGRE', 0x108) and its destructor 0x44fc20, type descriptors 0x44fc30, the deleting destructor 0x44fc88 (slot 7),
// descriptors, create 0x44fd8c, dump 0x44fdac ("%8d %s\n"), initFields 0x44fdc8, the AbstractTaggedClass destructor 0x44fdd0.
// The file's data (0x6b9fd0 table 0x98 B, then the literals ".dtb" ".dtf" ".sae" from default arguments and "%8d %s\n") precede the vtable 0x6ba0ac.
#include "shapeGroupRep_p.h"
#include "simBase.h"

Persistent::TaggedClass<ShapeGroupRep> ShapeGroupRep::t(FOURCC('S','G','R','E'), 0x108);

// 0x44fa30
ShapeGroupRep::ShapeGroupRep()
{
   type |= 0x100000;
}

// 0x44fa4c (slot 13)
bool ShapeGroupRep::onAdd()
{
   if (Parent::onAdd()) {
      resetUpdateRegions();
      SimContainer *z = 0;
      findObject(manager, 7, z)->addObject(this);
      return true;
   }
   return false;
}

// 0x44fa84 (slot 9): the message queries 0x401 and 0x493 go to the best member
bool ShapeGroupRep::processQuery(SimQuery *query)
{
   switch (query->type) {
      case 0x401:
      case 0x493: {
         GroupMember *m = bestMember();
         if (m)
            return ((SimObject *)m)->processQuery(query);
         break;
      }
      default:
         return SimObject::processQuery(query);
   }
   return false;
}

// 0x44fabc
void ShapeGroupRep::resetUpdateRegions()
{
   GroupMember *m = bestMember();
   if (m) {
      type |= 0x20000;
      setBoundingBox(*(Box3F *)((char *)m + 0x70));
   }
   else {
      type &= ~0x20000;
      Box3F box;
      box.fMin.set(0, 0, 0);
      box.fMax.set(0, 0, 0);
      setBoundingBox(box);
   }
}

// 0x44fb18, 0x44fb2c: copied from the twin recon/twins/int/code/ShapeGroupRep_44fb18.cpp
void ShapeGroupRep::_addObject(SimObject *io_pAdd)
{
   SimShapeGroupRep::_addObject(io_pAdd);
   resetUpdateRegions();
}

void ShapeGroupRep::_removeObject(SimObject *io_pAdd)
{
   SimShapeGroupRep::_addObject(io_pAdd);
   resetUpdateRegions();
}

// 0x44fb40: the eligible member with the highest rank
GroupMember *ShapeGroupRep::bestMember()
{
   GroupMember *best = 0;
   int bestRank = -1;
   for (int i = 0; i < m_objectList.size(); i++) {
      GroupMember *m = (GroupMember *)m_objectList[i];
      if (!(m->shapeFlags & 2) && bestRank < m->rank) {
         bestRank = m->rank;
         best = m;
      }
   }
   return best;
}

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
