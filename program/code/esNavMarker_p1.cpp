// Reconstruction (partial file p1 of esNavMarker.cpp, retail 1.000 from 0x4884c4): ESNavMarker onAdd and onRemove (plus 0x4885a8 sub_4885a8 since 2026-12-03; no constructor/destructor: they emit the vtable).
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

// 0x4885a8 (GUESS 0.3): advance the shape's thread by the time since the last call and set its direction (forward or backward)
// (vehicle_m5d.cpp calls it as the member now; was the free stand-in sub_4885a8(NavMarker*, int), blocker esNavMarker)
void ESNavMarker::sub_4885a8(bool on)
{
   inst->getThread(0)->AdvanceTime(manager->getCurrentTime() - lastTime);
   inst->getThread(0)->setTimeScale(on ? 1.0f : -1.0f);
   lastTime = manager->getCurrentTime();
}
