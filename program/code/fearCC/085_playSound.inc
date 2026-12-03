// order 085 playSound (id 68), retail 0x4b67a2, 1505 B: NOT WRITTEN (cc05, budget). Structure read from the retail disassembly:
//  argc check: usage text (argc < 4 and not 5 and not 7) printed on `con`, break.
//  event = new Sfx::SoundEvent (retail RTTI 0x4bbc1c, 308 B = 0x134, vtable 0x6cca50, type 0x40f; new via 0x448474) ; ev->+0x20 = 0 (mode), strcpy(ev+0x24, argv[2]) (sound name),
//  ev->+0x124 = atoi(argv[3]) (profile), flags |= 1, |= 8.
//  argc == 5: object = manager->findObject(argv[4]); a SimObjectTransformQuery (type 0x401, slot +0x24) on it; if answered: ev+0x20 = 2, ev+0x128..0x130 = the query's position (3 floats at q+0x2c..).
//  argc == 7: ev+0x20 = 2; ev+0x128/0x12c/0x130 = atof(argv[4]), atof(argv[5]), atof(argv[6]).
//  then: if argv[1] is the string "0" (strcmp loop against 0x6cb6e8): the event is posted to every client of the PlayerManager list at +0x468
//        (a new copy of the event per entry, filled field by field, ev->+0x10.. reset, copy posted through the manager's slot +0x54); the original is released
//        with slot +0x24 (arg 3) afterwards. Else: ev->(+0x10 node) = type 0x15, rep = pm->findClient(atoi(argv[1])), event posted to that client only (details after 0x4b6d1c not read).
break;
