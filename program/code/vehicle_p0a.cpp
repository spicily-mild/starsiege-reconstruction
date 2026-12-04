// Reconstruction (part a of the middle of the Vehicle file A, Starsiege-only; retail 1.000 0x47766c-0x477b68: the recorded-event reader and writers of the player's stream and
// sub_477ac8; a copy of the functions of vehicle_p0.cpp, which holds the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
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
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (was the stand-in hudExtra)
#include "PlayerManager.h"             // PlayerManager::onPlayerKilled 0x420a18 (was the stand-in PlayerMgrObj::sub_420a18, 159th)
#include <m_dot.h>
#include <m_mul.h>

// 0x47766c (GUESS name 0.3, called by PlayerPacketStreamClient::processRec): reads one recorded event of the player's stream and applies it; a SimActionEvent is
// rebuilt from the value and the action number that writeRecordedAction (0x4777c0) wrote
bool Vehicle::readRecordedEvent(StreamIO *s)
{
   unsigned char kind;
   s->read(1, &kind);
   switch (kind)
   {
   case 0:
   {
      SimActionEvent ev;
      s->read(4, &ev.fValue);
      s->read(4, &ev.action);
      processEvent(&ev);
      break;
   }
   case 1:
      readRecordedControls(s);
      break;
   case 2:
   {
      int ghost;
      s->read(4, &ghost);
      if (ghost == 0)
         setTarget(0);
      else
      {
         Net::GhostManager *gm = (Net::GhostManager *)manager->findObject(0x25);
         setTarget(gm->resolveGhost(ghost));
      }
      break;
   }
   case 3:
   {
      unsigned char *fm = &weapons->firedMask;
      s->read(1, fm);
      break;
   }
   case 4:
      readRecordedGroups(s);
      break;
   case 5:
   {
      unsigned char cur;
      s->read(1, &cur);
      weapons->getGroup(weapons->curGroup)->setCurrent(cur);
      break;
   }
   case 6:
      sub_4792fc();
   }
   return true;
}

// 0x4777c0 (GUESS name 0.3): records an action event of the player: kind 0, the value, the action number
void Vehicle::writeRecordedAction(const SimActionEvent *ev)
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind = 0;
      s->write(1, &kind);
      float v = ev->fValue;
      s->write(4, &v);
      int a = ev->action;
      s->write(4, &a);
   }
}

// 0x477824 (GUESS name 0.2): records the fired-mask byte (kind 3) and the current weapon of the current group (kind 5); retail keeps the four bytes in one word
void Vehicle::writeRecordedFireMask()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char b[4];
      b[0] = 3;
      s->write(1, &b[0]);
      b[1] = weapons->firedMask;
      s->write(1, &b[1]);
      s = sub_41a498(recHost, this);
      char cur = weapons->getGroup(weapons->curGroup)->getCurrent();
      b[2] = 5;
      s->write(1, &b[2]);
      b[3] = cur;
      s->write(1, &b[3]);
   }
}

// 0x4778cc (GUESS name 0.3): records the target (kind 2): its ghost index, 0 for none
void Vehicle::writeRecordedTarget()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind[4];
      int g, none;
      kind[0] = 2;
      s->write(1, &kind[0]);
      if (unk604)
      {
         g = unk604->getGhostId();
         s->write(4, &g);
      }
      else
      {
         none = 0;
         s->write(4, &none);
      }
   }
}

// 0x47793c (GUESS name 0.3): records the weapon groups (kind 4): for each of the three groups the member count and the indices of the members
void Vehicle::sub_47793c()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind[4];
      int groups;
      char n[4];
      int g;
      char b[4];
      kind[0] = 4;
      s->write(1, &kind[0]);
      groups = 3;
      n[0] = groups;
      s->write(1, &n[0]);
      for (g = 0; g < groups; g++)
      {
         WeaponGroup *grp = weapons->getGroup(g);
         int count = grp->countMembers();
         b[0] = count;
         s->write(1, &b[0]);
         for (int i = 0; i < count; i++)
            if (grp->isMember(i))
            {
               b[1] = i;
               s->write(1, &b[1]);
            }
      }
   }
}

// 0x477a30 (GUESS name 0.3): reads the groups back (the reader of the kind 4 record)
void Vehicle::readRecordedGroups(StreamIO *s)
{
   unsigned char groups;
   s->read(1, &groups);
   for (int g = 0; g < groups; g++)
   {
      WeaponGroup *grp = weapons->getGroup(g);
      grp->clear();
      unsigned char count;
      s->read(1, &count);
      for (int i = 0; i < count; i++)
      {
         unsigned char idx;
         s->read(1, &idx);
         grp->setMember(idx, true);
      }
   }
}

// 0x477ac8 (GUESS name 0.2; PlayerManager_wpmb.cpp declares it as PlayerObj::unlink, called by PlayerManager::removeClient): when a player's vehicle is dropped in
// mode 0: sets mode 2, reports the kill to the player manager (the killer and the vehicle's own id), runs the onDestroyed script with the killer's number as text,
// promotes a new leader, clears the target and, with the HUD flag set, reports the kill to the score object
void Vehicle::sub_477ac8()
{
   if (mode == 0)
   {
      sub_472724(2);
      PlayerManager *pm = (PlayerManager *)manager->findObject(0x273);   // was the stand-in PlayerMgrObj (159th)
      int killer = sub_46fd84();
      pm->onPlayerKilled(killer, id);   // was the stand-in sub_420a18
      char buf[8];
      itoa(killer, buf, 10);
      promoteLeader();
      executeVehicleScript(this, 3, &scr34c, idString, buf);
      setTarget(0);
      if (gSaveGame.flag16f0)
         reporter.report(manager, killer, this);
   }
}

