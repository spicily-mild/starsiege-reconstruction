// dc05 2026-12-03 (names GUESS 0.4): newCapacitor(id, typeName, f0b4, f0b8, f0bc); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   CapacitorDefinition *rec = findCapacitorDefinition(defId);
   rec->id = defId;
   rec->type = componentTypeFromName(argv[2]);
   rec->f0b4 = atof(argv[3]);
   rec->f0b8 = atof(argv[4]);
   rec->f0bc = atof(argv[5]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
