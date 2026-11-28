// Reconstruction (retail 1.000), Starsiege-only: the ScanX entry (FearDynamicDataPlugin block type 0, datRegistry lists[0]) and the
// global list of them. Moved out of recon/include/guiScanXList.h on 2026-11-28 (unchanged layout) so that the ScanX file
// (scanXEntry.cpp, 0x52c498-, the twin of the encyclopedia file datRegistry_p2.cpp) can use it; guiScanXList.h includes it.
// Layout from the reader 0x52c550 and the echo 0x52cb8c. Field names +0x0c/+0x10/+0x24/+0x28 are the 1999 script field names, which
// retail registers at these offsets (FearDynamicDataPlugin registerData "shortTxt" 0xc, "longTxt" 0x10, "date" 0x24, "type" 0x28; data kind 2
// = int for both: the scanX.cs comment calls date a float, retail stores and compares an int) and campaign/Human/scanX.cs
// ("ScanXEntry <uniqueName> { shortTxt; longTxt; date; type; }"); the other names are GUESSES (0.3). The echo prints "ScanX type: %d, date: %d" with +0x28
// and +0x24, " Short Txt: %s" with +0x0c and " Long  Txt: %s" with +0x10; the writer's qsort compares +0x24 (as the encyclopedia's date).
#ifndef _SCANXENTRY_P_H_
#define _SCANXENTRY_P_H_

#include <tVector.h>

struct ScanXEntry                // 0x2c B (reader 0x52c550); names GUESSES (0.3)
{
   char  used;                   // +0x00 (set to 1 by the reader; the destructor frees the buffers only then)
   int   type4;                  // +0x04 -1 (the DynDataObject header, dynDataObject_p.h)
   int   int8;                   // +0x08
   char *shortTxt;               // +0x0c "shortTxt" (was text1): shown in the news ticker
   char *longTxt;                // +0x10 "longTxt" (was text2): shown in the omni web; the detail lines are cut out of it
   Int32 height;                 // +0x14 (row height in pixels)
   Int32 lineCount;              // +0x18 (number of detail lines)
   Int32 *lineStart;             // +0x1c (offset of each line in text2)
   Int32 *lineLen;               // +0x20 (length of each line)
   Int32 date;                   // +0x24 "date" (was id): sort key; compared with the campaign limits; argument of makeFileName
   Int32 type;                   // +0x28 "type" (was tag): IDSTR_SCANX_*; picks the icon and the description string
   ScanXEntry();                 // 0x52c4c8
   ~ScanXEntry();                // 0x52c504
};

extern Vector<ScanXEntry *> scanXEntries;     // retail 0x72b7a8 (GUESS 0.3)

#endif
