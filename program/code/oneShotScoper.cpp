// Reconstruction (Starsiege-only; draft of the 1999 OneShotScoper source, retail 1.000 0x458824-0x459218; the first class of the file is
// StaticInterior, staticInterior.cpp). All names are GUESSES, see oneShotScoper_p.h.
//
// File bounds (evidence). Start 0x458824: the constructor, first user of the vtable 0x6baa60 (OneShotScoper); the 0x4583a4-0x458824 block before it
// is the type descriptors/destructor thunks of the StaticInterior file (SimInteriorShape's members), and no function between the two files refers
// to the other's data. Then destructor 0x4588a4 .. unpackUpdate 0x458a80 (the 1999 order: constructor, destructor, processEvent, processQuery,
// onAdd, onRemove, message handler, getClass, pack/unpack), the static initialiser 0x458be4 (the global list 0x71ee3c, then the table 0x6ba870,
// tag 0x111) and destructor 0x458c38, the Vector<SimExplosion*> communals (0x458c54 destructor, 0x458c84 constructor, 0x458ca0 resize) that
// unpackUpdate's inline `new SimExplosionCloud` (Tribes' inline default constructor) pulls in, the type descriptors (0x458d38-0x458e00), create
// 0x458e00 and dump 0x458e2c ("%8d %s\n"), initFields 0x458e48. 0x458e50-0x459218 are the communals the inline SimExplosionCloud constructor makes this
// object define (the vtables 0x6ba93c/0x6ba970/0x6ba9a4, SimExplosionCloud and its Database destructors, descriptors; vtable users
// SimContainerDatabase/SimExplosionCloud::Database/SimExplosionCloud at 0x458a80/0x458e50...): C49, the delinker stretches the object to them.
// Written (retail order): the whole class. The global list is `Vector<SimNetObject*>` (GUESS 0.3: the element type is not visible; the other two files pass
// its elements to GhostManager::objectInScope).
//
// Status (sint, 2026-11-22): every function exact except unpackUpdate (0x458a80, stop rule: -S 88.3%). Retail keeps the 2-bit kind in esi for the dispatch
// (`mov esi,eax / mov [ebx+0x78],esi / sub esi,1 / jb / je / dec esi / je / dec esi / je`), the stream in ebp and gm in edi; ours keeps the kind in eax and the stream in esi,
// and so also puts the inline SimExplosionCloud constructor's Database pointer in ebp (retail esi). Tried: `switch (kind = readInt(2))`, `int k = readInt(2); kind = k; switch (k)`,
// `register int k`, `int k = kind = ...`, `kind = ...; switch (kind)`, an if chain (not the sub/dec chain of a switch), the permuter (3 rounds, nothing). Swapped as partial files:
// oneShotScoper_p1.cpp (0x4588f0-0x458a40) and oneShotScoper_p2.cpp (0x458a48 packUpdate). The constructors, destructor and getClass are exact but cannot be swapped: any of them makes the
// part emit the class vtable (C30), which needs unpackUpdate (unresolved external).
#include "oneShotScoper_p.h"
#include "console.h"

// helper: list (the global list of the holders in a manager, retail 0x71ee3c; the default Vector constructor, block size 5, lands in _BSS)
Vector<SimNetObject*> oneShotList;

// helper: t (the class's registration object, retail 0x6ba870, tag 0x111; its static initialiser 0x458be4 and destructor 0x458c38 are generated)
Persistent::TaggedClass<OneShotScoper> OneShotScoper::t(0x111);

// 0x458824 (constructor, SimDebris overload)
OneShotScoper::OneShotScoper(SimDebris *obj, const Point3F &p)
{
   object = obj;
   pos = p;
   kind = 2;
   netFlags.set(Ghostable);
}

// 0x458864 (constructor, SimDebrisCloud overload)
OneShotScoper::OneShotScoper(SimDebrisCloud *obj, const Point3F &p)
{
   object = obj;
   pos = p;
   kind = 3;
   netFlags.set(Ghostable);
}

// 0x4588a4 (slot 7)
OneShotScoper::~OneShotScoper()
{
   delete object;
}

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

// 0x458a40 (slot 5)
Persistent::AbstractTaggedClass *OneShotScoper::getClass()
{
   return &t;
}

// 0x458a48 (slot 25)
DWORD OneShotScoper::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   stream->writeInt(kind, 2);
   object->packUpdate(gm, mask, stream);
   return 0;
}

// 0x458a80 (slot 26): builds the effect object the holder carries on the client
void OneShotScoper::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   int k = kind = stream->readInt(2);
   switch (k)
   {
      case 0:
      {
         SimExplosion *obj = new SimExplosion(-1, -1);
         obj->unpackUpdate(gm, stream);
         gm->getManager()->addObject(obj);
         break;
      }
      case 1:
      {
         SimExplosionCloud *obj = new SimExplosionCloud;
         obj->unpackUpdate(gm, stream);
         gm->getManager()->addObject(obj);
         break;
      }
      case 2:
      {
         SimDebris *obj = new SimDebris(-1, -1, 0, 0);
         obj->unpackUpdate(gm, stream);
         gm->getManager()->addObject(obj);
         break;
      }
      case 3:
      {
         SimDebrisCloud *obj = new SimDebrisCloud;
         obj->unpackUpdate(gm, stream);
         gm->getManager()->addObject(obj);
         break;
      }
   }
}
