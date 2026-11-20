// Reconstruction (partial file, twin integration). Retail 1.000 0x51f820-0x51f84a (1 function, 43 B, no _DATA).
// Code from recon/twins/job05.cpp (twin job05, the onAdd at 0x51f820, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The base onAdd (0x514290) and addToSet (0x51f69c) are retail
// functions not in a swapped file, so their twin names are kept. No virtual function is defined here.

struct SimObject_g
{
   virtual bool onAdd();
};

struct HudMtrAimReticle_g
{
   void addToSet(int setId);
   bool onAdd();
};

// 0x51f820
bool HudMtrAimReticle_g::onAdd()
{
   if (!reinterpret_cast<SimObject_g *>(this)->SimObject_g::onAdd())
      return false;
   addToSet(0);
   addToSet(1);
   return true;
}
