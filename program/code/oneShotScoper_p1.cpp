// Reconstruction (partial file of the OneShotScoper file, Starsiege-only; retail 1.000 0x4588f0-0x458a40: processEvent, processQuery, onAdd, onRemove, the message handler; the constructors (0x458824, 0x458864), the destructor (0x4588a4) and getClass (0x458a40) stay out: they make the part emit the class vtable). See oneShotScoper.cpp.
#include "oneShotScoper_p.h"
#include "console.h"

// 0x4588f0 (slot 8): the message event 0x401 (posted by onAdd) deletes the holder
bool OneShotScoper::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x401:
         return onMessageEvent((const SimMessageEvent *)event);
   }
   return Parent::processEvent(event);
}

// 0x458908 (slot 9)
bool OneShotScoper::processQuery(SimQuery *query)
{
   return Parent::processQuery(query);
}

// 0x458910 (slot 13): joins the global list; a server-side holder deletes itself 1/6 s later
bool OneShotScoper::onAdd()
{
   if (!Parent::onAdd())
      return false;
   oneShotList.push_back(this);
   if (!isGhost())
      SimMessageEvent::post(this, manager->getCurrentTime() + 0.16667f, -1);
   return true;
}

// 0x4589ec (slot 14): leaves the global list (the last element takes its place)
void OneShotScoper::onRemove()
{
   for (int i = 0; i < oneShotList.size(); i++)
   {
      if (oneShotList[i] == this)
      {
         oneShotList[i] = oneShotList[oneShotList.size() - 1];
         oneShotList.decrement();
         break;
      }
   }
   Parent::onRemove();
}

// 0x458a30 (GUESS name 0.3)
bool OneShotScoper::onMessageEvent(const SimMessageEvent *ev)
{
   manager->deleteObject(this);
   return true;
}
