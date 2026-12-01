// Reconstruction (partial file p1 of the ShapeGroupRep file; Starsiege-only; retail 1.000 0x44fa84-0x44fb40: processQuery, resetUpdateRegions, _addObject, _removeObject).
// The constructor (0x44fa30) and onAdd (0x44fa4c, not exact) stay in shapeGroupRep.cpp. _addObject/_removeObject are copied from the swapped twin
// recon/twins/int/code/ShapeGroupRep_44fb18.cpp (0x44fb18), which this part replaces. File bounds: see shapeGroupRep.cpp.
#include "shapeGroupRep_p.h"
#include "simBase.h"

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

