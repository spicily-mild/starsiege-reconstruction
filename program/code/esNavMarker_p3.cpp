// Reconstruction (partial file p3 of esNavMarker.cpp, retail 1.000 0x488e48-0x489a10: the tail of the file): the ESNavMarker setters, onSimEditEvent,
// inspectRead/Write, getClass, pack/unpackUpdate, read, write, then ESNavMarkerEvent (getClass, pack, unpack, post), the statics and the two
// registration objects. It owns all of the file's literals (".dtb .dtf .sae", "IDNAV_*" twice, "%8d %s\n" twice from the TaggedClass dump thunks).
// See esNavMarker.cpp for the file bounds and evidence, esNavMarker_p.h for the layout. Names are GUESSES.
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
