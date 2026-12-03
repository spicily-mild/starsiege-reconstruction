// Reconstruction (partial file p2 of esNavMarker.cpp, retail 1.000 from 0x488a80): ESNavMarker processEvent and indexOfId (findEnabled 0x488b1c stays out: vehicle_m5d calls it as sub_488b1c).
// See esNavMarker.cpp for the file bounds, the evidence and esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <string.h>
#include <m_mul.h>
#include <m_dot.h>

// 0x488a80 (slot 8)
bool ESNavMarker::processEvent(const SimEvent *event)
{
   if (event->type == SimObjectTransformEventType)
      dirty = true;
   return SimMarker::processEvent(event);
}

// 0x488a98 (GUESS 0.4): the index in the list of the marker with this id (the ids rise with the index; ids can have gaps), -1 if none
int ESNavMarker::indexOfId(int id, SimSet *set)
{
   if (!set || id < 0)
      return -1;
   int i = id;
   int n = set->size();
   if (n <= id)
      i = n - 1;
   if (id == static_cast<ESNavMarker *>((*set)[i])->markerId)
      return i;
   if (static_cast<ESNavMarker *>((*set)[i])->markerId > id)
   {
      do
      {
         if (--i < 0)
            break;
      } while (id < static_cast<ESNavMarker *>((*set)[i])->markerId);
      if (i >= 0)
         if (id == static_cast<ESNavMarker *>((*set)[i])->markerId)
            return i;
      return -1;
   }
   return -1;
}

// 0x488b1c (GUESS 0.4): the enabled marker with this id, or 0 (vehicle_m5d.cpp calls it as the member now; was the free stand-in sub_488b1c)
ESNavMarker *ESNavMarker::findEnabled(int id, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   int i = indexOfId(id, set);
   if (i == -1 || !static_cast<ESNavMarker *>((*set)[i])->enabled)
      return 0;
   return static_cast<ESNavMarker *>((*set)[i]);
}
