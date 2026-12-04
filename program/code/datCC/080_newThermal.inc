// dc05 2026-12-03 (names GUESS 0.4): newThermal(id, ?, rating, energyRate, radius, strength); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   ThermalDiffuserDefinition *rec = findThermalDiffuserDefinition(defId);
   rec->id = defId;
   rec->type = 0x100;
   rec->rating = atof(argv[3]);
   rec->energyRate = atof(argv[4]);
   rec->radius = atof(argv[5]);
   rec->strength = atof(argv[6]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
