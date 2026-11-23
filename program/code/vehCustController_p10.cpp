// Reconstruction (retail 1.000), Starsiege-only: part 10 of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not
// match yet): retail 0x4f20fc from saveVehicle, inspectRead, inspectWrite, limitMessage, refreshPanel, write and read. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
#include "vehCustController_p.h"

#define IDITG_VEHCUST 0x10c8f2   // the description tag every inspect value of this control carries (GUESS name)

namespace SimGui
{

// 0x4f20fc (GUESS name): the vehicle's file image
void GuiVehCustController::saveVehicle(char **mem, int *len)
{
   *mem = 0;
   *len = 0;
   if (vehicle)
      vehicle->saveToMemory(mem, len);
}

// 0x4f211c slot 11
void GuiVehCustController::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   Inspect_Str name;
   insp->read(IDITG_VEHCUST, name);
   insp->read(IDITG_VEHCUST, i1b0);
   insp->read(IDITG_VEHCUST, f1b4);
   insp->read(IDITG_VEHCUST, rowHeight);
   insp->read(IDITG_VEHCUST, firstRowTop);
   if (name[0])
      setVehicle(name);
   updatePanel();
}

// 0x4f21f0 slot 12
void GuiVehCustController::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   Inspect_Str name;
   name[0] = 0;
   insp->write(IDITG_VEHCUST, name);
   insp->write(IDITG_VEHCUST, i1b0);
   insp->write(IDITG_VEHCUST, f1b4);
   insp->write(IDITG_VEHCUST, rowHeight);
   insp->write(IDITG_VEHCUST, firstRowTop);
}

// 0x4f22fc (GUESS name): the message that tells which limit the vehicle exceeds (0: none)
const char *GuiVehCustController::limitMessage()
{
   const char *msg = vehicle->limitError((float) i1b0, f1b8, f1b4);
   if (msg == 0)
   {
      if (teamMode)
         msg = vehicle->teamLimitError(f1c0, f1c8, f1bc, f1c4);
      if (msg == 0)
      {
         int n = vehicle->def->slotList.count;
         for (int i = 0; i < n; i++)
         {
            PairB *m = ((LabMounts *) vehicle)->at(i);
            if (m->slot->mask == 0x10 && m->b == 0)
               return SimTagDictionary::getString(0x1fdec);
            if (m->slot->mask == 4 && m->b == 0)
               return SimTagDictionary::getString(0x1fded);
            if (m->slot->mask == 0x20 && m->b == 0)
               return SimTagDictionary::getString(0x1fdee);
         }
         msg = 0;
      }
   }
   return msg;
}

// 0x4f240c (GUESS name)
void GuiVehCustController::refreshPanel(bool buttonsOnly)
{
   switch (panelTag)
   {
      case 0x22560:
         onMessage(this, 0x22562);
         break;
      case 0x22574:
         onMessage(this, 0x22577);
         break;
      case 0x22588:
         onMessage(this, 0x2258b);
         break;
   }
   if (buttonsOnly)
   {
      Control *panel = findControlWithTag(0x22556);
      for (SimSet::iterator it = panel->begin(); it != panel->end(); it++)
      {
         GuiButton *b = dynamic_cast<GuiButton *>(*it);
         if (b)
         {
            b->active = false;
            b->setUpdate();
         }
      }
   }
   else
      updatePanel();
}

// 0x4f24d4 slot 1: nine unused Int32s, then the two layout values (no part of the 1999 save format is known)
Persistent::Base::Error GuiVehCustController::write( StreamIO &sio, int version, int user )
{
   Int32 unused = 0;
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(unused);
   sio.write(firstRowTop);
   sio.write(rowHeight);
   return Parent::write(sio, version, user);
}

// 0x4f25dc slot 0
Persistent::Base::Error GuiVehCustController::read( StreamIO &sio, int version, int user )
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
   sio.read(&unused);
   sio.read(&firstRowTop);
   sio.read(&rowHeight);
   return Parent::read(sio, version, user);
}

};
