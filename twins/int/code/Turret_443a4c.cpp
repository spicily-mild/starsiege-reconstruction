// Reconstruction (partial file, twin integration). Retail 1.000 0x443a4c-0x443a85 (1 function, 58 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03, Turret::processQuery, verified SAME-SHAPE by scripts/twin_verify.py; 0x443a4c twin).
// Class, member and file names are GUESSES (confidence 0.3). All callees are retail functions not in a swapped file
// (the twin's names are kept) except the parent processQuery: StaticShape::processQuery 0x45171c (swapped, staticShape_p1e.cpp,
// 2026-11-21), declared here as a member of a stand-in so the call has the real mangled name.
typedef int Int32;

// 2026-11-24 (lead, after class run turret): the stand-in Turret_g became Turret, and the handlers take the query and return bool
// (retail: each case is `call; ret`, the handler's bool passes through eax), so the calls carry the mangled names of turret_p.h
// (0x443a2c onObjectTransformQuery, turret_p5c.cpp). The other three are unswapped; their names are GUESSES (0.3).
class SimQuery { public: Int32 type; };
struct Turret
{
   bool onObjectTransformQuery(SimQuery *q);   // 0x443a2c, type 0x402
   bool onCollisionImageQuery(SimQuery *q);    // 0x443b78, type 0x407
   bool onRenderQueryImage(SimQuery *q);       // 0x443ac0, type 0x493
   bool onImageTransformQuery(SimQuery *q);    // 0x443a88, type 0x494
   bool processQuery(SimQuery *query);
};
struct StaticShape { bool processQuery(SimQuery *query); };   // the real class is in staticShape_p.h (processQuery is virtual slot 9 there; the call here is direct, as in retail)

// 0x443a4c
bool Turret::processQuery(SimQuery *query)
{
   switch (query->type)
   {
   case 0x402: return onObjectTransformQuery(query);
   case 0x407: return onCollisionImageQuery(query);
   case 0x494: return onImageTransformQuery(query);
   case 0x493: return onRenderQueryImage(query);
   }
   return ((StaticShape *)this)->processQuery(query);
}
