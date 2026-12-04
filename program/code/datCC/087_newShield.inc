// dc05 2026-12-03 (names GUESS 0.4): newShield(id, chargeLimit, chargeRate, decayTime, constant): also the current shield (+0x34); find or create, register (0x4192dc), current mountable (+0x3c).
{
   int defId = atoi(argv[1]);
   ShieldDefinition *rec = findShieldDefinition(defId);
   rec->id = defId;
   rec->type = 8;
   rec->chargeLimit = atof(argv[2]);
   rec->chargeRate = atof(argv[3]);
   rec->decayTime = atof(argv[4]);
   rec->constant = atof(argv[5]);
   curShieldSlot(this) = rec;
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
