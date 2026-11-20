// Reconstruction (partial file, twin integration). Retail 1.000 0x44cc30-0x44cc5e (1 function, 47 B, no _DATA).
// Code from recon/twins/job10.cpp (twin job10, J10I44cc30::processEvent, verified SAME-SHAPE by scripts/twin_verify.py; 0x44cc30 twin).
// Class, member and file names are GUESSES (confidence 0.3). The default case is the real SimObject::processEvent
// (swapped simBase.cpp, 0x57f878), declared minimally with its real name and signature (const SimEvent *).
// The three case bodies evA, evB, evC are retail members (not swapped). No virtual function is defined here.

class SimEvent;
class SimObject
{
public:
   void processEvent(const SimEvent *e);   // real member, swapped simBase.cpp
};

struct J10Event { int size; int type; };
struct J10I44cc30
{
   void processEvent(J10Event *e);
   void evA();
   void evB();
   void evC();
};

// 0x44cc30
void J10I44cc30::processEvent(J10Event *e) {
   switch (e->type) {
      case 0x40a: evB(); return;
      case 0x401: evA(); return;
      case 0x433: evC(); return;
      default: reinterpret_cast<SimObject *>(this)->processEvent(reinterpret_cast<const SimEvent *>(e)); return;
   }
}
