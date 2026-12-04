// dc05 2026-12-03 (names GUESS 0.3): newHardPoint(id, size, type, part, x, y, z, rotMinX, rotMinZ?, ...) finds or creates the 92 B record `id` of the current
// vehicle's +0x48 vector (retail steps 92 B: the header's Vector<HardPointDefinition> says 12 B, STAND-IN cast), sets its type letters, damage part
// (damagePartId(argv[4])), -1.0f, the position (argv[5..7]) and two degree ranges (argv[8],[10] and [9],[11] * kDegToRad), and makes it current (+0x10).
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
      case 'L': case 'l': rec->size = 2; break;
      case 'M': case 'm': rec->size = 1; break;
      case 'S': case 's': rec->size = 0; break;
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
   rec->b14 = 0;
   rec->part = part;
   rec->w10 = -1.0f;
   rec->pos.set(atof(argv[5]), atof(argv[6]), atof(argv[7]));
   rec->rotA.set(atof(argv[8]) * kDegToRad, 0, atof(argv[10]) * kDegToRad);
   rec->rotB.set(atof(argv[9]) * kDegToRad, 0, atof(argv[11]) * kDegToRad);
   F(this)->curHardPoint = (HardPointF *)rec;
}
break;
