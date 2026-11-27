// Reconstruction (partial file p3 of esBeamRenderImage.cpp, retail 1.000 0x493170-0x49328c: ESBeam processEvent, onAdd, onRemove, onDeleteNotify, start).
// File bounds and evidence: esBeamRenderImage_p1.cpp, layout esBeamRenderImage_p.h. Names are GUESSES. 0x493170 (processEvent) is the
// twin recon/twins/int/code/ESBeam2_493170.cpp (swapped by itself); its code is copied here and the twin line is to be dropped.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x493170 (twin left2, verified same-shape)
bool ESBeam::processEvent(const SimEvent *e)
{
   switch (e->type) {
      case 0x40a: return onTimeEvent(e);
      case 0x401: return onMessageEvent((const SimMessageEvent *)e);
   }
   return SimObject::processEvent(e);
}

// 0x493194 (guess onAdd)
bool ESBeam::onAdd()
{
   if (!SimNetObject::onAdd())
      return false;
   if (id == 0)
      manager->assignId(this, 0);
   if (added)
      sub_49324c();
   return true;
}

// 0x4931d0 (guess onRemove)
void ESBeam::onRemove()
{
   if (target)
      clearNotify(target);
   if (getContainer())
      getContainer()->removeObject(this);
   SimContainer::onRemove();
}

// 0x493200 (guess onDeleteNotify)
void ESBeam::onDeleteNotify(SimObject *obj)
{
   if (obj == target)
   {
      origin = nodes->prev;
      target = 0;
   }
   if (obj == notifyObj)
      notifyObj = 0;
   SimContainer::onDeleteNotify(obj);
}

// 0x49324c (guess 0.2): joins set 0xc and starts the simulation
void ESBeam::sub_49324c()
{
   addToSet(0xc);
   pickMode();
   sub_4916c0();
   lastTime = manager->getCurrentTime();
   step(0);
   f546 = false;
}

