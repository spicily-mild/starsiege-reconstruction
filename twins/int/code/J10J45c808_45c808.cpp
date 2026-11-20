// Reconstruction (partial file, twin integration). Retail 1.000 0x45c808-0x45c837 (1 function, 46 B, no _DATA).
// Code from recon/twins/job10.cpp (twin job10, J10J45c808, verified SAME-SHAPE by scripts/twin_verify.py; 0x45c808 twin).
// Name is a GUESS (confidence 0.3): a cdecl compare of two 8-byte pairs (class list: ESCSDelegate::Persistent). No callees.

struct J10P2 { int x; int y; };
int __cdecl J10J45c808(J10P2 *a, J10P2 *b) { J10P2 x = *a; J10P2 y = *b; return y.x - x.x; }
