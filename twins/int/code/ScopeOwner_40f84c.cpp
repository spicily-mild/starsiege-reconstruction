// Reconstruction (partial file, twin integration). Retail 1.000 0x40f84c-0x40f8d0 (1 function, 122 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): scope (visible distance) computation of a sky owner.
// Minimal declarations only; no virtual functions, no vtable.

class ScopeObj {
public:
   char _pad[0xb4];
   float radius;
};

class ScopeOwner {
public:
   ScopeObj* sky;
   char _pad[0x18 - 4];
   float visibleDist;
   float getScope(ScopeObj** ref);
};

// 0x40f84c
float ScopeOwner::getScope(ScopeObj** ref)
{
   float k = 1.1f;
   float t = *ref ? (*ref)->radius : 0.0f;
   float dist = k * t;
   if (visibleDist > sky->radius) {
      float x = (visibleDist / sky->radius - 1.0f) * 2.0f;
      dist = (x * x + 1.0f) * dist;
   }
   return dist;
}
