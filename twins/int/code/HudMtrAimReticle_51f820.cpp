// Reconstruction (partial file, twin integration). Retail 1.000 0x51f820-0x51f84a (1 function, 43 B, no _DATA).
// Code from recon/twins/job05.cpp (twin job05, the onAdd at 0x51f820, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The base onAdd (0x514290) is HudMtrCtrl::onAdd (named 2026-11-25);
// addToSet (0x51f69c) is a retail function not in a swapped file, so its twin name is kept. No virtual function is defined here.

namespace SimGui {
// was SimObject_g (twin stand-in): the base onAdd 0x514290 is HudMtrCtrl::onAdd (slot 13; swapped simGuiHudMtr_p4, W-019, 2026-11-25).
struct HudMtrCtrl
{
   virtual bool onAdd();
};
}

struct HudMtrAimReticle_g
{
   void addToSet(int setId);
   bool onAdd();
};

// 0x51f820
bool HudMtrAimReticle_g::onAdd()
{
   if (!reinterpret_cast<SimGui::HudMtrCtrl *>(this)->SimGui::HudMtrCtrl::onAdd())
      return false;
   addToSet(0);
   addToSet(1);
   return true;
}
