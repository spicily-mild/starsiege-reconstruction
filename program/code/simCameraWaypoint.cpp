// Reconstruction (Starsiege-only; draft of a 1999 camera-path source, retail 1.000 0x48d53c-0x48ef14 (part A); its fourth class SimCameraSpline
// follows at 0x48ef14). All member names are GUESSES, see simCameraWaypoint_p.h.
//
// File bounds (evidence, camwp 2026-11-22). Start: 0x48d53c/0x48d544/0x48d54c are three 8-byte vtable-slot-5 functions (each returns the address of the class's
// registration object 0x6c7034/0x6c70cc/0x6c7164): getClass of SimCameraPathRep, SimCameraWaypoint and SimCameraPathGroup, in the order of the three
// IMPLEMENT_PERSISTENT_TAGS lines; the SimCameraFly file before it ends with its own end block (0x48cea4-0x48d53c is SimCameraFly code, not written
// here). Then the SimCameraWaypoint constructor 0x48d554 (first vtable user, 0x6c73d0) and the class's code up to read/write (0x48dd7c/0x48ddd4), the
// SimCameraPathRep constructor/destructor 0x48de2c/0x48de64 and its functions, the SimCameraPathGroup constructor 0x48e78c, addObject/removeObject.
// End: the static initialiser/destructor of the three registration objects (0x48e884/0x48e95c), the type descriptors (0x48e984-0x48eaa0: PathGroup,
// PathRep, Waypoint), the Vector<CamWaypoint> ctor/resize (0x48ead0/0x48eaec), the implicit destructors, the TaggedClass create/dump/initFields functions
// and the inline virtual getDefaultShape of the waypoint (0x48ee94, returns 0xf424e), three TaggedClass destructors (0x48ee9c-0x48ef14). SimCameraSpline
// (a SimObject, constructor 0x48ef14 = first user of vtable 0x6c74dc) starts the next file.
// Status (camwp, 2026-11-22): all 35 functions of the file are exact (port_file EXACT/CALLS) and the object is WHOLE at 0x48d53c with _DATA 0x6c7034 (the 22
// generated functions of the end block, the three registration objects' initialiser/destructor and the TaggedClass/Vector code, come out identical);
// tools/check_state --full ALL CHECKS PASSED with the line `simCameraWaypoint.cpp 48d53c 6c7034`.
// Spellings that mattered: dynamic_cast<SimCameraPathGroup *>(getGroup()) (a local copy of `group` gives other registers); `isGhost() == false` (the
// double bool conversion); Point3F::operator== (`*cur == p->pos`, the IsEqual shape) in nextTo/prevTo/indexOf, with `if (n == 0) return wp.begin();
// return p;`; Vector::push_back in unpackUpdate; `int version = 1; sio.write(version);` in SimCameraPathRep::write (StreamIO::write(Int32) inline: the
// by-value parameter); the switch of processEvent with the cases in the order of the bodies; `const QuatF &q = w->rot;` in setWaypoint; `v.set(..)` and
// the declaration order of the vector locals in onSimMessageEvent; the file must not include simGame.h (simAction.h would add the literal ".sae" that
// retail's first file does not have, C38).
#include "simCameraWaypoint_p.h"
#include "console.h"
#include "netGhostManager.h"
#include <string.h>
#include <tString.h>
#include <stdio.h>
#include <stdlib.h>
#include "simTagDictionary.h"

// retail 0x6c7034, 0x6c70cc, 0x6c7164: the registration objects (static initialiser 0x48e884, destructor 0x48e95c)
Persistent::AbstractTaggedClass *SimCameraPathRep::getClass() { return &t; }                // 0x48d53c (slot 5)
Persistent::TaggedClass<SimCameraPathRep> SimCameraPathRep::t(FOURCC('S','C','P','R'), 0x10d);
Persistent::AbstractTaggedClass *SimCameraWaypoint::getClass() { return &t; }               // 0x48d544 (slot 5)
Persistent::TaggedClass<SimCameraWaypoint> SimCameraWaypoint::t(FOURCC('S','C','P','W'), 0x10f);
Persistent::AbstractTaggedClass *SimCameraPathGroup::getClass() { return &t; }              // 0x48d54c (slot 5)
Persistent::TaggedClass<SimCameraPathGroup> SimCameraPathGroup::t(FOURCC('S','C','P','G'), 0x10e);

// 0x48d554
SimCameraWaypoint::SimCameraWaypoint()
{
   fov = 0.6f;
   speed = 20.0f;
   unk19c = 0;
}

