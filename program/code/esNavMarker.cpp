// Reconstruction (Starsiege-only; draft of the first of three 1999 files in retail 1.000 0x4882f0-0x489a10: ESNavMarker and ESNavMarkerEvent;
// the second file, Footprints, is esNavMarkerFp.cpp from 0x489a10). Every name is a GUESS (see esNavMarker_p.h).
// Bounds (evidence, navm 2026-11-22): 0x4882e8 is slot 2 of TaggedClass<ESDropPointGroup> (8 B: the previous file's end block), so the file opens
// at 0x4882f0 with a copy of the Axis/Timer helper set (0x4882f0-0x48840c: Timer::getElapsed/reset callers; not written, the delinker keeps it
// from retail), as the vehicle files B/C open. 0x48840c is the ESNavMarker constructor (first user of the vtable 0x6c6d60). The file's own end:
// the static initialiser/destructor of the two registration objects (0x4896a0 / 0x489730: ESNavMarker::t 0x6c6b80 with the tag 'ESNM' and 0x106,
// ESNavMarkerEvent::t 0x6c6c18 with 0x46b), the type descriptors (0x48974c-0x4898e0), the TaggedClass create/dump/initFields thunks
// (0x489974-0x4899b8), the inline virtual getDefaultShape (0x4899b8: returns 0x55d16) which, like the Tank file A's four inline virtuals, comes
// last but one, and the two deleting destructors of the TaggedClass objects (0x4899c0, 0x4899e8). 0x489a10 starts the Footprints file (SimContainer
// descendant, its constructor is the first user of the vtable 0x6c6e98). Data 0x6c6b74-0x6c6e34 + the vtables.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include <string.h>
#include <m_mul.h>
#include <m_dot.h>

Int32 ESNavMarker::version = 4;          // 0x6c6b74
bool ESNavMarker::editing = false;       // 0x6c6b78
int  ESNavMarkerEvent::lastMarkerId = -1;   // 0x6c6b7c
Persistent::TaggedClass<ESNavMarker> ESNavMarker::t(FOURCC('E','S','N','M'), 0x106);   // 0x6c6b80 (static initialiser 0x4896a0 makes both t objects)
Persistent::TaggedClass<ESNavMarkerEvent> ESNavMarkerEvent::t(ESNavMarkerEventType);   // 0x6c6c18

// 0x48840c
ESNavMarker::ESNavMarker()
{
   navType = 0xf0;
   teamMask = 0xf;
   markerId = -1;
   label[0] = 0;
   name = 0;
   nameTag = 0;
   dirty = true;
   enabled = true;
   lastTime = 0;
   netFlags.set(0x140);
}

// 0x48846c (slot 7)
ESNavMarker::~ESNavMarker()
{
}

// 0x4884c4 (slot 13): joins the manager's marker list (SimSet 0x277, made by the first marker), numbered after the last one
bool ESNavMarker::onAdd()
{
   if (!SimMarker::onAdd())
      return false;
   type = 0x80000;
   SimSet *set = static_cast<SimSet *>(manager->findObject(ESNavMarkerSetId));
   if (!set)
   {
      set = new SimSet(false);
      set->setId(ESNavMarkerSetId);
      set->setStable(true);
      manager->addObject(set);
      markerId = 0;
   }
   else if (set->size())
      markerId = static_cast<ESNavMarker *>((*set)[set->size() - 1])->markerId + 1;
   else
      markerId = 0;
   set->addObject(this);
   ghostsOn();
   if (manager->isServer())
      shapeOff();
   else
      shapeOn();
   return true;
}

// 0x4885a0 (slot 14)
void ESNavMarker::onRemove()
{
   SimMarker::onRemove();
}

