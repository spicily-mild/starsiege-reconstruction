// Reconstruction (partial file, twin integration). Retail 1.000 0x50dc4c-0x50dc7a (1 function, 49 B, no _DATA).
// Code from recon/twins/job04.cpp (twin job04, SimExplosionTable::lookup, verified SAME-SHAPE by scripts/twin_verify.py; 0x50dc4c twin).
// Class, member and file names are GUESSES (confidence 0.3). The class list puts this function in another class (HudBaseCtrl...).
// No callees. The real SimExplosionTable::lookup (simExplosionTable.cpp) has another signature; this member is a different name.
// Offsets: recordCount +0x1ac, records +0x1b8; each record is 0x60 bytes with the id first.

struct SimExplosionRecord_g { int id; char _pad[0x5c]; };
struct SimExplosionTable_g
{
   char _pad0[0x1ac];
   int recordCount;
   char _pad1[0x8];
   SimExplosionRecord_g *records;
   SimExplosionRecord_g *lookup(int id);
};

// 0x50dc4c
SimExplosionRecord_g *SimExplosionTable_g::lookup(int id)
{
   int i = 0;
   int *p = (int *)records;
   while (i < recordCount)
   {
      if (id == *p) return (SimExplosionRecord_g *)((char *)records + i * 0x60);
      i++;
      p += 0x18;
   }
   return 0;
}
