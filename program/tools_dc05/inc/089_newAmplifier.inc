// dc05 2026-12-03 (names GUESS 0.4): newAmplifier(id, ?, f0b4); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   ShieldAmplifierDefinition *rec = findShieldAmplifierDefinition(defId);
   rec->id = defId;
   rec->type = 0x80000;
   rec->f0b4 = atof(argv[3]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