// 0x48d584 (GUESS name 0.3): the path group above rebuilds its path rep
void SimCameraWaypoint::updatePath()
{
   SimCameraPathGroup *g = dynamic_cast<SimCameraPathGroup *>(getGroup());
   if (g)
      g->rebuildRep();
}

// 0x48d5b8 (slot 8)
bool SimCameraWaypoint::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimObjectTransformEventType:
         return onSimObjectTransformEvent(static_cast<const SimObjectTransformEvent *>(event));
      case SimMessageEventType:
         return onSimMessageEvent(static_cast<const SimMessageEvent *>(event));
      default:
         return Parent::processEvent(event);
   }
}

// 0x48d5e0 (slot 51)
bool SimCameraWaypoint::onSimObjectTransformEvent(const SimObjectTransformEvent *event)
{
   Parent::onSimObjectTransformEvent(event);
   updatePath();
   return true;
}

// 0x48d5f8 (GUESS name 0.3): the two inspector buttons 0x61b4a / 0x61b4b turn the waypoint by 90 degrees about the direction to the next one
bool SimCameraWaypoint::onSimMessageEvent(const SimMessageEvent *event)
{
   if (event->message == CAMWP_ID_BTN_A || event->message == CAMWP_ID_BTN_B)
   {
      Point3F dir;
      Point3F v;
      Point3F c;
      if (!getDirection(&dir))
         return true;
      TMat3F m = getTransform();
      if (event->message == CAMWP_ID_BTN_A)
      {
         v.set(dir.y, -dir.x, dir.z);
         m_cross(v, dir, &c);
         m.setRow(0, v);
         m.setRow(1, dir);
         m.setRow(2, c);
      }
      else
      {
         v.set(-dir.y, dir.x, dir.z);
         m_cross(dir, v, &c);
         m.setRow(0, dir);
         m.setRow(1, v);
         m.setRow(2, c);
      }
      setPosition(m, 0, true);
      setMaskBits(Moved);
      updatePath();
   }
   else
      return Parent::processEvent(event);
   return true;
}

// 0x48d804 (GUESS name 0.3): unit direction from the previous to the next waypoint of the path (the group's path rep finds them by position)
bool SimCameraWaypoint::getDirection(Point3F *dir)
{
   SimCameraPathGroup *g = dynamic_cast<SimCameraPathGroup *>(getGroup());
   if (!g)
      return false;
   SimCameraPathRep *rep = 0;
   for (SimSet::iterator it = g->begin(); it != g->end() && !rep; it++)
      rep = dynamic_cast<SimCameraPathRep *>(*it);
   if (!rep)
      return false;
   CamWaypoint here;
   getWaypoint(&here);
   CamWaypoint *prev = rep->prevTo(&here.pos);
   CamWaypoint *next = rep->nextTo(&here.pos);
   dir->x = (-prev->pos.x + next->pos.x) * 0.5f;
   dir->y = (-prev->pos.y + next->pos.y) * 0.5f;
   dir->z = (-prev->pos.z + next->pos.z) * 0.5f;
   dir->normalize(1.0f);
   return true;
}

// 0x48d930 (GUESS name 0.3): the waypoint as a path point: position, orientation (the matrix made orthonormal first) and the two values
void SimCameraWaypoint::getWaypoint(CamWaypoint *w)
{
   TMat3F m = getTransform();
   m.normalize();
   w->rot.set(m);
   w->pos = m.p;
   w->fov = fov;
   w->speed = speed;
}

// 0x48db18 (GUESS name 0.3): the other way round
void SimCameraWaypoint::setWaypoint(const CamWaypoint *w)
{
   fov = w->fov;
   speed = w->speed;
   const QuatF &q = w->rot;
   TMat3F m;
   m.p = w->pos;
   q.makeMatrix(&m);
   m.flags |= RMat3F::Matrix_HasTranslation;
   setPosition(m, 0, true);
   updatePath();
}

// 0x48dba0 (slot 11): the angle is edited in degrees (10..170) and kept as radians over two
void SimCameraWaypoint::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(CAMWP_ID_FOV, fov);
   insp->read(CAMWP_ID_SPEED, speed);
   insp->readActionButton(CAMWP_ID_BTN_A, 0, 0);
   insp->readActionButton(CAMWP_ID_BTN_B, 0, 0);
   fov = max(min(fov, 170.0f), 10.0f);
   fov = fov * 3.141592653589793 * 0.002777777777777778;
   speed = max(1e-6f, speed);
   updatePath();
}