// 0x4885a8 (GUESS 0.3): advance the shape's thread by the time since the last call and set its direction (forward or backward)
void ESNavMarker::sub_4885a8(bool on)
{
   inst->getThread(0)->AdvanceTime(manager->getCurrentTime() - lastTime);
   inst->getThread(0)->setTimeScale(on ? 1.0f : -1.0f);
   lastTime = manager->getCurrentTime();
}

// 0x48861c (slot 52): the marker's shape is translucent, with one running thread
void ESNavMarker::shapeOn()
{
   SimMarker::shapeOn();
   TS::Material *mat = const_cast<TS::Material *>(&inst->getMaterialList().getMaterial(0));
   mat->fParams.fFlags |= TS::Material::TextureTransparent;
   GFXBitmap *bmp = const_cast<GFXBitmap *>(mat->getTextureMap());
   bmp->attribute |= BMA_TRANSPARENT;
   mat->resolveRender();
   inst->CreateThread();
   inst->getThread(0)->setTimeScale(-1.0f);
   image.itype = SimRenderImage::Translucent;
}

inline float navRatio(float limit, float d)
{
   if (limit < d)
      return limit / d;
   return 1.0f;
}

// 0x48868c (slot 48; DIFF, stop rule: 1012 B like retail, 83-93% by variants; what differs is register allocation (the thread pointer of the
// AdvanceTime call, the camera pointer, `&transform + 0x28` kept in esi) and a second 1.0f constant pool entry (0x488a7c) that no spelling of the
// final `sortValue` expression reproduces): the marker spins (angle = the manager's time) about the surface normal under it (found by a line of sight once, after
// every change of the marker), its shape thread runs; the sort value shrinks for markers beyond the camera's near distance (retail reads +0x1a4, Camera::fNearDist in our header). Disabled markers
// and a thread at position ~0 are not rendered; without the HUD manager's member (+0x270) nothing is.
inline bool navNear(float a, float b)
{
   float d = a - b;
   return d * d < 0.0001f;
}

bool ESNavMarker::onSimRenderQueryImage(SimRenderQueryImage *query)
{
   if (editing)
   {
      inst->getThread(0)->setTimeScale(1.0f);
      inst->getThread(0)->AdvancePosition(1.0f);
      lastTime = manager->getCurrentTime();
   }
   else
   {
      if (!enabled || navNear(inst->getThread(0)->getPosition(), 0.0f))
         return false;
      SimGui::HudManager *hm = dynamic_cast<SimGui::HudManager *>(manager->findObject(HudManagerId));
      if (!hm || !hm->player)
         return false;
   }
   if (dirty)
   {
      SimContainerQuery cq;
      cq.box.fMin = cq.box.fMax = getTransform().p;
      cq.box.fMin.z -= 1.0f;
      cq.box.fMax.z += 10.0f;
      cq.mask = 6;
      SimContainer *root = 0;
      root = findObject(manager, 7, root);
      SimCollisionInfo info;
      Point3F up;
      if (root->findLOS(cq, &info, SimCollisionImageQuery::High))
         m_mul(info.surfaces[0].normal, info.surfaces.tWorld, &up);
      else
         up.set(0, 0, 1);
      Point3F fwd(0, 1, 0);
      Point3F right;
      m_cross(fwd, up, &right);
      float len = right.len();
      float scale = 1.0f / len;
      right.x *= scale;
      right.y *= scale;
      right.z *= scale;
      Point3F third;
      m_cross(up, right, &third);
      rot.setRow(0, right);
      rot.setRow(1, third);
      rot.setRow(2, up);
      dirty = false;
   }
   TMat3F &tm = transform;
   float angle = manager->getCurrentTime() * 1.0f;
   EulerF spin;
   spin.x = 0;
   spin.y = 0;
   spin.z = angle;
   RMat3F spinMat;
   spin.makeMatrix(&spinMat);
   m_mul(spinMat, rot, &tm);
   inst->getThread(0)->AdvanceTime(manager->getCurrentTime() - lastTime);
   lastTime = manager->getCurrentTime();
   inst->animate();
   float nearD = query->renderContext->getCamera()->getNearDist();
   Point3F camPos;
   m_mul(tm.p, query->renderContext->getCamera()->getTWC(), &camPos);
   image.sortValue = navRatio(nearD, camPos.y);
   return SimMarker::onSimRenderQueryImage(query);
}

