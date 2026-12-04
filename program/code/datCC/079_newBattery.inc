// dc05 2026-12-03 (names GUESS 0.4): newBattery(id, ?, capacity): find or create the BatteryDefinition, type 0x4000, +0xb4 = argv[3], register it, current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   BatteryDefinition *rec = findBatteryDefinition(defId);
   rec->id = defId;
   rec->type = 0x4000;
   rec->f0b4 = atof(argv[3]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
