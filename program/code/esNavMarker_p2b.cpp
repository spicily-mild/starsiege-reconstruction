// Reconstruction (partial file p2b of esNavMarker.cpp, retail 1.000 from 0x488b60): ESNavMarker findByName and the team/name test 0x488bd0.
// See esNavMarker.cpp for the file bounds, the evidence and esNavMarker_p.h for the layout. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esNavMarker_p.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in hudExtra)
#include <string.h>
#include <m_mul.h>
#include <m_dot.h>

// the test at the head of 0x488bd0 (retail copies both arguments to the stack; inline in the 1999 source, GUESS name 0.3): both are teams and allied
inline bool navAllied(unsigned char a, unsigned char b)
{
   if (!a || !b)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// 0x488b60 (new function start, found by navm; GUESS 0.4): the marker of the list with this object name (case-sensitive), or 0
SimObject *ESNavMarker::findByName(const char *objName, SimManager *m)
{
   SimSet *set = static_cast<SimSet *>(m->findObject(ESNavMarkerSetId));
   if (!set || !objName)
      return 0;
   for (SimSet::iterator it = set->begin(); it != set->end(); it++)
   {
      SimObject *o = *it;
      if (!strcmp(o->getName(), objName))
         return o;
   }
   return 0;
}

// 0x488bd0 (GUESS 0.2): true when the marker is NOT the one named after the local vehicle ("<prefix>:<name>" label; the prefix is the tag 0x2003e)
bool ESNavMarker::sub_488bd0(unsigned char team, SimManager *m)
{
   if (gSaveGame.flag16f0 || team != teamMask || !navAllied(team, team))
      return false;
   PlayerPacketStreamClient *pm = static_cast<PlayerPacketStreamClient *>(m->findObject(PlayerPacketStreamClientId));
   if (!pm)
      return false;
   Vehicle *v = pm->vehicle;
   if (!v)
      return false;
   const char *prefix = SimTagDictionary::getString(m, 0x2003e);
   unsigned prefixLen = strlen(prefix) + 1;
   const char *n = name;
   if (prefixLen > strlen(n))
      return false;
   return strcmp((const char *)v->sub_46fca4(team), n + prefixLen) != 0;
}
