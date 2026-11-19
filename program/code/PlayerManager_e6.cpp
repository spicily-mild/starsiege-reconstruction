// Reconstruction (retail 1.000, 0x4224b8-0x42275c): GameInfoEvent and the two camera-event relay handlers of the Starsiege
// PlayerManager file, as a partial file (one contiguous run of retail functions). Not the 1999 source text.
// Guessed: the member name `info`, the handler names and their class (see PlayerManager_e6.h), the local names.
// Partial-file note: getClass() is written out (IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY); the static `t` stays in the
// delinked part until the file is whole.
#include "PlayerManager_e6.h"

IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(GameInfoEvent)

// retail 0x4224c0: the length is sent as an int and counts the terminator.
void GameInfoEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   int len = strlen(info) + 1;
   bs->write(len);
   bs->write(len, info);
}

// retail 0x42251c
void GameInfoEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   int len;
   bs->read(&len);
   bs->read(len, info);
   address.set(PlayerManagerId);
}

// retail 0x422578: sends a copy of the event to every client (one per ghost manager in GhostManagerSetId, 0x24).
bool PlayerManager_e6::onSimCameraEasyEvent(const SimCameraEasyEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraEasyEvent *ev = new SimCameraEasyEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}

// retail 0x422680: the same for SimCameraOrbitEvent.
bool PlayerManager_e6::onSimCameraOrbitEvent(const SimCameraOrbitEvent *event)
{
   SimSet *set = (SimSet *) manager->findObject(GhostManagerSetId);
   for (int i = 0; i < set->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *) (*set)[i];
      SimCameraOrbitEvent *ev = new SimCameraOrbitEvent;
      *ev = *event;
      ev->flags.set(SimEvent::Guaranteed | SimEvent::Ordered);
      int id = gm->getOwner()->getId();
      ev->address.set(id, id);
      manager->postCurrentEvent(ev);
   }
   return true;
}
