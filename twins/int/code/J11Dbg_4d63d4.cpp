// Reconstruction (partial file, twin integration). Retail 1.000 0x4d63d4-0x4d63f0 (1 function, 29 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11: J11Dbg4d63d4, SAME-SHAPE by scripts/twin_verify.py, similarity 57.1 in the twin pass).
// Class and function names are GUESSES (confidence 0.3): a debug trace of two values passed by pointer-to-pointer (cdecl).
// The callee at 0x671af8 is delinked (any name). No virtual, no vtable, no string literals.
extern void __cdecl J11Trace(int a, int b);
// 0x4d63d4
void __cdecl J11Dbg_4d63d4(int **a, int **b)
{
   int *pa = *a;
   int *pb = *b;
   J11Trace(*pa, *pb);
}
