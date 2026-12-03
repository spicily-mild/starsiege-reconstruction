// order 085 playSound (id 68), retail 0x4b67a2, 1505 B: WRITTEN cc_s3 2026-12-03 (locals GUESSES 0.2). Structure read from the retail disassembly:
//  argc check: usage text (argc < 4 and not 5 and not 7) printed on `con`, break.
//  event = new Sfx::SoundEvent (retail RTTI 0x4bbc1c, 308 B = 0x134, vtable 0x6cca50, type 0x40f; new via 0x448474) ; ev->+0x20 = 0 (mode), strcpy(ev+0x24, argv[2]) (sound name),
//  ev->+0x124 = atoi(argv[3]) (profile), flags |= 1, |= 8.
//  argc == 5: object = manager->findObject(argv[4]); a SimObjectTransformQuery (type 0x401, slot +0x24) on it; if answered: ev+0x20 = 2, ev+0x128..0x130 = the query's position (3 floats at q+0x2c..).
//  argc == 7: ev+0x20 = 2; ev+0x128/0x12c/0x130 = atof(argv[4]), atof(argv[5]), atof(argv[6]).
//  then: if argv[1] is the string "0" (strcmp loop against 0x6cb6e8): the event is posted to every client of the PlayerManager list at +0x468
//        (a new copy of the event per entry, filled field by field, ev->+0x10.. reset, copy posted through the manager's slot +0x54); the original is released
//        with slot +0x24 (arg 3) afterwards. Else: ev->(+0x10 node) = type 0x15, rep = pm->findClient(atoi(argv[1])), event posted to that client only (details after 0x4b6d1c not read).
if (argc < 4 && argc != 5 && argc != 7)   // retail: argc < 4, argc != 5, argc != 7 (usage on con)
{
   con->printf("playSound( id, soundName, soundProfile, {,object or (x,y,z position) } );");
   break;
}
{
   Sfx::SoundEvent *ev = new Sfx::SoundEvent;
   ev->msg = Sfx::SoundEvent::Play;
   strcpy(ev->name, argv[2]);
   ev->profileId = atoi(argv[3]);
   ev->flags |= 1;
   ev->flags |= 8;
   if (argc == 5)
   {
      SimObject *obj = manager->findObject(argv[4]);
      SimObjectTransformQuery query;
      if (obj && obj->processQuery(&query))
      {
         ev->msg = Sfx::SoundEvent::PlayAt;
         ev->pt = query.tmat.p;
      }
   }
   else if (argc == 7)
   {
      ev->msg = Sfx::SoundEvent::PlayAt;
      ev->pt.x = atof(argv[4]);
      ev->pt.y = atof(argv[5]);
      ev->pt.z = atof(argv[6]);
   }
   if (!strcmp(argv[1], "0"))
   {
      PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
      if (p->clients.end() != p->clients.begin())
      {
         for (PlayerManager::PlayerRep **it = p->clients.begin(); it != p->clients.end(); it++)
         {
            Sfx::SoundEvent *copy = new Sfx::SoundEvent;
            *copy = *ev;
            copy->address.set(0x15, (*it)->id);
            this->manager->postCurrentEvent(copy);
         }
         delete ev;
      }
      else
      {
         ev->address.set(0x15, 0);
         this->manager->postCurrentEvent(ev);
      }
   }
   else
   {
      int clientId = atoi(argv[1]);
      PlayerManager *p = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
      PlayerManager::PlayerRep *rep = p->findClient(clientId);
      if (!rep)
         break;
      ev->address.set(0x15, rep->id);
      this->manager->postCurrentEvent(ev);
   }
}
break;
