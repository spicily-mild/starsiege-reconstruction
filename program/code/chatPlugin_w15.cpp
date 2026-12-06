// Reconstruction (retail 1.000), Starsiege-only: ChatPlugin, the console plugin of the chat commands say, say3D, setChannel,
// killChannel, flushChannel (retail 0x54e168-0x54ed1c: init 0x54e168, consoleCallback 0x54e1d4). FILE BOUNDS (chatplugw15, 2026-12-05):
// the code starts at init (after helperSet_54e074.cpp, which ends at 0x54e168), ends with consoleCallback at 0x54ed1c (helperSet_54ed1c.cpp
// follows); the _DATA literals are 0x6e722b-0x6e73b4 (say, say3D, setChannel, killChannel, flushChannel, false, Target, TargetTeam, MyTeam,
// Everybody, false, .wav, false, the say3D messages, the usage line, "flushChannel(channel);", false). The constructor and vtable are
// inline in the main-program file (netStats.cpp). All variable names are GUESSES (0.2).
#include "chatPlugin_w15_p.h"
#include <windows.h>

// the same inline helper as chatScheduler.cpp's (GUESS name)
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }

// 0x54e168
void ChatPlugin::init()
{
   console->addCommand(0, "say", this);
   console->addCommand(1, "say3D", this);
   console->addCommand(2, "setChannel", this);
   console->addCommand(3, "killChannel", this);
   console->addCommand(4, "flushChannel", this);
}

