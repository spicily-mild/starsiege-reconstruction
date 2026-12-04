// dc05 2026-12-03 (names GUESS 0.4): newCloak(id, f0b4 (percent: * 0.01), f0b8, f0bc, f0c0, f0c4); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   CloakDefinition *rec = findCloakDefinition(defId);
   rec->id = defId;
   rec->type = 0x40;
   rec->f0b4 = atof(argv[2]) * 0.01L;
   rec->f0b8 = atof(argv[3]);
   rec->f0bc = atof(argv[4]);
   rec->f0c0 = atof(argv[5]);
   rec->f0c4 = atof(argv[6]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
