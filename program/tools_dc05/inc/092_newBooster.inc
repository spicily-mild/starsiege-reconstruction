// dc05 2026-12-03 (names GUESS 0.4): newBooster(id, typeName, f0b4, capacity, drain, resource); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   BoosterDefinition *rec = findBoosterDefinition(defId);
   rec->id = defId;
   rec->type = componentTypeFromName(argv[2]);
   rec->f0b4 = atof(argv[3]);
   rec->capacity = atof(argv[4]);
   rec->drain = atof(argv[5]);
   rec->resource = atof(argv[6]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