// 0x54e1d4: id 0 say(to, channel, "message" [, wav ...]); 1 say3D(...); 2 setChannel(channel, maxSounds, maxQueued); 3 killChannel(channel);
// 4 flushChannel(channel). `to` is a number, one of the tag values 0x1fc46.. (team masks 1, 2, 4, 8 and 0 = everybody) or, for say, a name.
const char *ChatPlugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])
{
   if (!manager->getId())
      return "false";
   switch (id)
   {
      case 0:
      {
         if (argc < 2)
            break;
         argc--; argv++;
         int to = atoi(*argv);
         int channel = 0;
         const char *wav = 0;
         const char *text = 0;
         switch (to)
         {
            case 0:
               if (!stricmp(*argv, "Target"))
               {
                  Vehicle *player = findGhostPlayer(manager);
                  if (player && player->unk604)
                  {
                     SimObject *tgt = player->unk604;
                     Vehicle *tv = dynamic_cast<Vehicle *>(tgt);
                     if (tv)
                        to = tv->controlType;
                  }
                  else
                     to = 0;
               }
               else if (!stricmp(*argv, "TargetTeam"))
               {
                  Vehicle *player = findGhostPlayer(manager);
                  if (player && player->unk604)
                  {
                     SimObject *tgt = player->unk604;
                     Vehicle *tv = dynamic_cast<Vehicle *>(tgt);
                     if (tv)
                        to = tv->unk428;
                  }
                  else
                     to = 0;
               }
               else if (!stricmp(*argv, "MyTeam"))
               {
                  Vehicle *player = findGhostPlayer(manager);
                  if (player)
                     to = player->unk428;
               }
               else if (to && !stricmp(*argv, "Everybody"))
                  to = 0;
               else
                  to = 0;
               break;
            case 0x1fd63: to = 0; break;
            case 0x1fc46: to = 1; break;
            case 0x1fc47: to = 4; break;
            case 0x1fc48: to = 2; break;
            case 0x1fc49: to = 8; break;
            default:
            {
               PlayerManager *pm = findPM(manager);
               if (!pm)
                  return "false";
               PlayerManager::PlayerRep **it;
               for (it = pm->clients.begin(); it != pm->clients.end(); it++)
               {
                  if ((*it)->id == to)
                     break;
                  if ((*it)->vehicleDefinition == to)
                  {
                     to = (*it)->id;
                     break;
                  }
               }
               if (it == pm->clients.end())
                  return 0;
            }
         }
         argc--; argv++;
         if (argc > 0 && isdigit(**argv))
         {
            channel = atoi(*argv);
            argc--; argv++;
         }
         else
            return 0;
         const char *dot;
         dot = strrchr(*argv, '.');
         if (!dot || stricmp(dot, ".wav"))
         {
            text = *argv;
            argc--; argv++;
         }
         if (argc > 0)
            wav = argv[GetTickCount() % (unsigned) argc];
         if (!wav || strlen(wav) <= 0x40)
            chat54dfc4SendDelayed(manager, to, channel, text, (int) wav, 0.0f);
         break;
      }
      case 1:
         if (argc >= 5)
         {
         argc--; argv++;
         int to = atoi(*argv);
         const char *text = 0;
         switch (to)
         {
            case 0:
            case 0x1fd63: to = 0; break;
            case 0x1fc46: to = 1; break;
            case 0x1fc47: to = 4; break;
            case 0x1fc48: to = 2; break;
            case 0x1fc49: to = 8; break;
            default:
            {
               PlayerManager *pm = findPM(manager);
               if (!pm)
                  return "false";
               PlayerManager::PlayerRep **it;
               for (it = pm->clients.begin(); it != pm->clients.end(); it++)
               {
                  if ((*it)->id == to)
                     break;
                  if ((*it)->vehicleDefinition == to)
                  {
                     to = (*it)->id;
                     break;
                  }
               }
               if (it == pm->clients.end())
               {
                  Console->dbprintf(1, "error: say3D: bad 'to' Id");
                  return 0;
               }
            }
         }
         argc--; argv++;
         int channel;
         if (isdigit(**argv))
            channel = atoi(*argv);
         else
         {
            Console->dbprintf(1, "error: say3D: bad 'channel' number");
            return 0;
         }
         argc--; argv++;
         const char *dot;
         dot = strrchr(*argv, '.');
         if (!dot || stricmp(dot, ".wav"))
         {
            text = *argv;
            argc--; argv++;
         }
         const char *wav = *argv;
         if (wav && strlen(wav) > 0x40)
         {
            con->dbprintf(1, "error: say3D: wave filename too long (%d max)", 0x200);
            break;
         }
         {
            argc--; argv++;
            int profile;
            if (isdigit(**argv))
               profile = atoi(*argv);
            else
            {
               Console->dbprintf(1, "error: say3D: bad 'profile' id");
               return 0;
            }
            argc--; argv++;
            if (argc == 3 || argc == 1)
            {
               Point3F pos;
               if (argc == 3)
               {
                  pos.x = (float) atoi(argv[0]);
                  pos.y = (float) atoi(argv[1]);
                  pos.z = (float) atoi(argv[2]);
               }
               else
               {
                  SimObject *obj = manager->findObject(argv[0]);
                  SimObjectTransformQuery query;
                  if (obj && obj->processQuery(&query))
                     pos = query.tmat.p;
                  else
                  {
                     Console->dbprintf(1, "error: say3D: unable to find object name: %s ", argv[0]);
                     return 0;
                  }
               }
               chat54e038SendC(manager, to, channel, text, (int) wav, profile, (int) &pos);
            }
         }
         }
         else
            con->printf("say3D(to, channel, \"message\", wav, profileid, [{x,y,z} | {simObject}] );");
         break;
      case 2:
         if (argc == 4)
         {
            ChannelEvent *ev = new ChannelEvent;
            ev->channelId = atoi(argv[1]);
            ev->maxSounds = atoi(argv[2]);
            ev->maxQueued = atoi(argv[3]);
            if (ev->maxSounds >= 1 && ev->maxSounds <= 4 && ev->maxQueued >= 1 && ev->maxQueued <= 8 && (unsigned) ev->channelId <= 0xffff)
            {
               ev->command = 0;
               if (SimGame::get()->getManager(SimGame::SERVER) == manager)
               {
                  ev->address.set(0x286, 0);
                  manager->postEvent(ev, true);
               }
               else
               {
                  ev->address.set(0x287, 0);
                  manager->postEvent(ev, true);
               }
            }
            else
               delete ev;
         }
         break;
      case 3:
         if (argc == 2)
         {
            ChannelEvent *ev = new ChannelEvent;
            ev->channelId = atoi(argv[1]);
            ev->command = 1;
            if ((unsigned) ev->channelId < 0x10000)
            {
               if (SimGame::get()->getManager(SimGame::SERVER) == manager)
               {
                  ev->address.set(0x286, 0);
                  manager->postEvent(ev, true);
               }
               else
               {
                  ev->address.set(0x287, 0);
                  manager->postEvent(ev, true);
               }
            }
            else
               delete ev;
         }
         break;
      case 4:
         if (argc == 2)
         {
            ChannelEvent *ev = new ChannelEvent;
            ev->channelId = atoi(argv[1]);
            ev->command = 2;
            if ((unsigned) ev->channelId < 0x10000)
            {
               if (SimGame::get()->getManager(SimGame::SERVER) == manager)
               {
                  ev->address.set(0x286, 0);
                  manager->postEvent(ev, true);
               }
               else
               {
                  ev->address.set(0x287, 0);
                  manager->postEvent(ev, true);
               }
               break;
            }
            delete ev;
         }
         con->printf("flushChannel(channel);");
   }
   return "false";
}
