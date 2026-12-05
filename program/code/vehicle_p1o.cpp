// Reconstruction (part o of the Vehicle file A tail, Starsiege-only; retail 1.000 0x478cc4 findGhostPlayer alone; a copy of the function of vehicle_p1.cpp, which holds
// the file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simPreLoadManager.h"

// 0x478cc4 (GUESS name findGhostPlayer): the object named "player" in the group "GhostGroup" of a group, when it is a vehicle
Vehicle *findGhostPlayer(SimGroup *root)
{
   SimGroup *g = (SimGroup *)root->findObject("GhostGroup");
   if (g)
      return dynamic_cast<Vehicle *>(g->findObject("player"));
   return 0;
}
