// order 042 dropPod, retail 0x4b2712, 826 B (server side only). Forms: dropPod(marker,[vehicle]) | dropPod(x,y,z,[vehicle]) | dropPod(a.x,a.y,a.z,b.x,b.y,b.z,[vehicle]).
// The two DropPod constructors (retail 0x4ad994 (pos, vehicle) and 0x4adb34 (start, end, vehicle), register calls; the vehicle name is the carried object's name,
// DropPod+0x8c) are not in the reduced DropPod of fearPlugin_p.h: block-scope stand-ins below (HEADER REQUEST: two DropPod constructors). The marker is
// SimMovement or SimCollideable (type descriptors 0x4075e8 / 0x4081b8); its position is transform.p (+0xbc).
{
   extern DropPod * __fastcall dropPodCtorPos(void *self, const Point3F *pos, const char *vehicle);                 // 0x4ad994 (GUESS name 0.2)
   extern DropPod * __fastcall dropPodCtorSeg(void *self, const Point3F *a, const Point3F *b, const char *vehicle); // 0x4adb34 (GUESS name 0.2)
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      con->printf("dropPod:  server side only");
      break;
   }
   if (argc < 2 || argc > 8 || argc == 6)
   {
      con->printf("dropPod(marker,[vehicle]); or dropPod(x,y,z,[vehicle]); or");
      con->printf("dropPod(a.x,a.y,a.z,b.x,b.y,b.z,[vehicle]);");
      break;
   }
   const char *vehicle = 0;
   Point3F pos, a, b;   // frame order from retail: pos -0xd34, a -0xd40, b -0xd4c
   if (argc == 2 || argc == 3)
   {
      SimObject *marker = manager->findObject(argv[1]);
      SimMovement *mv = dynamic_cast<SimMovement *>(marker);
      if (mv)
         pos = mv->getTransform().p;
      else
      {
         SimCollideable *cl = dynamic_cast<SimCollideable *>(marker);
         if (cl)
            pos = cl->getTransform().p;
         else
         {
            con->printf("dropPod:  not a legal marker");
            break;
         }
      }
      if (argc == 3)
         vehicle = argv[2];
   }
   else if (argc == 4 || argc == 5)
   {
      pos.x = atof(argv[1]);
      pos.y = atof(argv[2]);
      pos.z = atof(argv[3]);
      if (argc == 5)
         vehicle = argv[4];
   }
   else
   {
      a.x = atof(argv[1]);
      a.y = atof(argv[2]);
      a.z = atof(argv[3]);
      b.x = atof(argv[4]);
      b.y = atof(argv[5]);
      b.z = atof(argv[6]);
      if (argc == 8)
         vehicle = argv[7];
   }
   // frame round (2026-12-04): retail has two `manager->addObject(new DropPod(...))` expressions, one per branch (argc < 7 else), each with its own new-result slot
   if (argc < 7)
   {
      DropPod *pod;
      manager->addObject((pod = (DropPod *)operator new(0x134)) ? dropPodCtorPos(pod, &pos, vehicle) : pod);
   }
   else
   {
      DropPod *pod;
      manager->addObject((pod = (DropPod *)operator new(0x134)) ? dropPodCtorSeg(pod, &a, &b, vehicle) : pod);
   }
}
break;
