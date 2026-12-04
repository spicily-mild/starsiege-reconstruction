// written (dc_int 2026-12-03), retail 0x4163bc, 288 B. newComponent(vehicleSlotPart, partKey, damagePart, value, idTag): finds or appends the 20 B record keyed by
// damagePartId(argv[1]) in the current vehicle's +0x4c vector; fills it; an id tag of 0 prints a complaint on globalConsole with the vehicle's id. Names GUESS 0.3.
{
   int partA = damagePartId(argv[1]);
   int partB = damagePartId(argv[2]);
   Vector<CompRecDC> *vec = (Vector<CompRecDC> *)F(this)->curVehicleV4c;
   CompRecDC *rec = 0;
   for (int i = 0; i < vec->size(); i++)
      if ((*vec)[i].partA == partA) { rec = &(*vec)[i]; break; }
   if (!rec)
   {
      vec->increment();
      rec = &(*vec)[vec->size() - 1];
   }
   rec->partA = partA;
   rec->partB = partB;
   rec->part = damagePartId(argv[3]);
   rec->value = atof(argv[4]);
   rec->idTag = atoi(argv[5]);
   if (rec->idTag == 0)
      globalConsole->printf("NewComponent:: no id tag on component %s on vehicle id %d", argv[1], F(this)->curVehicle->id);
}
break;
