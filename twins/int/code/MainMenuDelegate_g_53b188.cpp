// Reconstruction (partial file, twin integration). Retail 1.000 0x53b188-0x53b1a7 (1 function, 32 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11: two-case processEvent, verified SAME-SHAPE by scripts/twin_verify.py;
// the twin's similarity is 87.0 but its verdict is SAME-SHAPE, and the relink decides).
// Class, member and file names are GUESSES (confidence 0.3): the main menu delegate's event handler (class SimGui::MainMenuDelegate).
// The base call is real: SimObject::processEvent(const SimEvent*) (swapped simBase.cpp, 0x57f878), declared minimally.
// No virtual specifier here (no vtable); the two handlers are delinked (any name).
struct SimEvent { int _vp; int type; };
class SimObject { public: bool processEvent(const SimEvent *event); };
class MainMenuDelegate_g : public SimObject {
public:
   bool processEvent(const SimEvent *event);
   bool onSimActionEvent(const SimEvent *event);
   bool onSimMessageEvent(const SimEvent *event);
};

// 0x53b188
bool MainMenuDelegate_g::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x401: return onSimMessageEvent(event);
      case 0x400: return onSimActionEvent(event);
   }
   return SimObject::processEvent(event);
}
