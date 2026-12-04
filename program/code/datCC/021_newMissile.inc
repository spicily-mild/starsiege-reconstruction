// written (dc03 2026-12-03), retail 0x411f46, 2010 B
// newMissile(Abbr, Id, StartVel, TermVel, Accel, Range, Min_Range, Pseudo_Mass, Glow_Range, glow R, G, B, Damage, Blast, Concussion%, Elec%, Therm%,
// Spec%, Passthru_Shield, Passthru_Armor, Effect_v_Shield, Effect_v_Armor, type (H/h/T/t = +0x10a, R/r = +0x109), Turn_Rate, Rate1_Timeout, Jitter,
// flag, flag, Cruise_Envelope, flag, flag, name1, name2, ImpactId, Shield_ImpactId [, TerrainImpactId]). Roles from the scripting project's
// definition_layouts.md columns (newMissile rows); member names are GUESSES 0.3; MissileF is a local STAND-IN view of ProjDef.
// Physics: the time to reach TermVel is t = (TermVel - StartVel) / Accel (0x130 = flight time); if the range minus the minimum range is within the
// distance d = v t + 0.5 a t t, the time follows from v^2 + 2 a s (m_sqrt), else d plus the rest at TermVel; no acceleration: s / v.
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct MissileF
   {
      char pad00[4]; char name4[0x20]; char name24[0x20];
      int impactId, shieldImpactId, terrainImpactId;                       // +0x44, +0x48, +0x4c
      char pad50[0x5c - 0x50]; float accel, velocity, termVel, pseudoMass; // +0x5c .. +0x68
      float range, minRange, duration; bool b78, b79, b7a; char pad7b; bool b7c; char pad7d[3];   // +0x6c, +0x70, +0x74, +0x78 ..
      float glow; Point3F color; char pad90[0x104 - 0x90];                 // +0x80, +0x84
      int i104; bool b108, b109, b10a; char pad10b; float turn, turn2; char pad114[4]; float f118; int i11c;   // +0x104 .. +0x11c
      float damage; char pad124[0x129 - 0x124]; bool b129; char pad12a[2];     // +0x120, +0x129
      float f12c, f130; char pad134[2]; bool b136; char pad137; bool b138; char pad139[3];   // +0x12c, +0x130, +0x136, +0x138
      float cruise, blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;   // +0x13c .. +0x160
   };
   MissileF *def = (MissileF *)findOrNewProjDef(atoi(argv[2]));
   def->velocity = atof(argv[3]);
   def->termVel = atof(argv[4]);
   if (def->termVel <= def->velocity)
   {
      def->termVel = def->velocity;
      def->accel = 0;
   }
   else
      def->accel = atof(argv[5]);
   def->range = atof(argv[6]);
   def->minRange = atof(argv[7]);
   if (def->accel > 0)
   {
      float t = (def->termVel - def->velocity) / def->accel;
      float d = def->velocity * t + 0.5f * def->accel * t * t;
      if (def->range - def->minRange <= d)
      {
         float q = def->velocity * def->velocity;
         q = 2.0f * def->accel * (def->range - def->minRange) + q;
         float e = m_sqrt(q) - def->velocity;
         e /= def->accel;
         def->f130 = e;
      }
      else
         def->f130 = (def->range - def->minRange - d) / def->termVel + t;
   }
   else
      def->f130 = (def->range - def->minRange) / def->velocity;
   if (def->minRange > 0)
      def->f12c = def->minRange / def->velocity;
   def->pseudoMass = atof(argv[8]);
   def->glow = atof(argv[9]);
   def->color.set(atof(argv[10]) * (1.0L / 255), atof(argv[11]) * (1.0L / 255), atof(argv[12]) * (1.0L / 255));
   def->damage = atof(argv[13]);
   def->blast = atof(argv[14]);
   def->concussion = atof(argv[15]);
   def->elec = atof(argv[16]);
   def->therm = atof(argv[17]);
   def->spec = atof(argv[18]);
   def->passShield = atof(argv[19]);
   def->passArmor = atof(argv[20]);
   def->effShield = atof(argv[21]);
   def->effArmor = atof(argv[22]);
   switch (argv[23][0])
   {
      case 'H': case 'h': case 'T': case 't':
         def->b10a = true;
         break;
      case 'R': case 'r':
         def->b109 = true;
         break;
   }
   def->turn = atof(argv[24]);
   def->f118 = atof(argv[25]);
   def->turn2 = atof(argv[26]);
   def->b136 = (argv[27][0] == 'T' || argv[27][0] == 't') ? true : false;
   def->b138 = (argv[28][0] == 'T' || argv[28][0] == 't') ? true : false;
   def->cruise = atof(argv[29]);
   def->b7a = (argv[30][0] == 'T' || argv[30][0] == 't') ? true : false;
   def->i11c = (argv[31][0] == 'T' || argv[31][0] == 't') ? 2 : 1;
   if (!stricmp(argv[32], "none"))
      def->name4[0] = 0;
   else
      strcpy(def->name4, argv[32]);
   if (!stricmp(argv[33], "none"))
      def->name24[0] = 0;
   else
      strcpy(def->name24, argv[33]);
   def->impactId = atoi(argv[34]);
   def->shieldImpactId = atoi(argv[35]);
   if (argc > 36)
   {
      if (!stricmp(argv[36], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[36]);
   }
   else
      def->terrainImpactId = def->impactId;
   def->b129 = true;
   def->duration = 30.0f;
   def->f12c = (min)(def->f12c, def->duration);
   def->f130 = (min)(def->f130, def->duration - def->f12c);
   def->f118 = (min)(def->f118, def->f130);
   def->b108 = true;
   def->b7c = true;
   def->b78 = true;
   def->b79 = true;
   def->i104 = 1;
}
break;
