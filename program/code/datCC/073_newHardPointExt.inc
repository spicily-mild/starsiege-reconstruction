// written (dc_int 2026-12-03), retail 0x4160c3, 761 B. newHardPointExt(id, size, type, name, x, y, z, rot...): the newHardPoint shape (find or create the 92 B record `id` in
// the current vehicle's +0x48 vector, size letters L/M/S, type letters I/T/B/L, position argv[5..7], two degree ranges argv[8..11]) with a name string copied to +0x14 (argv[4];
// retail compares it with "none" via 0x671af8 and copies only on the branch it takes: GUESS stricmp) and the damage part damagePartId(argv[4]) at +0xc. Names GUESS 0.3.
{
   int part = damagePartId(argv[4]);
   Vector<HPRec> *vec = (Vector<HPRec> *)F(this)->curVehicleMount;
   HPRec *rec = 0;
   int defId = atoi(argv[1]);
   for (int i = 0; i < vec->size(); i++)
      if ((*vec)[i].id == defId) { rec = &(*vec)[i]; break; }
   if (!rec)
   {
      vec->increment();
      rec = &(*vec)[vec->size() - 1];
      memset(rec, 0, sizeof(HPRec));
      rec->id = defId;
   }
   switch (argv[2][0])
   {
      case 'S': case 's': rec->size = 0; break;
      case 'M': case 'm': rec->size = 1; break;
      case 'L': case 'l': rec->size = 2; break;
      default: rec->size = 3; break;
   }
   switch (argv[3][0])
   {
      case 'I': case 'i': rec->type = 4; break;
      case 'T': case 't': rec->type = 0; break;
      case 'B': case 'b': rec->type = 1; break;
      case 'L': case 'l': rec->type = 2; break;
      default: rec->type = 3; break;
   }
   if (stricmp(argv[4], "none") == 0)   // GUESS: the copy happens when the name IS "none" (retail jne skips it otherwise; argument order from the call)
      strcpy((char *)&rec->b14, argv[4]);
   rec->part = part;
   rec->pos.set(atof(argv[5]), atof(argv[6]), atof(argv[7]));
   rec->rotA.set(atof(argv[8]) * kDegToRad, 0, atof(argv[10]) * kDegToRad);
   rec->rotB.set(atof(argv[9]) * kDegToRad, 0, atof(argv[11]) * kDegToRad);
   F(this)->curHardPoint = (HardPointF *)rec;
}
break;
