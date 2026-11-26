// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 0x401218-0x40191c (findCD .. endFrame, with the file's initialised data). All names GUESSES (evidence in esMain.cpp's first comment).
#include "netStats_p.h"
GUID gameGuid = { 0x8a20bbe1, 0xe610, 0x11cf, { 0xb2, 0xa9, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
bool CDInfo::findCD(SimManager *mgr)
{
   char drive[4] = "C:\\";
   unsigned mask = GetLogicalDrives();
   cdInfo.type = 0;
   cdInfo.path = "";
   mask >>= 2;
   if (!cdInfo.tag1)
   {
      cdInfo.tag1 = SimTagDictionary::getString(mgr, 0x200e8);
      cdInfo.tag2 = SimTagDictionary::getString(mgr, 0x200e9);
   }
   while (mask)
   {
      if ((mask & 1) && GetDriveType(drive) == DRIVE_CDROM)
      {
         char label[64];
         label[0] = 0;
         SetErrorMode(SEM_FAILCRITICALERRORS);
         GetVolumeInformation(drive, label, 63, 0, 0, 0, 0, 0);
         if (!stricmp(label, cdInfo.tag1))
         {
            Console->setVariable("$CDROM_drive", drive);
            cdInfo.path = Console->getVariable("$CDROM_drive");
            cdInfo.type = 1;
            break;
         }
         if (!stricmp(label, cdInfo.tag2))
         {
            Console->setVariable("$CDROM_drive", drive);
            cdInfo.path = Console->getVariable("$CDROM_drive");
            cdInfo.type = 2;
            break;
         }
      }
      drive[0]++;
      mask >>= 1;
   }
   Console->evaluate("exec(\"repath.cs\");", true);
   return mask != 0;
}

bool CDInfo::isDrive(unsigned mask)
{
   char letter = '@';
   while (mask)
   {
      mask >>= 1;
      letter++;
   }
   return cdInfo.path && letter == *cdInfo.path;
}

float autoDetail = 0;         // 0x6b4808 ($pref::autoDetail)
float avgFrameTime = 0;       // 0x6b480c
double stepLimit = 0.1;       // 0x6b4810 (GUISimPauseCtrl also writes it)
bool lastForeground = true;   // 0x6b4818

// ---------------------------------------------------------------------------------------------------------------------------------
void EarthSiegeGame::init()
{
   SimGame::init();
   registerPlugin(new GFXPlugin);
   registerPlugin(new TerrainPlugin);
   registerPlugin(new InteriorPlugin);
   registerPlugin(new SkyPlugin);
   registerPlugin(new NetPlugin);
   registerPlugin(new SoundFXPlugin);
   registerPlugin(new RedbookPlugin);
   registerPlugin(new MovPlayPlugin);
   registerPlugin(new SimInputPlugin);
   registerPlugin(new SimGui::Plugin);
   registerPlugin(new ToolPlugin);
   registerPlugin(new SimTreePlugin);
   registerPlugin(new MissionPlugin);
   registerPlugin(new HercPlugin);
   registerPlugin(new ShellOpenPlugin);
   registerPlugin(new LSPlugin);
   registerPlugin(new TedPlugin);
   registerPlugin(new SimWinConsolePlugin);
   registerPlugin(new SimTelnetPlugin);
   registerPlugin(new SimShapePlugin);
   registerPlugin(new DatPlugin);
   registerPlugin(new DatabasePlugin);
   registerPlugin(new InputConfig::Plugin);
   registerPlugin(new IRCPlugin);
   registerPlugin(new ESFPlugin);
   registerPlugin(new ESBasePlugin);
   registerPlugin(new ChatPlugin);
   registerPlugin(new DynamicDataPlugin);
}

void EarthSiegeGame::endFrame()
{
   SimTime curTime = manager->getCurrentTime();
   avgFrameTime = (timer.getElapsed() - absFrameStart) * 0.9f + 0.1f * avgFrameTime;
   float k;
   if (avgFrameTime > 0.08167f)
      k = -1.0f;
   else if (avgFrameTime < 0.05167f)
      k = 1.0f;
   else
      k = 1.0f - ((avgFrameTime - 0.06667f) + 0.015f) / 0.015f;
   sceneryDetailCtl.update(curTime, k, autoDetail);
   vehicleDetailCtl.update(curTime, k, autoDetail);
   fxDetailCtl.update(curTime, k, autoDetail);
   SimGame::endFrame();
}

