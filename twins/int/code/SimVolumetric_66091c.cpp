// Reconstruction (partial file, twin integration). Retail 1.000 0x66091c-0x660961 (1 function, 70 B, no _DATA).
// Code from recon/twins/job05.cpp (twin job05, verified SAME-SHAPE by scripts/twin_verify.py; 0x66091c twin).
// Class, member and file names are GUESSES (confidence 0.3): SimVolumetric::leaveContainer.
// The leaveContainer virtual is defined here under the non-virtual name leaveContainerG (no vtable is emitted).
// The callees are real: SimContainer::leaveContainer (swapped simContainer.cpp, 0x57a21c) and
// SimMovement::removeForce (swapped simMovement.cpp, 0x5859cc), declared minimally with their real names.

struct SimContainer
{
   virtual void leaveContainer(SimContainer *obj);   // real member, swapped simContainer.cpp
};

struct SimMovement : SimContainer
{
   void removeForce(int force);                      // real member, swapped simMovement.cpp
};

// 0x66091c
struct SimVolumetric_g : SimContainer
{
   void leaveContainerG(SimContainer *obj);
};
void SimVolumetric_g::leaveContainerG(SimContainer *obj)
{
   if (SimMovement *mobj = dynamic_cast<SimMovement *>(obj))
      mobj->removeForce(2);
   SimContainer::leaveContainer(obj);
}
