// written (dc02 2026-12-03), retail 0x411b7b, 971 B. newBullet(Abbr, Id, Veloc, Range, PseudoMass, GlowRange, GlowColor R, G, B, Damage, Blast, Concussion%, Elec%, Therm%, Spec%,
// PassthruShield, PassthruArmor, EffectShield, EffectArmor, Shape, TransparentShape, ImpactId, ShieldImpactId [, TerrainImpactId]): the column list is the comment of the 1999 script
// datProjectile.cs (newBullet( ATC, 16, 500, 650, 10, 0, 0,0,0, 150, 0, 1.00, ... "pr_atc.dts", "pr_atcT.dts", IDDTS_IMP_BULLET, IDDTS_SHIELD_EXP, none )). Retail does no argc check.
// Derived values: +0x64 = Veloc; +0x74 = Range / Veloc when Veloc > 0, capped at 30.0 (a lifetime in seconds, GUESS 0.3); +0x130 = +0x74 - +0x12c; glow colour * 1/255
// (long double 0x4188a4); the three shape/impact "none" tests are stricmp (0x671af8). BulletF = local STAND-IN view of ProjDef (offsets read from retail; names GUESS 0.3).
{
   ProjDef *findOrNewProjDef(int id);   // 0x4108a0 (DatPlugin_p1b.cpp)
   int __cdecl stricmp(const char *, const char *);   // 0x671af8
   struct BulletF
   {
      char pad00[4]; char shape[0x20]; char transShape[0x20];                                   // +0x04, +0x24
      int impactId, shieldImpactId, terrainImpactId;                                           // +0x44, +0x48, +0x4c
      char pad50[0x60 - 0x50]; float veloc, termVeloc, pseudoMass, range;                      // +0x60, +0x64, +0x68, +0x6c
      char pad70[0x74 - 0x70]; float lifeTime; char pad78[1]; bool b79; char pad7a[0x80 - 0x7a]; float glowRange; Point3F glowColor;   // +0x74, +0x79, +0x80, +0x84
      char pad90[0x120 - 0x90]; float damage; char pad124[0x12c - 0x124]; float f12c, f130; char pad134[0x140 - 0x134];       // +0x120, +0x12c, +0x130
      float blast, concussion, elec, therm, spec, passShield, passArmor, effShield, effArmor;  // +0x140 .. +0x160
   };
   BulletF *def = (BulletF *)findOrNewProjDef(atoi(argv[2]));
   def->veloc = atof(argv[3]);
   def->range = atof(argv[4]);
   if (def->veloc > 0)
      def->lifeTime = def->range / def->veloc;
   def->pseudoMass = atof(argv[5]);
   def->glowRange = atof(argv[6]);
   def->glowColor.set(atof(argv[7]) / 255, atof(argv[8]) / 255, atof(argv[9]) / 255);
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
   if (!stricmp(argv[20], "none"))
      def->shape[0] = 0;
   else
      strcpy(def->shape, argv[20]);
   if (!stricmp(argv[21], "none"))
      def->transShape[0] = 0;
   else
      strcpy(def->transShape, argv[21]);
   def->impactId = atoi(argv[22]);
   def->shieldImpactId = atoi(argv[23]);
   if (argc > 24)
   {
      if (!stricmp(argv[24], "none"))
         def->terrainImpactId = 0;
      else
         def->terrainImpactId = atoi(argv[24]);
   }
   else
      def->terrainImpactId = def->impactId;
   def->b79 = true;
   def->termVeloc = def->veloc;
   def->lifeTime = min(def->lifeTime, 30.0f);
   def->f130 = def->lifeTime - def->f12c;
}
break;
