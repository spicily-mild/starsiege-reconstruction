// Reconstruction (partial file p1 of esNavMarker.cpp, retail 1.000 from 0x4884c4): ESNavMarker onAdd and onRemove (no constructor/destructor: they emit the vtable).
// See esNavMarker.cpp for the file bounds, the evidence and esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <string.h>
#include <m_mul.h>
#include <m_dot.h>

// 0x4884c4 (slot 13): joins the manager's marker list (SimSet 0x277, made by the first marker), numbered after the last one
bool ESNavMarker::onAdd()
{
   if (!SimMarker::onAdd())
      return false;
   type = 0x80000;
   SimSet *set = static_cast<SimSet *>(manager->findObject(ESNavMarkerSetId));
   if (!set)
   {
      set = new SimSet(false);
      set->setId(ESNavMarkerSetId);
      set->setStable(true);
      manager->addObject(set);
      markerId = 0;
   }
   else if (set->size())
      markerId = static_cast<ESNavMarker *>((*set)[set->size() - 1])->markerId + 1;
   else
      markerId = 0;
   set->addObject(this);
   ghostsOn();
   if (manager->isServer())
      shapeOff();
   else
      shapeOn();
   return true;
}

// 0x4885a0 (slot 14)
void ESNavMarker::onRemove()
{
   SimMarker::onRemove();
}
