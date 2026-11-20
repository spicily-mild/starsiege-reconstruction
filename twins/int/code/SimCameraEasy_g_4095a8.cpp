// Reconstruction (partial file, twin integration). Retail 1.000 0x4095a8-0x4095c5 (1 function, 30 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: SimCameraEasy::processQuery, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the easy camera's query dispatch (two cases, default false).
// The two handlers are delinked (any name). No virtual, no vtable, no string literals.
struct CQuery_g { int type; };
class SimCameraEasy_g {
public:
   bool onA(CQuery_g* q);
   bool onB(CQuery_g* q);
   bool processQuery(CQuery_g* q);
};

// 0x4095a8
bool SimCameraEasy_g::processQuery(CQuery_g* q)
{
   switch (q->type) {
      case 0x400: return onA(q);
      case 0x401: return onB(q);
      default: return false;
   }
}