// 0x48dcb4 (slot 12)
void SimCameraWaypoint::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   float f = fov * 360.0f * 0.3183098861837907;
   insp->write(CAMWP_ID_FOV, f);
   insp->write(CAMWP_ID_SPEED, speed);
   insp->writeActionButton(CAMWP_ID_BTN_A, this, CAMWP_ID_BTN_A);
   insp->writeActionButton(CAMWP_ID_BTN_B, this, CAMWP_ID_BTN_B);
}

// 0x48dd7c (slot 0)
Persistent::Base::Error SimCameraWaypoint::read(StreamIO &sio, int a, int b)
{
   Persistent::Base::Error error = Parent::read(sio, a, b);
   if (error != Persistent::Base::Ok)
      return error;
   CamWaypoint w;
   sio.read(sizeof(w), &w);
   setWaypoint(&w);
   return (sio.getStatus() == STRM_OK) ? Ok : ReadError;
}

// 0x48ddd4 (slot 1)
Persistent::Base::Error SimCameraWaypoint::write(StreamIO &sio, int a, int b)
{
   Persistent::Base::Error error = Parent::write(sio, a, b);
   if (error != Persistent::Base::Ok)
      return error;
   CamWaypoint w;
   getWaypoint(&w);
   sio.write(sizeof(w), &w);
   return (sio.getStatus() == STRM_OK) ? Ok : WriteError;
}

// 0x48de2c
SimCameraPathRep::SimCameraPathRep()
{
   netFlags.set(ScopeAlways);
   netFlags.set(Ghostable);
   pathName = 0;
}

// 0x48de64 (slot 7)
SimCameraPathRep::~SimCameraPathRep()
{
   delete [] pathName;
}

// 0x48deac (GUESS name 0.3): the waypoint after the one at the given position (wrapping round); the first one for no position
CamWaypoint *SimCameraPathRep::nextTo(const Point3F *cur)
{
   int n = wp.size();
   CamWaypoint *p;
   if (n == 0)
      return 0;
   if (!cur)
      return wp.begin();
   p = wp.begin();
   for (; n != 0; n--)
   {
      bool same = *cur == p->pos;
      p++;
      if (p == wp.end())
         p = wp.begin();
      if (same)
         break;
   }
   if (n == 0)
      return wp.begin();
   return p;
}

// 0x48dfec (GUESS name 0.3): the waypoint before the one at the given position
CamWaypoint *SimCameraPathRep::prevTo(const Point3F *cur)
{
   int n = wp.size();
   CamWaypoint *p;
   if (n == 0)
      return 0;
   if (!cur)
      return wp.begin();
   p = wp.begin();
   for (; n != 0; n--)
   {
      bool same = *cur == p->pos;
      if (p == wp.begin())
         p = wp.end() - 1;
      else
         p--;
      if (same)
         break;
   }
   if (n == 0)
      return wp.begin();
   return p;
}

// 0x48e120 (GUESS name 0.3): index of the waypoint before the one at the given position
int SimCameraPathRep::indexOf(const Point3F *cur)
{
   int n = wp.size();
   CamWaypoint *p;
   if (n == 0 || !cur)
      return 0;
   p = wp.begin();
   for (; n != 0; n--)
   {
      bool same = *cur == p->pos;
      if (p == wp.begin())
         p = wp.end() - 1;
      else
         p--;
      if (same)
         break;
   }
   if (n == 0)
      p = wp.begin();
   return p - wp.begin();
}

// 0x48e254 (slot 15)
void SimCameraPathRep::onGroupAdd()
{
   Parent::onGroupAdd();
   if (pathName)
      assignName(pathName);
   rebuild();
}

// 0x48e27c (GUESS name 0.3): collects the waypoints of the group into the path (not on a ghost)
void SimCameraPathRep::rebuild()
{
   if (isGhost() == false)
   {
      wp.clear();
      SimCameraPathGroup *g = dynamic_cast<SimCameraPathGroup *>(getGroup());
      if (g)
      {
         for (SimSet::iterator it = g->begin(); it != g->end(); it++)
         {
            SimCameraWaypoint *w = dynamic_cast<SimCameraWaypoint *>(*it);
            if (w)
            {
               wp.increment();
               w->getWaypoint(&wp.last());
            }
         }
      }
      setMaskBits(2);
   }
}

// 0x48e358 (slot 17)
void SimCameraPathRep::onNameChange(const char *name)
{
   pathName = strnew(name);
   setMaskBits(1);
}

