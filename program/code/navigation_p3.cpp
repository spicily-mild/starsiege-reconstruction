// Reconstruction (retail 1.000, Starsiege-only; NOT recovered source), PART 3 of the Navigation file (retail 0x484464-0x4882f0; the whole draft is
// navigation.cpp, which holds the bounds evidence and the notes; names are GUESSES, see navigation.h). Retail range 0x485db4-0x485e14.
#include <grdBlock.h>
#include <grdFile.h>
#include "navigation.h"
#include <string.h>
#include <m_base.h>
#include <console.h>
#include <math.h>

// 0x485db4
bool Navigation::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimMessageEventType:
         if (static_cast<const SimMessageEvent *>(event)->message == 0x443)
            build();
         break;
      default:
         return false;
   }
   return true;
}

// 0x485dd8
bool Navigation::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x442:
      {
         NavPathQuery *q = static_cast<NavPathQuery *>(query);
         cost = q->cost;
         q->path = search(&q->from, &q->to);
         return q->path != 0;
      }
   }
   return false;
}
