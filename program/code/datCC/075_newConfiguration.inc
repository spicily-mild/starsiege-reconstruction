// written (dc_int 2026-12-03), retail 0x4164dc, 235 B. newConfiguration(partA, partB, value): finds or appends the 12 B record (damagePartId(argv[1]), damagePartId(argv[2]))
// in the current vehicle's +0x50 vector and sets its float to argv[3]. Names GUESS 0.3 (shape of newComponent). Not exact: retail keeps the found record in esi (this is dead
// by then), ours spills it (86.6% switch_cases; variants: record before vector, pointer found by index).
{
   int partA = damagePartId(argv[1]);
   int partB = damagePartId(argv[2]);
   Vector<CfgRecDC> *vec = (Vector<CfgRecDC> *)F(this)->curVehicleV50;
   CfgRecDC *rec = 0;
   for (int i = 0; i < vec->size(); i++)
      if ((*vec)[i].partA == partA && (*vec)[i].partB == partB) { rec = &(*vec)[i]; break; }
   if (rec == 0)
   {
      vec->increment();
      rec = &(*vec)[vec->size() - 1];
   }
   rec->partA = partA;
   rec->partB = partB;
   rec->value = atof(argv[3]);
}
break;
