// Reconstruction (partial file, twin integration). Retail 1.000 0x43b1c4-0x43b203 (1 function, 64 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06, clampedScale, verified SAME-SHAPE by scripts/twin_verify.py; 0x43b1c4 twin).
// Class, member and file names are GUESSES (confidence 0.3): the name clampedScale is a guess too. No callees.

// 0x43b1c4
float __stdcall clampedScale(float a, float b)
{
   if (b < -1.0f)
      return -a;
   if (b > 1.0f)
      return a;
   return b * a;
}
