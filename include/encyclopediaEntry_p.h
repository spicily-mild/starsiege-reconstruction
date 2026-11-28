// Reconstruction (retail 1.000), Starsiege-only: the encyclopedia entry (FearDynamicDataPlugin block type 1, datRegistry lists[1]) and
// the global list of them. Split out of recon/include/datRegistry_p.h on 2026-11-28 (W-043, as dynDataObject_p.h was) so that a file
// can use the entries beside SaveGame.h (datRegistry_p.h re-declares Pilot, Campaign, DatEntry, DatRegistry). The 1999 file of the
// entries is datRegistry_p2.cpp (0x551f98-0x5528b8); users: that file and SimGui::GuiEncyList (simGuiEncyList*.cpp).
// +0x0c, +0x20, +0x24 are the 1999 script field names (campaign/Human/encyclopedia.cs: "EncyclopediaEntry <uniqueName> { timeLineTxt;
// eventRichTxt; date; }"), registered by retail at these offsets (FearDynamicDataPlugin registerData). Other member names are guesses (0.4): EncyclopediaEntry is the registered block name (FearDynamicDataPlugin registerClassBegin);
// "Encyclopedia date: %d", "Timeline Txt:", "Event Rich Txt:" of the echo function name +0x24, +0xc and +0x20.
// +0x18/+0x1c (corrected 2026-11-28; were lineLengths/lineStarts, tables/placeholder_names.csv): the writer 0x55234c writes wrapText's
// 4th vector (startLineOffset, Tribes simGuiTextWrap.h) then its 5th (lineLen) per line, the loader 0x55204c reads them back into +0x18
// then +0x1c, and GuiEncyList::onRender 0x508104 does strncpy(line, text + [+0x18][i], [+0x1c][i]) as Tribes TextWrap does with
// &text[startLineOffset[i]], lineLen[i].
#ifndef _ENCYCLOPEDIAENTRY_P_H_
#define _ENCYCLOPEDIAENTRY_P_H_

#include <tVector.h>

struct EncyclopediaEntry
{
   char loaded;                          // +0x00 set (1) by the loader; the destructor frees the buffers only then
   int type;                             // +0x04 -1
   int int8;                             // +0x08
   char *timeLineTxt;                    // +0x0c "timeLineTxt" (was timelineText)
   int int10;                            // +0x10 (written back by the writer: wrapped height; GuiEncyList uses it as the row height)
   int lineCount;                        // +0x14
   int *lineStarts;                      // +0x18 wrapText's startLineOffset (was: lineLengths)
   int *lineLengths;                     // +0x1c wrapText's lineLen (was: lineStarts)
   char *eventRichTxt;                   // +0x20 "eventRichTxt" (was eventRichText)
   int date;                             // +0x24 (sort key, 0x551f98)
   EncyclopediaEntry();                  // 0x551fc8
   ~EncyclopediaEntry();                 // 0x552000
};

extern Vector<EncyclopediaEntry *> encyclopedia;   // retail 0x74c0fc (datRegistry_p2.cpp)

#endif
