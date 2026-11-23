// Reconstruction (retail 1.000), Starsiege-only: SimGui::RecordingController (the "record a demo" dialog: a name field, a record
// button, a time-out line). Layout and names: recordingController.h (all member names GUESSES 0.3).
//
// Bounds (evidence, 2026-11-23): the file is 0x54c770-0x54c917 (392 B: constructor, deleting destructor, onWake, the Responder::onMessage
// override, the Responder thunk 0x54c910) and the data 0x6e70b9-0x6e7210 (three literals, the vtable 0x6e70f0, the Responder vtable
// 0x6e71c8). 0x54c740/0x54c748 (initPersistFields jump, a deleting destructor calling 0x564cd0) are the tail of the previous file.
// Everything from 0x54c918 on (0x54c918-0x54dfc3, 35 functions) is NOT this class: it is a block of out-of-line inline/template
// functions (a DeltaTimer set, small Vector-like helpers, a SimCollisionInfo user) called from Turret, ShieldState, Vehicle,
// HudSim and ChatPlugin (xref.py), i.e. linker-merged communal code of the following file(s). Not written here; see the report.
#include "simAction.h"          // for its literal only: retail _DATA has ".sae" before the first literal (C38)
#include "recordingController.h"

namespace SimGui
{

// 0x54c770
RecordingController::RecordingController()
{
   recordButton = 0;
   nameEdit = 0;
}

// 0x54c79c (slot 7)
RecordingController::~RecordingController()
{
}

// 0x54c7d0 (slot 44): find the three controls; show the $Pref::RecordTimeOut setting (0 = the "off" text 0x1fe84)
void RecordingController::onWake()
{
   char buf[256];
   nameEdit = (TextEdit *) findControlWithTag(0x23386);
   recordButton = findControlWithTag(0x23387);
   timeoutText = (SimpleText *) findControlWithTag(0x23388);
   int timeout = Console->getIntVariable("$Pref::RecordTimeOut", 0);
   if (timeout)
   {
      sprintf(buf, SimTagDictionary::getString(0x1fe83), timeout);
      timeoutText->setText(buf);
   }
   else
      timeoutText->setText(SimTagDictionary::getString(0x1fe84));
}

// 0x54c878 (slot 51): the record button; take the name from the edit field, cut a ".rec" extension, check it and start the recording
DWORD RecordingController::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
   case 0x23387:
   {
      char name[0x5c];
      nameEdit->getText(name);
      int len = strlen(name);
      if (len >= 4 && stricmp(&name[len - 4], ".rec") == 0)
         name[len - 4] = 0;
      if (validateSaveName(name, root))
      {
         Console->evaluatef("record(\"%s\");", name);
         root->onMessage(this, 0x1adb1);
      }
      break;
   }
   default:
      return Responder::onMessage(sender, msg);
   }
   return 0;
}

};
