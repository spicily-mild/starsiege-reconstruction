// order 055 editWG (id 36), retail 0x4b3fca, 497 B. Locals GUESSES (0.2). Finds the first Vehicle whose flags5d8 bit 1 is set (the player's own vehicle,
// GUESS 0.3), clears the weapon group argv[1] ('A'..'D') and sets the mounts '1'... named by the remaining arguments. The iterator lives to the
// end of the case (retail runs its destructor 0x5914bc on every exit path).
if (argc == 1)
{
   con->printf("editWG:  group[A|B|C] wp1 wp2 wp3...");
   break;
}
{
   Vehicle *veh = 0;
   SimSetIterator it(manager);
   for (; *it; ++it)
   {
      veh = dynamic_cast<Vehicle *>(*it);
      if (veh && veh->flags5d8.test(1))
         break;
      veh = 0;
   }
   if (veh)
   {
      WeaponArray *weaponArray = veh->weapons;
      if (!weaponArray)
         break;
      int group = argv[1][0] - 'A';
      if (group < 0 || group > 3)
      {
         con->printf("editWG:  illegal weapon group");
         break;
      }
      WeaponGroup *wg = weaponArray->getGroup(group);
      wg->clear();
      for (int i = 0; i < argc - 2; i++)
         wg->setMember(argv[i + 2][0] - '1', true);
   }
   else
      con->printf("editWG:  player not found");
}
break;
