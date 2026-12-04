// written (dc03 2026-12-03), retail 0x412b0d, 1215 B
// newBeam(Abbr, Id, Range?, Beam_Length, Max_Length?, Bitmap-flag, Turn, Jitter, StartVel, Pseudo_Mass, base, Var%, Blast, Concussion%, Elec%, Therm%,
// Spec%, Passthru_Shield, Passthru_Armor, Effect_v_Shield, Effect_v_Armor, flag, Near_Width, Far_Width, name1, name2, glow R, G, B, Alpha_Impact_ID,
// ImpactId, Shield_ImpactId [, TerrainImpactId]). Argument roles come from the scripting project's definition_layouts.md columns (newBeam rows:
// 0x08 Bitmap, 0x94 Var% (scaled), 0x9c Near_Width, 0xa0 Far_Width, 0xf4 Alpha_Impact_ID, 0xf8 Beam_Length, 0x10c Turn, 0x110 Jitter); member names are
// GUESSES 0.3; BeamF is a local STAND-IN view of ProjDef. Var%: 0x94 = (1 + 0.01 * var) * base, 0x98 = (1 - 0.01 * var) * base (constants 0x4188b8
// long double 0.01 and 0x4188c4 float 1.0).
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct BeamF
   {
      char pad00[4]; char name4[0x20]; char name24[0x20];
      int impactId, shieldImpactId, terrainImpactId;                       // +0x44, +0x48, +0x4c
      char pad50[0x60 - 0x50]; float f60; float pad64; float pseudoMass; float range; // +0x60, +0x64, +0x68, +0x6c
      char pad70[0x7b - 0x70]; bool b7b; char pad7c[0x80 - 0x7c]; int i80;  // +0x7b, +0x80
      char pad84[0x90 - 0x84]; bool b90; char pad91[3]; float f94, f98, f9c, fa0; bool ba4; char name_a5[0x20]; char name_c5[0x23];   // +0x90 .. +0xe8
      Point3F color; float falpha; float lenF8; float limitFC; char pad100; char pad101[7]; bool b108; char pad109[3];   // +0xe8, +0xf4, +0xf8, +0xfc, +0x100, +0x108
      float turn, jitter; char pad114[0x140 - 0x114];                      // +0x10c, +0x110
      float blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;   // +0x140 .. +0x160
   };
   BeamF *def = (BeamF *)findOrNewProjDef(atoi(argv[2]));
   def->b90 = true;
   def->range = atof(argv[3]);
   def->lenF8 = atof(argv[4]);
   def->limitFC = min(def->range, (float)atof(argv[5]));
   def->b108 = (argv[6][0] == 'T' || argv[6][0] == 't') ? true : false;
   def->turn = atof(argv[7]);
   def->jitter = atof(argv[8]);
   def->f60 = atof(argv[9]);
   def->pseudoMass = atof(argv[10]);
   float base = atof(argv[11]);
   float var = atof(argv[12]);
   def->f94 = (0.01L * var + 1.0f) * base;
   def->f98 = (1.0f - 0.01L * var) * base;
   def->blast = atof(argv[13]);
   def->concussion = atof(argv[14]);
   def->elec = atof(argv[15]);
   def->therm = atof(argv[16]);
   def->spec = atof(argv[17]);
   def->passShield = atof(argv[18]);
   def->passArmor = atof(argv[19]);
   def->effShield = atof(argv[20]);
   def->effArmor = atof(argv[21]);
   def->b7b = (argv[22][0] == 'T' || argv[22][0] == 't') ? true : false;
   def->f9c = atof(argv[23]);
   def->fa0 = atof(argv[24]);
   if (!stricmp(argv[25], "none"))
   {
      def->ba4 = false;
      def->name_a5[0] = 0;
      def->name_c5[0] = 0;
   }
   else
   {
      def->ba4 = true;
      strcpy(def->name_a5, argv[25]);
      strcpy(def->name_c5, argv[26]);
   }
   def->color.set(atof(argv[27]) * (1.0L / 255), atof(argv[28]) * (1.0L / 255), atof(argv[29]) * (1.0L / 255));
   def->falpha = atof(argv[30]);
   def->impactId = atoi(argv[31]);
   def->shieldImpactId = atoi(argv[32]);
   if (argc > 33)
   {
      if (!stricmp(argv[33], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[33]);
   }
   else
      def->terrainImpactId = def->impactId;
   def->pad100 = 0;
   def->pad64 = def->f60;
   def->i80 = 0;
}
break;
