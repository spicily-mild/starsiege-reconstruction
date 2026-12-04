// written (dc_int 2026-12-03), retail 0x416b9e, 388 B. mountableInfo2(techLevel, techBase, combatValue, mass, size, maxDamage) on the current mountable; shared by ids
// 72,75,78,82,85,93,99,103. techBase letters C 1, H 2, X 4, A 7 (else unchanged); size letters S 0, M 1, L 2, X 3, else 4 and a complaint on globalConsole with the long name.
// STAND-IN dcGetTagString: SimTagDictionary::getString 0x591348 (eax = the plugin's +4 word, edx = the tag; a header request).
if (argc != 7)
{
   con->printf("mountableInfo2 techLevel techBase combatValue mass size maxDamage");
   break;
}
if (!mountSlot_dc05(this))
{
   con->printf("must do newMountable first");
   break;
}
mountSlot_dc05(this)->techLevel = atoi(argv[1]);
switch (argv[2][0])
{
   case 'C': case 'c': mountSlot_dc05(this)->techBase = 1; break;
   case 'H': case 'h': mountSlot_dc05(this)->techBase = 2; break;
   case 'X': case 'x': mountSlot_dc05(this)->techBase = 4; break;
   case 'A': case 'a': mountSlot_dc05(this)->techBase = 7; break;
}
mountSlot_dc05(this)->combatValue = atof(argv[3]);
mountSlot_dc05(this)->mass = atof(argv[4]);
switch (argv[5][0])
{
   case 'S': case 's': mountSlot_dc05(this)->mountSize = 0; break;
   case 'M': case 'm': mountSlot_dc05(this)->mountSize = 1; break;
   case 'L': case 'l': mountSlot_dc05(this)->mountSize = 2; break;
   case 'X': case 'x': mountSlot_dc05(this)->mountSize = 3; break;
   default:
      mountSlot_dc05(this)->mountSize = 4;
      globalConsole->printf("bad size for mountable id %d (%s), must be one of SMLX", mountSlot_dc05(this)->id, dcGetTagString(mgrWord_dc05(this), mountSlot_dc05(this)->longNameTag));
      break;
}
mountSlot_dc05(this)->damage = atof(argv[6]);
break;
