// Reconstruction (partial file, twin integration). Retail 1.000 0x4ddc88-0x4ddcae (1 function, 39 B, no _DATA).
// Code from recon/twins/job08.cpp (twin job08: Slider::onKeyRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the slider's key-repeat handler, class SimGui::GuiSlider.
// The virtual specifiers are left out on purpose: defining a virtual function here would emit a vtable.
// Same mangled names and same call sequence as the retail virtual functions; the vtable stays in retail.
// The callees are real: SimGui::Control::setUpdate and SimGui::Responder::onKeyRepeat (swapped simGuiCtrl.cpp and
// simGuiBase.cpp), declared minimally in namespace SimGui. The onKeyLine call is delinked (any name).
namespace SimGui {
class Event;
class Control { public: void setUpdate(); char _pad[0x6c]; };   // Responder base at +0x6c
class Responder { public: void onKeyRepeat(const Event &event); };
}
struct Slider_g : SimGui::Control, SimGui::Responder
{
   bool onKeyLine(const SimGui::Event &event);
   void onKeyRepeat(const SimGui::Event &event);
};

// 0x4ddc88
void Slider_g::onKeyRepeat(const SimGui::Event &event)
{
   setUpdate();
   if (onKeyLine(event))
      return;
   SimGui::Responder::onKeyRepeat(event);
}
