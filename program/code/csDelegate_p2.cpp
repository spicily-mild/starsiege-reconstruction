// PART 2 of csDelegate.cpp (retail 0x460e10-0x4610b8: flushSearchPath, the CD-ROM test, isVolumeOpen, closeNetVolume; the strings of these
// four are the file's literals from 0x6c4b65 on). See csDelegate.cpp for the file bounds and names (all GUESSES except flushSearchPath).
#include "simBase.h"
#include "simGame.h"
#include <simResource.h>
#include "console.h"
#include "tVector.h"
#include "stringTable.h"
#include <stdio.h>
#include <windows.h>

// 0x645838 / 0x645857 (a profiler's rdtsc start / stop pair in the runtime part of the exe; GUESS 0.2)
extern void tscStart();
extern UInt32 tscStop();


extern Vector<StringTableEntry> netVolumes;   // retail 0x71eef8 (defined in csDelegate.cpp, built by the static constructor 0x4610b8)

// 0x460e10 (name from inputConfigDelegate_p.h): sets the appended search path to path and the default search path to "$basePath;path"; an
// empty path resets them ("" and $basePath).
void flushSearchPath(const char *path)
{
   if (path && *path)
   {
      char buf[4096];
      Console->setVariable("$consoleWorld::appendedSearchPath", path);
      sprintf(buf, "%s;%s", Console->getVariable("$basePath"), path);
      Console->setVariable("$consoleWorld::defaultSearchPath", buf);
   }
   else
   {
      Console->setVariable("$consoleWorld::appendedSearchPath", "");
      Console->setVariable("$consoleWorld::defaultSearchPath", Console->getVariable("$basePath"));
   }
}

// 0x460ea8 (GUESS name 0.3): false when the path starts with a drive letter that is a CD-ROM
static bool notOnCdRom(const char *path)
{
   if (path[1] == ':')
   {
      char root[4] = "C:\\";
      root[0] = path[0];
      if (GetDriveType(root) == DRIVE_CDROM)
         return false;
   }
   return true;
}

// 0x460ed4 (name from missionBrief_p.h, GUESS 0.1; retail copies the volume off a CD-ROM into the working directory, registers it and returns true)
bool isVolumeOpen(SimManager *manager, StringTableEntry name)
{
   char path[1024];
   SimResource::get(manager)->getFullPath(name, path);
   if (notOnCdRom(path))
      return false;
   CopyFile(path, name, FALSE);
   netVolumes.push_back(name);
   SimGame::get()->setDefaultSearchPath(Console->getVariable("$consoleWorld::defaultSearchPath"), 0);
   SimResource::get(manager)->addVolume(name);
   return true;
}

// 0x460fa8 (name from missionBrief_p.h, GUESS 0.1): drops name from netVolumes; when it was there and its file is on a CD-ROM-less path, removes
// the volume and deletes the copy that isVolumeOpen made
bool closeNetVolume(SimManager *manager, StringTableEntry name)
{
   bool found = false;
   for (int i = 0; i < netVolumes.size(); i++)
      if (name == netVolumes[i])
      {
         found = true;
         netVolumes.erase(i);
         break;
      }
   if (!found)
      return false;
   char path[1024];
   SimResource::get(manager)->getFullPath(name, path);
   if (!notOnCdRom(path))
      return false;
   SimResource::get(manager)->removeVolume(name);
   SetFileAttributes(path, FILE_ATTRIBUTE_NORMAL);
   DeleteFile(path);
   SimGame::get()->setDefaultSearchPath(Console->getVariable("$consoleWorld::defaultSearchPath"), 0);
   return true;
}
