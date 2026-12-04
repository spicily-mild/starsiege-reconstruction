// written (dc04 2026-12-03), retail 0x41344d, 848 B. newBomb(Abbr?, Id, TermVel, Pseudo_Mass, Damage, Blast, Concussion%, Elec%, Therm%, Spec%, Passthru_Shield, Passthru_Armor, Effect_v_Shield,
// Effect_v_Armor, Turn, name1, name2, ImpactId, Shield_ImpactId [, TerrainImpactId]): the twin of newMine (order 024) without velocity/accel/duration columns. BombF = STAND-IN view of ProjDef (as MineF); names GUESS 0.3.
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct BombF
   {
      char pad00[4]; char name4[0x20]; char name24[0x20];
      int impactId, shieldImpactId, terrainImpactId;                       // +0x44, +0x48, +0x4c
      char pad50[0x5c - 0x50]; float accel, velocity, termVel, pseudoMass; // +0x5c .. +0x68
      float f6c, f70, duration; bool b78, b79; char pad7a[0x101 - 0x7a];  // +0x6c, +0x70, +0x74
      bool b101; char pad102[2]; int i104; bool b108; char pad109[3];      // +0x101, +0x104, +0x108
      float turn, turn2; bool b114; char pad115[3]; float f118; int i11c;        // +0x10c .. +0x11c
      float damage, proximity; bool b128, b129; char pad12a[2];            // +0x120, +0x124, +0x128
      float armDelay, f130; char pad134; bool b135, b136, b137, b138; char pad139[3];   // +0x12c, +0x130, +0x135 .. +0x138
      float cruise, blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;   // +0x13c .. +0x160
   };
   BombF *def = (BombF *)findOrNewProjDef(atoi(argv[2]));
   def->termVel = atof(argv[3]);
   def->pseudoMass = atof(argv[4]);
   def->damage = atof(argv[5]);
   def->blast = atof(argv[6]);
   def->concussion = atof(argv[7]);
   def->elec = atof(argv[8]);
   def->therm = atof(argv[9]);
   def->spec = atof(argv[10]);
   def->passShield = atof(argv[11]);
   def->passArmor = atof(argv[12]);
   def->effShield = atof(argv[13]);
   def->effArmor = atof(argv[14]);
   def->turn = atof(argv[15]);
   if (!stricmp(argv[16], "none"))
      def->name4[0] = 0;
   else
      strcpy(def->name4, argv[16]);
   if (!stricmp(argv[17], "none"))
      def->name24[0] = 0;
   else
      strcpy(def->name24, argv[17]);
   def->impactId = atoi(argv[18]);
   def->shieldImpactId = atoi(argv[19]);
   if (argc > 20)
   {
      if (!stricmp(argv[20], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[20]);
   }
   else
      def->terrainImpactId = def->impactId;
   def->armDelay = def->f130 = def->duration = 30.0f;   // retail stores the third of the chain from a stale register (the ProjDef pointer): as the compiler does
   if (def->turn > 0)
   {
      def->b108 = true;
      def->f118 = def->turn2 = def->turn;
   }
   def->i11c = 2;
   def->i104 = 1;
   def->f70 = def->b79 = def->b78 = true;
   def->f6c = def->duration * def->termVel;
}
break;
