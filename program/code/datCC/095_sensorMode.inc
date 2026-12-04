// written (dc06 2026-12-03), retail 0x417626, 280 B. sensorMode(a|p, 11 floats): 'a'/'A' = the block at sensor +0xb8, else +0xe8 (active/passive GUESS 0.3);
// the 11 floats are the arguments 2..12, stored one by one (retail has no loop).
{
   float *m = (argv[1][0] == 'a' || argv[1][0] == 'A') ? (float *)((char *)this->curSensor + 0xb8) : (float *)((char *)this->curSensor + 0xe8);
   m[0] = atof(argv[2]);
   m[1] = atof(argv[3]);
   m[2] = atof(argv[4]);
   m[3] = atof(argv[5]);
   m[4] = atof(argv[6]);
   m[5] = atof(argv[7]);
   m[6] = atof(argv[8]);
   m[7] = atof(argv[9]);
   m[8] = atof(argv[10]);
   m[9] = atof(argv[11]);
   m[10] = atof(argv[12]);
}
break;
