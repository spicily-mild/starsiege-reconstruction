// order 053 fadeEvent (id 34), retail 0x4b380c, 751 B. Usage text and "returns" lines are retail's literals. Locals GUESSES (0.2).
// argv: 1 id (0 = all clients), 2 In/Out ('I'/'i' = fade in, mode 1; else mode 2), 3 duration, 4..6 colour. The event is built inline in retail
// (null-tested operator new, address stores inline). NEEDS in fearPlugin_cc.cpp: #include "actionCoordinator.h" (cc03 request; scoring copy adds it);
// HEADER REQUEST actionCoordinator.h: FadeEvent() { type = 0x45a; } (retail stores the type 0x45a in the inline ctor after the base ctor).
// fearcc5_A: 99.x%, only a store/reload pair differs: retail stores findPlayerManager's result in a slot ([ebp-0x340]) before +0x468. The named local
// `PlayerManager *spm = findPlayerManager(manager); reps = spm->clients;` makes case 34 EXACT, but adds a frame slot and 127/139 then lose their offsets
// (they match only at a net slot count that depends on the still-missing slots of 18/19/62/63...): variant kept in recon/program/tools_fearcc5_A/053_fadeEvent.spm_variant.txt, use it once those close.
if (argc != 7)
{
   con->printf("fadeEvent id In/Out duration redF greenF blueF");
   con->printf("id is playerId to send fade to, 0 for all players");
   con->printf("returns no of events sent");
   break;
}
{
   FadeState fs;
   fs.mode = (argv[2][0] == 'I' || argv[2][0] == 'i') ? 1 : 2;
   fs.color.set(atof(argv[4]), atof(argv[5]), atof(argv[6]));
   fs.duration = atof(argv[3]);
   Vector<PlayerManager::PlayerRep *> &reps = findPlayerManager(manager)->clients;
   int playerId = atoi(argv[1]);
   int sent = 0;
   for (int i = 0; i < reps.size(); i++)
   {
      if (!playerId || reps[i]->id == playerId)
      {
         FadeEvent *ev = new FadeEvent;
         ev->fade = fs;
         ev->address.set(ActionCoordinatorId, reps[i]->id);
         manager->postCurrentEvent(ev);
         sent++;
      }
   }
   sprintf((char *)this + 0xe, "%d", sent);
   return (char *)this + 0xe;
}
