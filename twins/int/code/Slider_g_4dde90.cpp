// Reconstruction (partial file, twin integration). Retail 1.000 0x4dde90-0x4ddeb2 (1 function, 35 B, no _DATA).
// Code from recon/twins/job08.cpp (twin job08: Slider::onMouseRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the slider's mouse-repeat handler, class SimGui::GuiSlider.
// The virtual specifiers are left out on purpose (defining a virtual here would emit a vtable); the mangled names are the same.
// The Control base is padded to 0x6c so that the Responder base is at +0x6c, as in retail.
// The callees are real: SimGui::Control::setUpdate and SimGui::Responder::onMouseRepeat (swapped simGuiCtrl.cpp and
// simGuiBase.cpp), declared minimally in namespace SimGui. The onMousePage call is delinked (any name).
namespace SimGui {
class Event;
class Control { public: void setUpdate(); char _pad[0x6c]; };
class Responder { public: void onMouseRepeat(const Event &event); };
}
struct Slider_g : SimGui::Control, SimGui::Responder
{
   void onMousePage(const SimGui::Event &event);
   void onMouseRepeat(const SimGui::Event &event);
};

// 0x4dde90
void Slider_g::onMouseRepeat(const SimGui::Event &event)
{
   onMousePage(event);
   setUpdate();
   SimGui::Responder::onMouseRepeat(event);
}
