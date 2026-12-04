// written (dc_int 2026-12-03), retail 0x417210, 588 B. newComputer(id, typeName, f0b4, f0b8, a, b, c): needs 9 words in argv (argc 9); find or create the ComputerDefinition
// (0x40e0f8), type from the component-type name, +0xb4 = argv[3] (silently ignored, nothing registered, unless 0 <= value <= 1: compares with 1.0f at 0x4188c4 and 0.0f at 0x4188a0),
// +0xb8 = argv[4]; the last three (+0xbc, +0xc0, +0xc4, +0xc8 from argv[5..8]) are floats, or 't' -> 0, 'f' -> 2.0 (GUESS: true / false words of the script). Names GUESS 0.3.
{
   if (argc != 9)
      break;
   int defId = atoi(argv[1]);
   ComputerDefinition *rec = findComputerDefinition(defId);
   rec->id = defId;
   rec->type = componentTypeFromName(argv[2]);
   rec->f0b4 = atof(argv[3]);
   if (rec->f0b4 > 1.0f)
      break;
   if (rec->f0b4 < 0.0f)
      break;
   rec->f0b8 = atof(argv[4]);
   if (tolower(argv[5][0]) == 't')
      rec->f0bc = 0.0f;
   else if (tolower(argv[5][0]) == 'f')
      rec->f0bc = 2.0f;
   else
      rec->f0bc = atof(argv[5]);
   if (tolower(argv[6][0]) == 't')
      rec->f0c0 = 0.0f;
   else if (tolower(argv[6][0]) == 'f')
      rec->f0c0 = 2.0f;
   else
      rec->f0c0 = atof(argv[6]);
   if (tolower(argv[7][0]) == 't')
      rec->f0c4 = 0.0f;
   else if (tolower(argv[7][0]) == 'f')
      rec->f0c4 = 2.0f;
   else
      rec->f0c4 = atof(argv[7]);
   if (tolower(argv[8][0]) == 't')
      rec->f0c8 = 0.0f;
   else if (tolower(argv[8][0]) == 'f')
      rec->f0c8 = 2.0f;
   else
      rec->f0c8 = atof(argv[8]);
   setComponentDefinition(defId, rec, mgrWord_dc05(this));
   mountSlot_dc05(this) = rec;
}
break;
