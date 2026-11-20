// Reconstruction (partial file, twin integration). Retail 1.000 0x62bc50-0x62bc72 (1 function, 35 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02: nextPow2_guess, verified SAME-SHAPE by scripts/twin_verify.py).
// Name is a GUESS (confidence 0.3): the round-up-to-power-of-two helper. Fastcall (argument in eax). No calls, no data.
int __fastcall nextPow2(unsigned int v)
{
   int count = 0;
   int bit = -1;
   for (; v != 0; v >>= 1)
   {
      if (v & 1)
         count++;
      bit++;
   }
   if (count > 1)
      bit++;
   return 1 << bit;
}