// 0x488a80 (slot 8)
bool ESNavMarker::processEvent(const SimEvent *event)
{
   if (event->type == SimObjectTransformEventType)
      dirty = true;
   return SimMarker::processEvent(event);
}

// 0x488a98 (GUESS 0.4): the index in the list of the marker with this id (the ids rise with the index; ids can have gaps), -1 if none
int ESNavMarker::indexOfId(int id, SimSet *set)
{
   if (!set || id < 0)
      return -1;
   int i = id;
   int n = set->size();
   if (n <= id)
      i = n - 1;
   if (id == static_cast<ESNavMarker *>((*set)[i])->markerId)
      return i;
   if (static_cast<ESNavMarker *>((*set)[i])->markerId > id)
   {
      do
      {
         if (--i < 0)
            break;
      } while (id < static_cast<ESNavMarker *>((*set)[i])->markerId);
      if (i >= 0)
         if (id == static_cast<ESNavMarker *>((*set)[i])->markerId)
            return i;
      return -1;
   }
   return -1;
}

// 0x488b1c (GUESS 0.4): the enabled marker with this id, or 0
ESNavMarker *ESNavMarker::findEnabled(int id, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   int i = indexOfId(id, set);
   if (i == -1 || !static_cast<ESNavMarker *>((*set)[i])->enabled)
      return 0;
   return static_cast<ESNavMarker *>((*set)[i]);
}

