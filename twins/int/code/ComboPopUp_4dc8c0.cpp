// Reconstruction (partial file, twin integration). Retail 1.000 0x4dc8c0-0x4dc8fb (1 function, 58 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03, ComboPopUp::onDeleteNotify, verified SAME-SHAPE by scripts/twin_verify.py; 0x4dc8c0 twin).
// Class, member and file names are GUESSES (confidence 0.3). The parent call is the real SimSet::onDeleteNotify(SimObject*)
// (swapped simBase.cpp, 0x57fde8), declared minimally with its real name and signature.
// Field offsets are the twin's: parentCb +0x1bc, sc +0x1c0, ac +0x1c4.

class SimObject;
class SimSet
{
public:
   void onDeleteNotify(SimObject *object);   // real member, swapped simBase.cpp
};

struct ComboPopUp_g
{
   char _pad0[0x1bc];
   void *parentCb;      // +0x1bc
   void *sc;            // +0x1c0
   void *ac;            // +0x1c4
   void onDeleteNotify(void *object);
};

// 0x4dc8c0
void ComboPopUp_g::onDeleteNotify(void *object)
{
   if (object == parentCb) parentCb = 0;
   if (object == ac) ac = 0;
   if (object == sc) sc = 0;
   reinterpret_cast<SimSet *>(this)->onDeleteNotify(reinterpret_cast<SimObject *>(object));
}
