// Reconstruction (retail 1.000), Starsiege-only. FILE A of the range 0x460bd0-0x4614e8 (the queue label Net::CSDelegate is wrong: nothing
// here is CSDelegate; file B is csDelegate_p9.cpp, the SplineUpdateEvent file 0x4614e8-0x461748). File name and all names are GUESSES (0.3)
// except flushSearchPath (the name recon/include/inputConfigDelegate_p.h uses for 0x460e10).
// Bounds (evidence): 0x460ba8 is the destructor of a type descriptor that the ESCSDelegate block at 0x4609a8 points to (end of esCSDelegate.cpp);
// from 0x460bd0 on: out-of-line copies of small inline accessors (0x460bd0-0x460cb?), the timing function 0x460cc4 (+ its __except handler
// 0x460d8a), the search-path / volume functions 0x460e10-0x4610b8 (data: the global Vector<StringTableEntry> netVolumes at 0x71eef8, next to
// esCSDelegate's banList 0x71eee8), the static constructor 0x4610b8 (three preference tables of 9/4/7 entries, then netVolumes(5)), its
// destructor 0x461184, and the type-descriptor block 0x4611b4-0x4614e8 (Vector<Box2F> *, Vector<SimMovement::MovementState> *, ...).
// This first version holds only the functions between 0x460cc4 and 0x4610b8 that do not need the preference tables.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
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

Vector<StringTableEntry> netVolumes(5);   // retail 0x71eef8 (built by the static constructor 0x4610b8, destroyed by 0x461184)

// 0x460cc4: measures the CPU clock with the time-stamp counter over half a second of GetTickCount time. mhz gets the measured value,
// the table (retail _DATA 0x6c4468: 14 triples {class, threshold MHz, rating}) is searched for the first threshold above it; *cls and
// *rating get the first and last value of the row. A CPU without rdtsc raises an exception: the handler 0x460d8a assumes 166 MHz and
// clears *measured. Names GUESSES (0.2); the signature follows esCSDelegate.cpp's extern.
#pragma option -x
void measureCpuSpeed(float *mhz, UInt32 *cls, UInt32 *rating, bool *measured)
{
   float speed;
   int table[42] = {
      0x3c, 0x42, 0x85, 0x5a, 0x5e, 0x85, 0x64, 0x6e, 0x85, 0x78, 0x7d, 0x85, 0x85, 0x8c, 0x85, 0xa6,
      0xac, 0xa6, 0xc8, 0xd2, 0xc8, 0xe9, 0xf0, 0xe9, 0x10a, 0x118, 0x10a, 0x12c, 0x136, 0x12c, 0x14d, 0x154,
      0x14d, 0x15e, 0x163, 0x14d, 0x190, 0x1c2, 0x14d, 0, 0, 0 };
   try
   {
      tscStart();
      DWORD t0 = GetTickCount();
      while (GetTickCount() < t0 + 500) ;
      t0 = GetTickCount() - t0;
      UInt32 cycles = tscStop();
      if (measured) *measured = true;
      speed = (float)(1.0e-3L * ((long double)cycles / (long double)t0));
      if (mhz) *mhz = speed;
   }
   __except (1)
   {
      speed = 166.0f;
      if (measured) *measured = false;
   }
   int i = 0;
   for (int *p = table; *p && (float)p[1] < speed; p += 3) i++;
   if (cls) *cls = table[i * 3];
   if (rating) *rating = table[i * 3 + 2];
}
#pragma option -x-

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