// the test at the head of 0x488bd0 (retail copies both arguments to the stack; inline in the 1999 source, GUESS name 0.3): both are teams and allied
inline bool navAllied(unsigned char a, unsigned char b)
{
   if (!a || !b)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// 0x488b60 (new function start, found by navm; GUESS 0.4): the marker of the list with this object name (case-sensitive), or 0
SimObject *ESNavMarker::findByName(const char *objName, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   if (!set || !objName)
      return 0;
   for (SimSet::iterator it = set->begin(); it != set->end(); it++)
   {
      SimObject *o = *it;
      if (!strcmp(o->getName(), objName))
         return o;
   }
   return 0;
}

// 0x488bd0 (GUESS 0.2): true when the marker is NOT the one named after the local vehicle ("<prefix>:<name>" label; the prefix is the tag 0x2003e)
bool ESNavMarker::sub_488bd0(unsigned char team, SimManager *m)
{
   if (hudExtra || team != teamMask || !navAllied(team, team))
      return false;
   PlayerPacketStreamClient *pm = static_cast<PlayerPacketStreamClient *>(m->findObject(PlayerPacketStreamClientId));
   if (!pm)
      return false;
   Vehicle *v = pm->vehicle;
   if (!v)
      return false;
   const char *prefix = SimTagDictionary::getString(m, 0x2003e);
   unsigned prefixLen = strlen(prefix) + 1;
   const char *n = name;
   if (prefixLen > strlen(n))
      return false;
   return strcmp((const char *)v->sub_46fca4(team), n + prefixLen) != 0;
}

// 0x488cb0 (GUESS 0.3, stop rule: layout of the loop differs, see prevId): the id of the next enabled marker of the team after id (wrapping round; -1 starts at the first), skipping the one named
// after the local vehicle; 0 without a list, -1 for an empty one, id itself when none qualifies
int ESNavMarker::nextId(int id, unsigned char team, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   if (!set)
      return 0;
   int count = set->size();
   if (count == 0)
      return -1;
   int start;
   if (id < 0)
      start = 0;
   else
      start = (indexOfId(id, set) + 1) % count;
   int i = start;
   do
   {
      if (!((static_cast<ESNavMarker *>((*set)[i])->teamMask & team) && static_cast<ESNavMarker *>((*set)[i])->enabled &&
          !static_cast<ESNavMarker *>((*set)[i])->sub_488bd0(team, m)))
      {
         i = (i + 1) % count;
         continue;
      }
      return static_cast<ESNavMarker *>((*set)[i])->markerId;
   } while (i != start);
   return id;
}

// 0x488d7c (GUESS 0.3): as nextId, backwards. Stop rule (navm): retail's loop is laid out increment-first (the body is entered by a jump and
// falls back to the increment: `jmp body; step: i = (i+k)%count; cmp i,start; jne body; return id; body: ...`) and keeps only the set,
// the count and i in registers (start on the stack); no spelling tried (do-while, for(;;), continue, the permuter) gives that layout.
int ESNavMarker::prevId(int id, unsigned char team, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   if (!set)
      return 0;
   int count = set->size();
   if (count == 0)
      return -1;
   int start;
   if (id < 0)
      start = count - 1;
   else
      start = (indexOfId(id, set) + count - 1) % count;
   int i = start;
   do
   {
      if (!((static_cast<ESNavMarker *>((*set)[i])->teamMask & team) && static_cast<ESNavMarker *>((*set)[i])->enabled &&
            !static_cast<ESNavMarker *>((*set)[i])->sub_488bd0(team, m)))
      {
         i = (count - 1 + i) % count;
         continue;
      }
      return static_cast<ESNavMarker *>((*set)[i])->markerId;
   } while (i != start);
   return id;
}

// 0x488e48 (the old table calls it Vehicle::onESNavMarkerEvent; it is a member of the marker: GUESS 0.3)
void ESNavMarker::setEnabled(bool on)
{
   enabled = on;
   setMaskBits(0xffffffff);
}

// 0x488e58 (GUESS 0.4)
void ESNavMarker::setLabel(const char *text)
{
   if (strlen(text) < 0x50)
      strcpy(label, text);
   else
   {
      int i;
      for (i = 0; i < 0x4f; i++)
         label[i] = text[i];
      label[i] = 0;
   }
   name = label;
   setMaskBits(0xffffffff);
}

// 0x488ed0
void ESNavMarker::setNavType(unsigned char v)
{
   navType = v;
   setMaskBits(0xffffffff);
}

// 0x488ee0
void ESNavMarker::setTeamMask(unsigned char v)
{
   teamMask = v;
   setMaskBits(0xffffffff);
}

// 0x488ef0 (slot 50): the mission editor switching on shows the (server) markers
bool ESNavMarker::onSimEditEvent(const SimEditEvent *event)
{
   if (event->editorId == SimMissionEditorId)
   {
      if (event->state)
      {
         editing = true;
         ghostsOn();
         shapeOn();
      }
      else
         editing = false;
      return true;
   }
   return false;
}

// 0x488f2c (slot 11)
void ESNavMarker::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Bool listDef;
   insp->read(IDNAV_TAG, &listDef, "IDNAV_*", nameTag);
   name = SimTagDictionary::getString(nameTag);
   Int32 kind;
   insp->read(IDNAV_KIND, kind);
   navType = sub_419514(kind);
   Int32 sel;
   insp->read(IDNAV_TEAM, sel);
   if (sel >= 0 && sel < 4)
      teamMask = (sel >= 0 && sel < 4) ? 1 << sel : 0;
   else
      teamMask = 0xf;
   insp->read(IDNAV_ENABLED, enabled);
   dirty = true;
}

// 0x48904c (slot 12)
void ESNavMarker::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(IDNAV_TAG, true, "IDNAV_*", nameTag);
   insp->write(IDNAV_KIND, (Int32)sub_4194c4(sub_419534(navType)));
   Int32 sel = teamMask;
   if (teamMask == 0xf)
      sel = -1;
   insp->write(IDNAV_TEAM, sel);
   insp->write(IDNAV_ENABLED, (Bool)enabled);
}

