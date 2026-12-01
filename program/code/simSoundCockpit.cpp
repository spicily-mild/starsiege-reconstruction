// Reconstruction (retail 1.000), Starsiege-only: SimSoundCockpit (a SimObject with two ints, persisted with tag 0x105). Names GUESSES (simSoundCockpit_p.h).
// FILE BOUNDS (evidence): start 0x54ee10 = the constructor, first user of vtable 0x6e7494; the header helper set 0x54ed1c-0x54ee10 before it is its own
// swapped file (helperSet_54ed1c.cpp). End: 0x54f100 (the TaggedClass create function), 0x54f11c dump, 0x54f138 initPersistFields and 0x54f140
// deleting destructor are the communal Persistent::TaggedClass<SimSoundCockpit> members the static `t` pulls in; 0x54f168 is the next file's helper set.
// Order: ctor, processEvent (with onFrameEnd 0x54ef0c), inspectRead/Write, getClass 0x54ef10, read, write, static init 0x54efb4 (t, 0x6e73b8, tag 0x105),
// its destructor 0x54effc, type descriptors 0x54f00c-0x54f064, deleting destructor 0x54f064, descriptors 0x54f08c. Data 0x6e73b8-0x6e7498.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "simSoundCockpit_p.h"


SimSoundCockpit::SimSoundCockpit()
{
   soundIndex = -1;
   soundParam = 0;
}

bool SimSoundCockpit::processEvent(const SimEvent *ev)
{
   switch (ev->type) {
      case 0x420: return onFrameEnd(ev);
   }
   return false;
}

void SimSoundCockpit::inspectRead(Inspect *insp)
{
   insp->read(0xf695f, soundParam);
   insp->read(0xf6960, soundIndex);
   if (soundIndex < -1)
      soundIndex = -1;
   if (soundIndex >= 32)
      soundIndex = 31;
}

void SimSoundCockpit::inspectWrite(Inspect *insp)
{
   insp->write(0xf695f, soundParam);
   insp->write(0xf6960, soundIndex);
}

bool SimSoundCockpit::onFrameEnd(const SimEvent *)
{
   return false;
}

Persistent::AbstractTaggedClass *SimSoundCockpit::getClass()
{
   return &t;
}

Persistent::Base::Error SimSoundCockpit::read(StreamIO &sio, int, int)
{
   sio.read(&soundParam);
   sio.read(&soundIndex);
   return sio.getStatus() == STRM_OK ? Ok : ReadError;
}

Persistent::Base::Error SimSoundCockpit::write(StreamIO &sio, int, int)
{
   sio.write(soundParam);
   sio.write(soundIndex);
   return sio.getStatus() == STRM_OK ? Ok : WriteError;
}

Persistent::TaggedClass<SimSoundCockpit> SimSoundCockpit::t(0x105);   // 0x54efb4 static init, 0x54effc its destructor
