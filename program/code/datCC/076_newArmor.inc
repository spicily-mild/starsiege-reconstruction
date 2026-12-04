// written (dc_int 2026-12-03), retail 0x4165c7, 337 B. newArmor(id, ?, 9 floats): find or create the ArmorDefinition (0x40d9d8), type 1, no limits, the nine floats
// in the order +0xb4 +0xc0 +0xcc +0xb8 +0xc4 +0xd0 +0x154 shiftRate fillRate, f24 = 1; registered (0x4192dc), current mountable (+0x3c) and armor (+0x30). Names GUESS 0.3.
{
   int defId = atoi(argv[1]);
   ArmorDefinition *rec = findArmorDefinition(defId);
   rec->id = defId;
   rec->type = 1;
   rec->limitCount = 0;
   rec->f0b4 = atof(argv[3]);
   rec->f0c0 = atof(argv[4]);
   rec->f0cc = atof(argv[5]);
   rec->f0b8 = atof(argv[6]);
   rec->f0c4 = atof(argv[7]);
   rec->f0d0 = atof(argv[8]);
   rec->f154 = atof(argv[9]);
   rec->shiftRate = atof(argv[10]);
   rec->fillRate = atof(argv[11]);
   rec->f24 = 1;
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
   F(this)->curArmor = (ArmorF *)rec;
}
break;
