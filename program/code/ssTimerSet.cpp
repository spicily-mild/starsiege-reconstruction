// Reconstruction (retail 1.000), Starsiege-only. First of two 1999 files in 0x461748-0x464c44 (this one: 0x461748-0x462268, data
// 0x6c4d58-0x6c4f74); the second (Damage / ESDamage) starts at 0x462268.
// Bounds (evidence): 0x461748 constructs the vtable 0x6c4f10 (SSTimerSet) right after SplineUpdateEvent::unpack (0x461714-0x461748,
// another file); 0x462268 reads the table 0x6c4f74 (first Damage data) and nothing in between belongs to Damage. The block 0x461f70-
// 0x462268 is the file's type descriptors with their destructors (SimTimerEvent, SimTimeEvent, FixedSet, DoubleSet, FullSet, SSTimerSet).
// File name ssTimerSet.cpp and every name are GUESSES (confidence 0.5), see ssTimerSet.h (layout evidence).
// The Starsiege copy of Tribes SimTimerSet: SSTimerSet keeps up to three child timer sets (sets are created on first use) and
// files each added object into one of them by its type mask.
#include <sim.h>
#include <simev.h>
#include "ssTimerSet.h"

// 0x461748 constructor (id in edx, the interval is the stack argument; both retail callers, 0x401aea and 0x4020a6, leave ecx unset: two parameters, esmain 2026-11-23)
SSTimerSet::SSTimerSet(SimObjectId _id, SimTime interval)
{
   id = _id;
   timerInterval = interval;
   fullSet = 0;
   doubleSet = 0;
   fixedSet = 0;
}

// 0x461780
void SSTimerSet::setFullMasks(UInt32 include, UInt32 exclude)
{
   fullInclude = include;
   fullExclude = exclude;
}

// 0x461788
void SSTimerSet::setDoubleMasks(UInt32 include, UInt32 exclude)
{
   doubleInclude = include;
   doubleExclude = exclude;
}

// 0x461790
void SSTimerSet::onDeleteNotify(SimObject *object)
{
   if (object == fullSet)
      fullSet = 0;
   else if (object == doubleSet)
      doubleSet = 0;
   else if (object == fixedSet)
      fixedSet = 0;
   SimObject::onDeleteNotify(object);   // retail calls 0x57f7bc (SimObject's), not SimSet::onDeleteNotify (0x57fde8)
}

// 0x4617bc
SimSet *SSTimerSet::getSet(UInt32 mask)
{
   if ((fullInclude & mask) && !(fullExclude & mask))
   {
      if (!fullSet)
      {
         fullSet = new FullSet(timerInterval);
         manager->addObject(fullSet);
         deleteNotify(fullSet);
      }
      return fullSet;
   }
   if ((doubleInclude & mask) && !(doubleExclude & mask))
   {
      if (!doubleSet)
      {
         doubleSet = new DoubleSet(timerInterval);
         manager->addObject(doubleSet);
         deleteNotify(doubleSet);
      }
      return doubleSet;
   }
   if (!fixedSet)
   {
      fixedSet = new FixedSet(timerInterval);
      manager->addObject(fixedSet);
      deleteNotify(fixedSet);
   }
   return fixedSet;
}

// 0x4618dc
SimObject *SSTimerSet::addObject(SimObject *obj)
{
   return getSet(obj->getType())->addObject(obj);
}

// 0x46190c: removes the object from whichever child set has it on its delete-notify list
void SSTimerSet::removeObject(SimObject *obj)
{
   SimObjectList &list = (*(SimObjectList*)((char*)obj+0x14)); // reconstruction stand-in for obj->deleteNotifyList (private in SimObject, retail reads it here): needs `friend class SSTimerSet;` in SimObject (request to the headers owner); then write obj->deleteNotifyList
   for (int i = 0; i < list.size(); i++)
   {
      SimObject *o = list[i];
      if (o == fullSet) { fullSet->removeObject(obj); return; }
      if (o == doubleSet) { doubleSet->removeObject(obj); return; }
      if (o == fixedSet) { fixedSet->removeObject(obj); return; }
   }
}

// 0x461960: takes over the objects of an earlier set registered under the same id and deletes it
bool SSTimerSet::onAdd()
{
   SimSet *old = dynamic_cast<SimSet *>(manager->findObject(id));
   if (old != this)
   {
      for (int i = 0; i < old->size(); i++)
         addObject((*old)[i]);
      manager->unregisterObject(old);
      delete old;
   }
   return Parent::onAdd();
}

// 0x4619d8
bool SSTimerSet::FullSet::onAdd()
{
   SimTimeEvent::post(this, (float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}

// 0x461a60
bool SSTimerSet::FullSet::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimTimeEventType:
      {
         SimTime target = manager->getTargetTime();
         SimTime interval = timerInterval;
         SimTime t = manager->getCurrentTime();
         while (t + timerInterval < target)
         {
            interval = timerInterval + interval;
            t = timerInterval + t;
         }
         SimTimerEvent ev;
         ev.time = manager->getCurrentTime();
         ev.timerId = id;
         ev.timerInterval = interval;
         for (int i = 0; i < objectList.size(); i++)
            objectList[i]->processEvent(&ev);
         SimTimeEvent::post(this, t + timerInterval);
         return true;
      }
   }
   return Parent::processEvent(event);
}

// 0x461ba8
bool SSTimerSet::DoubleSet::onAdd()
{
   SimTimeEvent::post(this, (float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}

// 0x461c30
bool SSTimerSet::DoubleSet::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimTimeEventType:
      {
         bool dbl = manager->getCurrentTime() + timerInterval < manager->getTargetTime();
         SimTimerEvent ev;
         ev.time = manager->getCurrentTime();
         ev.timerId = id;
         ev.timerInterval = dbl ? 2.0f * timerInterval : timerInterval;
         for (int i = 0; i < objectList.size(); i++)
            objectList[i]->processEvent(&ev);
         if (dbl)
            SimTimeEvent::post(this, 2.0f * timerInterval + (float)manager->getCurrentTime());
         else
            SimTimeEvent::post(this, (float)manager->getCurrentTime() + timerInterval);
         return true;
      }
   }
   return Parent::processEvent(event);
}

// 0x461ddc
bool SSTimerSet::FixedSet::onAdd()
{
   SimTimeEvent::post(this, (float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}

// 0x461e64
bool SSTimerSet::FixedSet::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimTimeEventType:
      {
         SimTimerEvent ev;
         ev.time = manager->getCurrentTime();
         ev.timerId = id;
         ev.timerInterval = timerInterval;
         for (int i = 0; i < objectList.size(); i++)
            objectList[i]->processEvent(&ev);
         SimTimeEvent::post(this, (float)manager->getCurrentTime() + timerInterval);
         return true;
      }
   }
   return Parent::processEvent(event);
}
