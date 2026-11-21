// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x4513a8-0x451448: updateFaces, processEvent). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x4513a8 (GUESS name 0.2)
void StaticShape::updateFaces()
{
   bool dead = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!dead)
      collImage.collisionLevel = facesAlive == 1 ? SimCollisionTS3Image::CollideFaces : SimCollisionTS3Image::CollideBBox;
   else
      collImage.collisionLevel = facesDestroyed == 1 ? SimCollisionTS3Image::CollideFaces : SimCollisionTS3Image::CollideBBox;
}

// 0x4513ec (slot 8)
bool StaticShape::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
   case SimEditEventType:
      return onSimEditEvent(event);
   case 0x433:
      return onDamageEvent((const SimDamageEvent *)event);
   case 0x452:
      return onTargeteurChangedEvent(event);
   case 0x420:
      return onEvent420(event);
   case SimMessageEventType:
      return onSimMessageEvent((const SimMessageEvent *)event);
   case 0x469:
      return onScanEvent(event);
   }
   return SimTSShape::processEvent(event);
}
