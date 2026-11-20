// Reconstruction (partial file, twin integration). Retail 1.000 0x58b0a8-0x58b104 (4 functions, 95 B, no _DATA).
// Code from recon/twins/job07.cpp (twin job07: SimActionHandler_g::onAdd, onDeleteNotify, processQuery) and
// recon/twins/left1.cpp (twin left1: SAH_g::processEvent, 0x58b0dc), all verified SAME-SHAPE by scripts/twin_verify.py.
// Class, member and file names are GUESSES (confidence 0.3). The base calls are real: SimObject::addToSet, SimObject::onAdd
// and SimObject::onDeleteNotify (swapped simBase.cpp), called directly from the retail code, declared minimally.
// No virtual function is declared here (a virtual would make this object emit a vtable): the base is a 4-byte pad.

struct SimObject
{
   char _vptr[4];
   void addToSet(unsigned int set);     // real, swapped simBase.cpp (0x57f9d4)
   void onAdd();                        // real, swapped simBase.cpp (0x57f7a4)
   void onDeleteNotify(SimObject *obj); // real, swapped simBase.cpp (0x57f7bc)
};

struct SimEvent_g { int _p; int type; };
struct SimQuery_g { int type; };
struct SimInputPriorityQuery_g : SimQuery_g { int priority; };

struct SimActionHandler_g : SimObject
{
   void clearNotifies_g(SimObject *obj);      // delinked (0x58af58 or 0x58b3a8), name a guess
   bool handleFrameEnd_g(const SimEvent_g *e); // delinked, name a guess
   void onDeleteNotify(SimObject *obj);
   bool processQuery(SimQuery_g *query);
   void onAdd();
   bool processEvent(const SimEvent_g *event);
};

// 0x58b0a8
void SimActionHandler_g::onAdd()
{
   addToSet(0x19);
   SimObject::onAdd();
}

// 0x58b0c0
void SimActionHandler_g::onDeleteNotify(SimObject *obj)
{
   clearNotifies_g(obj);
   SimObject::onDeleteNotify(obj);
}

// 0x58b0dc
bool SimActionHandler_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x416:
         return handleFrameEnd_g(event);
      default:
         return false;
   }
}

// 0x58b0f0
bool SimActionHandler_g::processQuery(SimQuery_g *query)
{
   if (query->type == 0x409)
   {
      SimInputPriorityQuery_g *q = (SimInputPriorityQuery_g *)query;
      q->priority = 2000;
      return true;
   }
   return false;
}