// 0x48e3b4 (slot 8; twin job06)
bool SimCameraPathRep::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x473:
         return fireWaypoint(event);
   }
   return SimObject::processEvent(event);
}

// 0x48e3cc (GUESS name 0.3): calls the script function "<path name>::camera::waypoint<n>" or "camera::waypoint<n>" with the path's id (server only)
bool SimCameraPathRep::fireWaypoint(const SimEvent *event)
{
   if (!manager->isServer())
      return true;
   char *fn = 0;
   char idbuf[8];
   char fn1[256];
   char fn2[256];
   sprintf(fn2, "camera::waypoint%d", ((const CamWaypointEvent *)event)->index);
   if (pathName)
   {
      strcpy(fn1, pathName);
      strcat(fn1, "::");
      strcat(fn1, fn2);
      if (Console->isFunction(fn1))
         fn = fn1;
   }
   if (!fn)
   {
      if (Console->isFunction(fn2))
         fn = fn2;
   }
   if (fn)
   {
      itoa(getId(), idbuf, 10);
      return Console->executef(2, fn, idbuf) != 0;
   }
   return true;
}

// 0x48e4d4 (slot 25)
DWORD SimCameraPathRep::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   stream->writeInt(getId(), 32);
   if (mask & 2)
   {
      for (CamWaypoint *p = wp.begin(); p != wp.end(); p++)
      {
         stream->writeFlag(true);
         stream->write(sizeof(CamWaypoint), p);
      }
   }
   stream->writeFlag(false);
   if (pathName && *pathName && (mask & 1))
   {
      stream->writeFlag(true);
      stream->writeString(pathName);
      return 0;
   }
   stream->writeFlag(false);
   return mask & 1;
}

// 0x48e58c (slot 26)
void SimCameraPathRep::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   wp.clear();
   pathId = stream->readInt(32);
   while (stream->readFlag())
   {
      CamWaypoint w;
      stream->read(sizeof(CamWaypoint), &w);
      wp.push_back(w);
   }
   if (stream->readFlag())
   {
      char name[256];
      stream->readString(name);
      if (group)
         assignName(name);
      else
         pathName = strnew(name);
   }
}

// 0x48e6e4 (slot 11), 0x48e6e8 (slot 12): empty
void SimCameraPathRep::inspectRead(Inspect *insp)
{
}

void SimCameraPathRep::inspectWrite(Inspect *insp)
{
}

// 0x48e6ec (slot 0)
Persistent::Base::Error SimCameraPathRep::read(StreamIO &sio, int a, int b)
{
   int version;
   Persistent::Base::Error error = SimNetObject::read(sio, a, b);
   if (error != Persistent::Base::Ok)
      return error;
   sio.read(4, &version);
   return (sio.getStatus() == STRM_OK) ? Ok : ReadError;
}

// 0x48e738 (slot 1)
Persistent::Base::Error SimCameraPathRep::write(StreamIO &sio, int a, int b)
{
   Persistent::Base::Error error = SimNetObject::write(sio, a, b);
   if (error != Persistent::Base::Ok)
      return error;
   int version = 1;
   sio.write(version);
   return (sio.getStatus() == STRM_OK) ? Ok : WriteError;
}

// 0x48e78c
SimCameraPathGroup::SimCameraPathGroup()
{
   stable = true;
   pathRep = 0;
}

// 0x48e7ac (slot 23)
SimObject *SimCameraPathGroup::addObject(SimObject *obj)
{
   SimCameraPathRep *rep = dynamic_cast<SimCameraPathRep *>(obj);
   if (rep)
   {
      if (!pathRep)
         pathRep = rep;
      else
      {
         MessageBox(0, SimTagDictionary::getString(manager, 0x2003c), SimTagDictionary::getString(manager, 0x1fbde), MB_TASKMODAL | MB_ICONHAND);
         return 0;
      }
   }
   SimGroup::addObject(obj);
   if (dynamic_cast<SimCameraWaypoint *>(obj))
      rebuildRep();
   return obj;
}

// 0x48e848 (slot 24)
void SimCameraPathGroup::removeObject(SimObject *obj)
{
   if (obj == pathRep)
      pathRep = 0;
   else if (pathRep)
      pathRep->rebuild();
   SimGroup::removeObject(obj);
}

// 0x48e874 (GUESS name 0.3)
void SimCameraPathGroup::rebuildRep()
{
   if (pathRep)
      pathRep->rebuild();
}
