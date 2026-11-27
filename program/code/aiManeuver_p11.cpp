// Reconstruction (partial file p11 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42d880-0x42d8c0: exact run of 0x42d880, 0x42d8b8.
// The file's global Vector<int> (retail 0x71e474, default block size 5) is declared extern here: its static initialiser 0x42d8c0 (the file's Random at
// 0x71e078, default seed 0x8377, then the Vector) and exit function 0x42d8e0 are NOT part of this part: the exit stub compiles to `mov edx,2` where
// retail has `xor edx,edx` (tried: Vector<int> v / v(5), static or not; see the report). Names are GUESSES 0.2.
#include <ml.h>
#include <tvector.h>

extern Vector<int> aiIntList;   // retail 0x71e474 (GUESS name)

// 0x42d880
void aiIntPush(int x)
{
   aiIntList.push_back(x);
}

// 0x42d8b8
void aiIntClear()
{
   aiIntList.clear();
}
