// written (dc03 2026-12-03), retail 0x412720, 1005 B
// newEnergy(Abbr, Id, StartVel, Range, Pseudo_Mass, GlowRng, ColorR, G, B, Damage, Blast, Concussion%, Elec%, Therm%, Spec%, Passthru_Shield,
// Passthru_Armor, Effect_v_Shield, Effect_v_Armor, flag, name1, name2, ImpactId, Shield_ImpactId [, TerrainImpactId]): find or make the projectile
// definition `Id` (findOrNewProjDef 0x4108a0) and fill it. Column names from the 1999 data scripts via the scripting project's
// definition_layouts.md; member names are GUESSES 0.3 (ProjDef has pads there: local view struct EnergyD, STAND-IN).
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct EnergyD
   {
      char pad00[4]; char name4[0x20]; char name24[0x20];
      int impactId; int shieldImpactId; int terrainImpactId;   // +0x44 .. +0x4c
      char pad50[0x60 - 0x50]; float velocity; float pad64; float pseudoMass; float range; float pad70; float duration; char pad78; char pad79[2]; char flag7b;
      char pad7c[4]; float glow; Point3F color; char pad90[0x120 - 0x90]; float damage;
      char pad124[0x12c - 0x124]; float f12c; float f130; char pad134[0x140 - 0x134]; float blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;
   };
   ProjDef *p = findOrNewProjDef(atoi(argv[2]));
   EnergyD *def = (EnergyD *)p;
   def->velocity = atof(argv[3]);
   def->range = atof(argv[4]);
   if (def->velocity > 0)
      def->duration = def->range / def->velocity;
   def->pseudoMass = atof(argv[5]);
   def->glow = atof(argv[6]);
   def->color.set(atof(argv[7]) * (1.0L / 255), atof(argv[8]) * (1.0L / 255), atof(argv[9]) * (1.0L / 255));   // 1/255: retail 0x4188a4, 80-bit
   def->damage = atof(argv[10]);
   def->blast = atof(argv[11]);
   def->concussion = atof(argv[12]);
   def->elec = atof(argv[13]);
   def->therm = atof(argv[14]);
   def->spec = atof(argv[15]);
   def->passShield = atof(argv[16]);
   def->passArmor = atof(argv[17]);
   def->effShield = atof(argv[18]);
   def->effArmor = atof(argv[19]);
   def->flag7b = (argv[20][0] == 'T' || argv[20][0] == 't') ? true : false;
   if (!stricmp(argv[21], "none"))
      def->name4[0] = 0;
   else
      strcpy(def->name4, argv[21]);
   if (!stricmp(argv[22], "none"))
      def->name24[0] = 0;
   else
      strcpy(def->name24, argv[22]);
   def->impactId = atoi(argv[23]);
   def->shieldImpactId = atoi(argv[24]);
   if (argc > 25)
   {
      if (!stricmp(argv[25], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[25]);
   }
   else
      def->terrainImpactId = def->impactId;
   *(char *)&def->pad78 = 1;
   def->pad64 = def->velocity;
   def->duration = (min)(def->duration, 30.0f);
   def->f130 = def->duration - def->f12c;
}
break;