// 0x489138 (slot 5)
Persistent::AbstractTaggedClass *ESNavMarker::getClass()
{
   return &t;
}

// 0x489140 (slot 25)
DWORD ESNavMarker::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   stream->writeString(name);
   stream->write(navType);
   stream->writeInt(teamMask, 4);
   stream->writeFlag(enabled);
   return Parent::packUpdate(gm, mask, stream);
}

// 0x4891b4 (slot 26)
void ESNavMarker::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   dirty = true;
   stream->readString(label);
   name = label;
   stream->read(&navType);
   teamMask = stream->readInt(4);
   enabled = stream->readFlag();
   Parent::unpackUpdate(gm, stream);
}

// 0x489250 (slot 0)
Persistent::Base::Error ESNavMarker::read(StreamIO &sio, int a, int b)
{
   Persistent::Base::Error err = Parent::read(sio, a, b);
   if (err != Ok)
      return err;
   sio.read(&navType);
   int ver;
   if (navType == 'c')
   {
      sio.read(&ver);
      sio.read(&navType);
      if (ver < 4)
         navType = sub_4194f0(navType);
   }
   else
      ver = 1;
   sio.read(&teamMask);
   if (ver < 3)
   {
      int n;
      sio.read(&n);
      if (n > 1)
         sio.read(n, &name);
   }
   else
      sio.read(&nameTag);
   name = SimTagDictionary::getString(nameTag);
   if (ver >= 2)
      sio.read(1, &enabled);
   else
      enabled = true;
   dirty = true;
   return (sio.getStatus() == STRM_OK) ? Ok : ReadError;
}

// 0x489388 (slot 1): the first byte is 'c' (the old format wrote the kind there), then the version
Persistent::Base::Error ESNavMarker::write(StreamIO &sio, int a, int b)
{
   Persistent::Base::Error err = Parent::write(sio, a, b);
   if (err != Ok)
      return err;
   unsigned saved = navType;
   navType = 'c';
   sio.write(navType);
   navType = saved;
   Int32 ver = version;
   sio.write(ver);
   sio.write(navType);
   sio.write(teamMask);
   sio.write(nameTag);
   sio.write(1, &enabled);
   return (sio.getStatus() == STRM_OK) ? Ok : WriteError;
}

// ---- ESNavMarkerEvent ----------------------------------------------------------------------------------------

// 0x48946c (slot 5)
Persistent::AbstractTaggedClass *ESNavMarkerEvent::getClass()
{
   return &t;
}

// 0x489474
void ESNavMarkerEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   int gi = ps->getGhostManager()->getGhostIndex(marker);
   if (bs->writeFlag(gi != -1))
      bs->writeInt(gi, 10);
   bs->writeFlag(enabled);
}

// 0x4894c4
void ESNavMarkerEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   Net::GhostManager *gm = ps->getGhostManager();
   marker = 0;
   if (bs->readFlag())
   {
      int idx = bs->readInt(10);
      marker = dynamic_cast<ESNavMarker *>(gm->resolveGhost(idx));
   }
   enabled = bs->readFlag();
   Vehicle *v = dynamic_cast<PlayerPacketStreamClient *>(manager->findObject(PlayerPacketStreamClientId))->vehicle;
   if (v)
      address.set(v->getId(), 0);
   else
      lastMarkerId = marker ? marker->markerId : -1;
}

// 0x489610 (GUESS 0.3; called once, from the vehicle file at 0x469520): posts the event to an object
void ESNavMarkerEvent::post(SimObject *to, ESNavMarker *mk, int *managerId, bool on)
{
   ESNavMarkerEvent *ev = new ESNavMarkerEvent;
   ev->enabled = on;
   ev->marker = mk;
   ev->address.set(*managerId, *managerId);
   to->postCurrentEvent(ev);
}
