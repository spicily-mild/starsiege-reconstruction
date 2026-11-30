// Reconstruction (partial file of the player's packet stream client file, Starsiege-only; retail 1.000 0x41a860-0x41ab00: findCameras, currentCameraObject, cameraKindOf,
// setViewFlag, execRecordingScript, with their literals 0x6b7414-0x6b745f). A copy of the functions of playerPacketStream.cpp, which holds the bounds and the evidence.
// All names are GUESSES, see playerPacketStream_p.h. The flag 0x6b7324 is the global `recordOnly` of simCameraOrbit.h (read by the camera files too: xref.py 0x6b7324).
#include "playerPacketStream_p.h"
#include "simGuiTSCtrl.h"
#include <string.h>
#include "console.h"
#include "simCameraOrbit.h"
#include "simCameraEasy_p.h"
#include "simCameraFly_p.h"
#include "simCameraSpline_p.h"

// 0x41a860: finds the four cameras by name and asks to be told when one is deleted
void PlayerPacketStreamClient::findCameras()
{
   orbitCam = dynamic_cast<SimCameraOrbit *>(manager->findObject("orbitCamera"));
   if (orbitCam)
      deleteNotify(orbitCam);
   easyCam = dynamic_cast<SimCameraEasy *>(manager->findObject("easyCamera"));
   if (easyCam)
      deleteNotify(easyCam);
   flyCam = dynamic_cast<SimCameraFly *>(manager->findObject("flyCamera"));
   if (flyCam)
      deleteNotify(flyCam);
   splineCam = dynamic_cast<SimCameraSpline *>(manager->findObject("splineCamera"));
   if (splineCam)
      deleteNotify(splineCam);
   camerasFound = true;
}

// 0x41a974
SimObject *PlayerPacketStreamClient::currentCameraObject()
{
   if (!camerasFound)
      findCameras();
   switch (cameraKind)
   {
      case 5:
         return orbitCam;
      case 7:
         return flyCam;
      case 6:
         return easyCam;
      case 8:
         return splineCam;
      case 4:
         return controlObject;
      default:
         return 0;
   }
}

// 0x41a9c8
int PlayerPacketStreamClient::cameraKindOf(SimObject *obj)
{
   if (!camerasFound)
      findCameras();
   if (obj == controlObject)
      return 4;
   if (obj == orbitCam)
      return 5;
   if (obj == easyCam)
      return 6;
   if (obj == splineCam)
      return 8;
   if (obj == flyCam)
      return 7;
   return 0;
}

// 0x41aa2c: leaving the fixed view hands the screen control back to the camera in use
void PlayerPacketStreamClient::setViewFlag(bool flag)
{
   if (recordOnly && !flag)
   {
      SimObject *cur = currentCameraObject();
      SimGui::TSControl *ts = (SimGui::TSControl *)manager->findObject(0x28b);
      ts->setObject(cur, 0);
   }
   recordOnly = flag;
}

// 0x41aa70: a playback runs the script that was saved beside the recording (the file name with the extension replaced by ".cs")
void PlayerPacketStreamClient::execRecordingScript()
{
   char path[256];
   strcpy(path, owner->getRecordingFileName());
   int n = strlen(path) - 1;
   while (n > 0 && path[n] != '.')   // 2026-11-30: the index form gives retail's `lea eax,[esp+ebx]` (the pointer form `for (char *p = &path[n]; ...)` gave mov/add, 97.4%)
      n--;
   strcpy(path + n, ".cs");
   Console->setVariable("$tempVar", path);
   Console->evaluate("exec($tempVar);");
}
