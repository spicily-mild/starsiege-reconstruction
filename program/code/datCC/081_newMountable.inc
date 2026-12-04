// written (dc_int 2026-12-03), retail 0x416999, 157 B. newMountable(id, typeName): creates a plain MountableDefinition (inline ctor: +0x24 = 0, +0xb0 = 1), type from the
// component-type name, registers it (0x4192dc) and makes it the current mountable (+0x3c). Names GUESS 0.3.
{
   int defId = atoi(argv[1]);
   MountableDefinition *rec = new MountableDefinition;
   rec->id = defId;
   rec->type = componentTypeFromName(argv[2]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
