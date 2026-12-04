// order 043 setDropPodParams, retail 0x4b2a4c, 699 B: stores the drop direction (normalised), height, speed and near distance in the DropPod file's globals
// (retail 0x6c9400.. : dir x,y,z, then three floats; names GUESSES 0.2) and sends a DropPodParamEvent (type 0x470, 56 B) to object 0x275 of every client.
// HEADER REQUEST: DropPodParamEvent needs a constructor that sets type = 0x470 (fearPlugin_p.h has none): `type = 0x470` below stands in for the inline ctor.
{
   extern Point3F dropPodDir;                                           // 0x6c9400 (GUESS name 0.2)
   extern float dropPodHeight, dropPodSpeed, dropPodNearDist;            // 0x6c940c, 0x6c9410, 0x6c9414 (GUESS names 0.2)
   if (argc < 4 || argc > 7)
   {
      con->printf("setDropPodParams(dir.x,dir.y,dir.z,[dropHeight],[dropSpeed],[dropNearDist]);");
      break;
   }
   if (atof(argv[3]) > 0.0f)
   {
      con->printf("setDropPodParams:  dir.z must be negative");
      break;
   }
   dropPodDir.x = atof(argv[1]);
   dropPodDir.y = atof(argv[2]);
   dropPodDir.z = atof(argv[3]);
   dropPodDir.normalize();
   if (argc > 4)
      dropPodHeight = atof(argv[4]);
   if (argc > 5)
      dropPodSpeed = atof(argv[5]);
   if (argc > 6)
      dropPodNearDist = atof(argv[6]);
   PlayerManager *players = findPlayerManager(manager);
   Vector<PlayerManager::PlayerRep *> *list = &players->clients;   // frame round (2026-12-04): retail keeps &clients in a slot (add 0x468, then +0xc size), as getPlayer
   for (int i = 0; i < list->size(); i++)
   {
      int repId = (*list)[i]->id;   // frame round: retail reads the client id before the event is allocated (slot [ebp-0x284])
      DropPodParamEvent *ev = new DropPodParamEvent;
      ev->type = 0x470;
      ev->pos = dropPodDir;
      ev->p1 = dropPodHeight;
      ev->p2 = dropPodSpeed;
      ev->p3 = dropPodNearDist;
      ev->address.set(0x275, repId);
      manager->postCurrentEvent(ev);
   }
}
break;
