// written (dc_skel 2026-12-03), retail 0x416718, 125 B
{
   int i = F(this)->curArmor->specialCount++;
   F(this)->curArmor->special[i].id = atoi(argv[1]);
   F(this)->curArmor->special[i].f0 = atof(argv[2]);
   F(this)->curArmor->special[i].f1 = atof(argv[3]);
}
break;
