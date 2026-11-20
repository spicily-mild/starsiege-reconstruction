// Reconstruction (partial file, twin integration). Retail 1.000 0x443a4c-0x443a85 (1 function, 58 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03, Turret::processQuery, verified SAME-SHAPE by scripts/twin_verify.py; 0x443a4c twin).
// Class, member and file names are GUESSES (confidence 0.3). All callees are retail functions not in a swapped file
// (the twin's names are kept); the parent processQuery is a free function taking this.
typedef int Int32;

struct SimQuery_g { Int32 type; };
struct Turret_g
{
   void onObjectTransformQuery_g();
   void onCollisionImageQuery_g();
   void onRenderQueryImage_g();
   void onImageTransformQuery_g();
   void processQuery(SimQuery_g *query);
};
void Turret__parentProcessQuery(void *self, SimQuery_g *query);

// 0x443a4c
void Turret_g::processQuery(SimQuery_g *query)
{
   switch (query->type)
   {
   case 0x402: onObjectTransformQuery_g(); return;
   case 0x407: onCollisionImageQuery_g(); return;
   case 0x494: onImageTransformQuery_g(); return;
   case 0x493: onRenderQueryImage_g(); return;
   }
   Turret__parentProcessQuery(this, query);
}
