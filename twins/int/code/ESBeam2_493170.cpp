// Reconstruction (partial file, twin integration). Retail 1.000 0x493170-0x493191 (1 function, 34 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: ESBeam processEvent, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the beam's event handler, with the base's processEvent.
// The base call is real: SimObject::processEvent(const SimEvent*) (swapped simBase.cpp, 0x57f878), declared minimally
// with its real mangled name. No virtual specifiers (no vtable here). onA and onB are delinked (any name).
struct SimEvent { int _vp; int type; };
class SimObject { public: bool processEvent(const SimEvent *e); };
class ESBeam2 : public SimObject {
public:
   bool onA(const SimEvent *e);
   bool onB(const SimEvent *e);
   bool processEvent(const SimEvent *e);
};

// 0x493170
bool ESBeam2::processEvent(const SimEvent *e)
{
   switch (e->type) {
      case 0x40a: return onB(e);
      case 0x401: return onA(e);
   }
   return SimObject::processEvent(e);
}
