// Reconstruction (retail 1.000), partial file of simGuiProfilePack.cpp (SimGui::GuiProfilePack; names GUESSES 0.3, see
// guiProfilePack_p.h): retail 0x4d6c5c-0x4d6e7b, inspectWrite, inspectRead, read, write (4 functions), no _DATA.
#include "guiProfilePack_p.h"

namespace SimGui
{

// 0x4d6c5c (slot 12)
void GuiProfilePack::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, profileType);
}

// 0x4d6c9c (slot 11)
void GuiProfilePack::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, profileType);
   loadProfiles(profileType);
}

// 0x4d6ce8 (slot 0): eight unused dwords before the type (GUESS: room kept for later fields)
Persistent::Base::Error GuiProfilePack::read( StreamIO &sio, int version, int user )
{
   Int32 unused;
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   sio.read(&unused);
   Int32 type;
   sio.read(&type);
   profileType = type;
   return Parent::read(sio, version, user);
}

// 0x4d6da4 (slot 1)
Persistent::Base::Error GuiProfilePack::write( StreamIO &sio, int version, int user )
{
   Int32 zero = 0;
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(zero);
   sio.write(profileType);
   return Parent::write(sio, version, user);
}

};
