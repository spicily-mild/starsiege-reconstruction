// Reconstruction (partial file, twin integration). Retail 1.000 0x559674-0x5596a2 (1 function, 47 B, no _DATA).
// Code from recon/twins/job09.cpp (twin job09, T08::processEvent at 0x559674, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The default case is the real SimObject::processEvent
// (swapped simBase.cpp, 0x57f878), declared minimally with its real name and signature (const SimEvent *).
// The three case bodies are retail members (not swapped). No virtual function is defined here.

class SimEvent;
class SimObject
{
public:
   void processEvent(const SimEvent *e);   // real member, swapped simBase.cpp
};

struct ChatSchedEvent_g { int _v; int type; };
struct ChatScheduler_g
{
   void onA();
   void onB();
   void onC();
   void processEvent(const ChatSchedEvent_g *e);
};

// 0x559674
void ChatScheduler_g::processEvent(const ChatSchedEvent_g *e)
{
   switch (e->type) {
      case 0x401: onA(); return;
      case 0x450: onB(); return;
      case 0x46c: onC(); return;
   }
   reinterpret_cast<SimObject *>(this)->processEvent(reinterpret_cast<const SimEvent *>(e));
}
