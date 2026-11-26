// Reconstruction (Starsiege-only; draft of the 1999 SimCameraSpline source, retail 1.000 0x48ef14-0x49045c; the camera-path classes SimCameraWaypoint,
// SimCameraPathRep and SimCameraPathGroup before it are simCameraWaypoint.cpp). All names are GUESSES, see simCameraSpline_p.h.
//
// File bounds (evidence, camwp 2026-11-22). Start 0x48ef14: the constructor of SimCameraSpline, first user of the vtable 0x6c74dc (the vtable slots 7/8/9/13/18
// are the spline's own; the bases are SimObject). Before it: the three TaggedClass destructors that end the camera-path file (0x48ee9c-0x48ef14).
// The file's data: 0x6c74a4 a global counter (the trail ring, written only by the timer event), then ".dtb" ".dtf" ".sae" (the default arguments of grdBlock.h,
// grdFile.h and simAction.h: C38, the includes below), "spline.sae", "Camera", "trail" (0x6c74a4-0x6c74d0), then the vtable 0x6c74dc.
// End: the Vector<CamSegment> destructor/constructor/resize triple 0x490378/0x4903a8/0x4903c4 (48/28/152 B, the end-block pattern); 0x49045c on is another file's
// code (a terrain-height position coder with 14/22-bit coordinates, SimTerrain::getSurfaceInfo, the functions 0x49045c-0x4909f8), not written here.
// Status (camwp, 2026-11-22): the 13 functions 0x48ef14-0x48f388 are exact (EXACT/CALLS) and the object is WHOLE at 0x48ef14 with _DATA 0x6c74a4 (44 B: the counter,
// the three default-argument literals, "spline.sae", "Camera", "trail"). The gate (tools/check_state --full) was NOT reached for this part: its vtable (emitted
// here, onAdd is the first virtual) reaches processQuery 0x48f368 by name, and tools/swaps.txt places the twin job11 object SimCameraWaypoint_g_48f368.cpp (32 B,
// other names) on the same address: the placement check refuses the overlap (SWAP FAILED ... overlaps), and with the twin line only (processQuery cut out of this
// part) ilink32 reports `Unresolved external SimCameraSpline::processQuery`. The lead drops the twin line and takes this part (the twin names for 0x48f388 and 0x48f5bc,
// SimRenderQueryImage/SimCollisionImageQuery, are wrong: they are the camera query and the transform query of this class, vtable slot 9).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraSpline_p.h"
#include "console.h"
#include <string.h>
#include <m_mul.h>

// inline in the 1999 source (GUESS name): the matrix of an orientation quaternion with a position (used by the timer event and the two queries)
static inline void orientationMatrix(const QuatF &q, const Point3F &p, TMat3F &m)
{
   m.p = p;
   q.makeMatrix(&m);
   m.flags |= RMat3F::Matrix_HasTranslation;
}

// 0x6c74a4 (GUESS name 0.3): ring counter of the trail marks the timer event leaves behind
static int trailCounter = 0;

// 0x48ef14
SimCameraSpline::SimCameraSpline()
{
}

// 0x48ef40 (GUESS name 0.3): follow another path (or none: the camera leaves the set it is in); needs at least two waypoints
void SimCameraSpline::setPath(SimCameraPathRep *p)
{
   if (rep)
      clearNotify(rep);
   rep = p;
   if (!rep)
   {
      removeFromSet(0xc);
      return;
   }
   deleteNotify(rep);
   repWps = &rep->wp;
   if (repWps->size() < 2)
   {
      setPath(0);
      return;
   }
   speed = 0;
   segPos = 0;
   pathPos = 0;
   buildSegments(0);
   unk94 = 0;
   addToSet(0xc);
   lastTime = manager->getCurrentTime();
}

// 0x48efe8 (GUESS name 0.3): loads "spline.sae" and registers it with the manager's object 1 (as Herc::loadSoundAnimEvents 0x49c2e0)
void SimCameraSpline::loadSae()
{
   if (!bool(sae))
      sae = SimResource::get(manager)->load("spline.sae", true);
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae)   /* was soundAnimRegister */;
   }
}

// 0x48f0a4 (GUESS name 0.3)
void SimCameraSpline::unloadSae()
{
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->pop(this, (SimActionMap *)sae)   /* was soundAnimUnregister */;
   }
}

// 0x48f0f8 (slot 13)
bool SimCameraSpline::onAdd()
{
   if (!Parent::onAdd())
      return false;
   rep = 0;
   repWps = 0;
   pos.set(0, 0, 0);
   rot.identity();
   fov = 0.6f;
   addToSet(0x17);
   return true;
}

// 0x48f15c (slot 8)
bool SimCameraSpline::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimActionEventType:
         return onSimActionEvent(event);
      case SimCameraMountEventType:
         return onSimCameraMountEvent(static_cast<const SimCameraMountEvent *>(event));
      case SimCameraRemountEventType:
         return onSimCameraRemountEvent(static_cast<const SimCameraRemountEvent *>(event));
      case SimCameraUnmountEventType:
         return onSimCameraUnmountEvent(static_cast<const SimCameraUnmountEvent *>(event));
      case SimTimerEventType:
         return onSimTimerEvent(static_cast<const SimTimerEvent *>(event));
   }
   return false;
}

// 0x48f1a8
bool SimCameraSpline::onSimActionEvent(const SimEvent *event)
{
   return false;
}

// 0x48f1ac: the script variable "Camera" names this camera; the event's data object is the path to follow
bool SimCameraSpline::onSimCameraMountEvent(const SimCameraMountEvent *event)
{
   Console->setVariable("Camera", getName());
   loadSae();
   setPath(dynamic_cast<SimCameraPathRep *>(event->data));
   return true;
}

// 0x48f204
bool SimCameraSpline::onSimCameraRemountEvent(const SimCameraRemountEvent *event)
{
   setPath(dynamic_cast<SimCameraPathRep *>(event->data));
   return true;
}

// 0x48f240
bool SimCameraSpline::onSimCameraUnmountEvent(const SimCameraUnmountEvent *event)
{
   unloadSae();
   setPath(0);
   return true;
}

// 0x48f258: every tick the speed factor moves 5% towards the waypoint's value, the camera advances and, with the console variable $trail set, leaves a
// marker (SimMarker object) at the camera's position (one in sixteen ticks)
bool SimCameraSpline::onSimTimerEvent(const SimTimerEvent *event)
{
   speed = speed * 0.95f + speedGoal * 0.05f;
   advance();
   if (Console->getBoolVariable("trail", false) && trailCounter == 0)
   {
      SimMarker *trail = new SimMarker;
      manager->registerObject(trail);
      SimObjectTransformEvent ev;
      orientationMatrix(rot, pos, ev.tmat);
      trail->processEvent(&ev);
   }
   trailCounter = (trailCounter + 1) & 15;
   return true;
}

// 0x48f354 (slot 18)
void SimCameraSpline::onDeleteNotify(SimObject *object)
{
   if (object == rep)
      rep = 0;
}

// 0x48f368 (slot 9; the twin job11 line of tools/swaps.txt places the same 32 bytes: this part replaces it, the vtable of this part reaches processQuery by name)
bool SimCameraSpline::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case SimCameraQueryType:
         return onSimCameraQuery(static_cast<SimCameraQuery *>(query));
      case SimObjectTransformQueryType:
         return onSimObjectTransformQuery(static_cast<SimObjectTransformQuery *>(query));
      default:
         return false;
   }
}
