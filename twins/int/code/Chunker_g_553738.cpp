// Reconstruction (partial file, twin integration). Retail 1.000 0x553738-0x55375a (1 function, 35 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02: Chunker::~Chunker, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the chunker's destructor, which frees its blocks.
// The destructor is not virtual, so there is no vtable. freeBlocks is delinked (any name).
struct Chunker_g
{
   void freeBlocks();
   ~Chunker_g();
};

// 0x553738
Chunker_g::~Chunker_g()
{
   freeBlocks();
}
