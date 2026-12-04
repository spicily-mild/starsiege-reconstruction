// written (dc03 2026-12-03), retail 0x412fcc, 1153 B
// newMine(Abbr, Id, StartVel, TermVel, Accel, Duration, Arming_Delay, Pseudo_Mass, Proximity, Damage, Blast, Concussion%, Elec%, Therm%, Spec%,
// Passthru_Shield, Passthru_Armor, Effect_v_Shield, Effect_v_Armor, Turn, Cruise_Envelope, name1, name2, ImpactId, Shield_ImpactId [, TerrainImpactId]).
// Same shape as newEnergy (order 022). Member names are GUESSES 0.3 (the scripting project's definition_layouts.md columns); MineF is a local
// STAND-IN view of ProjDef (projectile_p.h has pads at these offsets).
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct MineF
   {
      char pad00[4]; char name4[0x20]; char name24[0x20];
      int impactId, shieldImpactId, terrainImpactId;                       // +0x44, +0x48, +0x4c
      char pad50[0x5c - 0x50]; float accel, velocity, termVel, pseudoMass; // +0x5c .. +0x68
      float f6c, f70, duration; bool b78, b79; char pad7a[0x101 - 0x7a];  // +0x6c, +0x70, +0x74
      bool b101; char pad102[2]; int i104; bool b108; char pad109[3];      // +0x101, +0x104, +0x108
      float turn, turn2; bool b114; char pad115[3]; int i118, i11c;        // +0x10c .. +0x11c
      float damage, proximity; bool b128, b129; char pad12a[2];            // +0x120, +0x124, +0x128
      float armDelay, f130; char pad134; bool b135, b136, b137, b138; char pad139[3];   // +0x12c, +0x130, +0x135 .. +0x138
      float cruise, blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;   // +0x13c .. +0x160
   };
   MineF *def = (MineF *)findOrNewProjDef(atoi(argv[2]));
   def->velocity = atof(argv[3]);
   def->termVel = atof(argv[4]);
   def->accel = atof(argv[5]);
   def->duration = atof(argv[6]);
   def->armDelay = atof(argv[7]);
   def->pseudoMass = atof(argv[8]);
   def->proximity = atof(argv[9]);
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
   def->turn = atof(argv[20]);
   def->cruise = atof(argv[21]);
   if (!stricmp(argv[22], "none"))
      def->name4[0] = 0;
   else
      strcpy(def->name4, argv[22]);
   if (!stricmp(argv[23], "none"))
      def->name24[0] = 0;
   else
      strcpy(def->name24, argv[23]);
   def->impactId = atoi(argv[24]);
   def->shieldImpactId = atoi(argv[25]);
   if (argc > 26)
   {
      if (!stricmp(argv[26], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[26]);
   }
   else
      def->terrainImpactId = def->impactId;
   def->b129 = true;
   def->b128 = true;
   def->b135 = true;
   def->duration = (min)(def->duration, 30.0f);
   def->f130 = def->duration - def->armDelay;
   if (def->turn > 0)
   {
      def->b108 = true;
      def->turn2 = def->turn;
   }
   def->i118 = 0;
   def->b114 = true;
   def->i11c = 2;
   def->i104 = 1;
   def->b78 = true;
   def->b79 = true;
   def->b136 = true;
   def->b138 = true;
   def->b137 = true;
   def->f70 = def->armDelay * def->velocity;
   def->f6c = def->duration * def->velocity;
   def->b101 = true;
}
break;
