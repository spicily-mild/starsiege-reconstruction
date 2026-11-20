// Reconstruction (partial file, twin integration). Retail 1.000 0x4f49dc-0x4f4a1f (1 function, 67 B, no _DATA).
// Code from recon/twins/job01.cpp (twin job01, AnimateBMA::onAdd, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): AnimateBMA (the class is SimGui::GuiBmaAnimate in another tu).
// The base is the real SimGui::SimpleText::onAdd (swapped simGuiSimpleText.cpp, 0x5c0bdc), declared minimally.
// The fields are the twin's offsets (manager +0x44, lastFrameTime +0x2e4, bmaTag +0x2ec, looping +0x2f9).

struct SimManager_g
{
   char _pad[0x80];
   float currentTime;   // +0x80
};

namespace SimGui {
class SimpleText
{
public:
   bool onAdd();        // real member, swapped simGuiSimpleText.cpp
};
}

struct AnimateBMA_g
{
   char _pad0[0x44];
   SimManager_g *manager;   // +0x44
   char _pad1[0x2e4 - 0x48];
   float lastFrameTime;     // +0x2e4
   char _pad2[0x2ec - 0x2e8];
   int bmaTag;              // +0x2ec
   char _pad3[0x2f9 - 0x2f0];
   bool looping;            // +0x2f9

   void doNotLoop();
   void loadBma(int _bmaTag);
   bool onAdd();
};

// 0x4f49dc
bool AnimateBMA_g::onAdd()
{
   if (!reinterpret_cast<SimGui::SimpleText *>(this)->onAdd())
      return false;

   lastFrameTime = manager->currentTime;
   loadBma(bmaTag);
   if (!looping)
      doNotLoop();
   return true;
}
