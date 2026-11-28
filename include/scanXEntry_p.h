// Reconstruction (retail 1.000), Starsiege-only: the ScanX entry (FearDynamicDataPlugin block type 0, datRegistry lists[0]) and the
// global list of them. Moved out of recon/include/guiScanXList.h on 2026-11-28 (unchanged layout) so that the ScanX file
// (scanXEntry.cpp, 0x52c498-, the twin of the encyclopedia file datRegistry_p2.cpp) can use it; guiScanXList.h includes it.
// Layout from the reader 0x52c550 and the echo 0x52cb8c; names GUESSES (0.3). The echo prints "ScanX type: %d, date: %d" with +0x28
// and +0x24, " Short Txt: %s" with +0x0c and " Long  Txt: %s" with +0x10; the writer's qsort compares +0x24 (as the encyclopedia's date).
#ifndef _SCANXENTRY_P_H_
#define _SCANXENTRY_P_H_

#include <tVector.h>

struct ScanXEntry                // 0x2c B (reader 0x52c550); names GUESSES (0.3)
{
   char  used;                   // +0x00 (set to 1 by the reader; the destructor frees the buffers only then)
   int   type4;                  // +0x04 -1 (the DynDataObject header, dynDataObject_p.h)
   int   int8;                   // +0x08
   char *text1;                  // +0x0c (first text block: the echo's "Short Txt")
   char *text2;                  // +0x10 (second text block, "Long Txt": the detail lines are cut out of it)
   Int32 height;                 // +0x14 (row height in pixels)
   Int32 lineCount;              // +0x18 (number of detail lines)
   Int32 *lineStart;             // +0x1c (offset of each line in text2)
   Int32 *lineLen;               // +0x20 (length of each line)
   Int32 id;                     // +0x24 (the echo's "date"; sort key; compared with the campaign limits; argument of makeFileName)
   Int32 tag;                    // +0x28 (the echo's "type": picks the icon and the description string)
   ScanXEntry();                 // 0x52c4c8
   ~ScanXEntry();                // 0x52c504
};

extern Vector<ScanXEntry *> scanXEntries;     // retail 0x72b7a8 (GUESS 0.3)

#endif
