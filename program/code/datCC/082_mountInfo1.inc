// written (dc_int 2026-12-03), retail 0x416a36, 360 B. mountableInfo1(shortNameTag, longNameTag, smBmp, smDsabldBmp, lgBmp, lgDsabldBmp [, spec]) on the current mountable (+0x3c);
// shared by ids 71,74,77,81,84,92,98,102 (the <type>Info1 commands). The argc test is dead code in retail (argc < 7 && argc > 8), written as retail has it. A 7th... the 8th
// argument (argc == 8) is the specTag (+0x20), else 0. Names from mountable_p.h.
if (argc < 7 && argc > 8)
{
   con->printf("mountableInfo1 shortNameTag longNameTag smBmp smDsabldBmp lgBmp lgDsabldBmp");
   break;
}
if (!mountSlot_dc05(this))
{
   con->printf("must do newWeapon first");
   break;
}
mountSlot_dc05(this)->shortNameTag = atoi(argv[1]);
mountSlot_dc05(this)->longNameTag = atoi(argv[2]);
strcpy(mountSlot_dc05(this)->smallBmp, argv[3]);
strcpy(mountSlot_dc05(this)->smallDisBmp, argv[4]);
strcpy(mountSlot_dc05(this)->largeBmp, argv[5]);
strcpy(mountSlot_dc05(this)->largeDisBmp, argv[6]);
mountSlot_dc05(this)->specTag = 0;
if (argc == 8)
   mountSlot_dc05(this)->specTag = atoi(argv[7]);
break;
