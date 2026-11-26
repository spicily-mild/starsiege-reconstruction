// Reconstruction (partial file 5, DropPod file; retail 1.000 0x4adfbc-0x4adfd4: onDeleteNotify, one function). See fearPlugin_p3.cpp.
#include "fearPlugin_p.h"

void DropPod::onDeleteNotify(SimObject *obj)
{
   if (obj == polledSet)
      polledSet = NULL;
   SimNetObject::onDeleteNotify(obj);
}
