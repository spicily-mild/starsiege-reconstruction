p='recon/include/datRegistry_p.h'
s=open(p).read()
s=s.replace('struct Type1Obj { Type1Obj(); char body[0x28]; };                   // 0x551fc8 (type 1): another 1999 file (see datRegistry.cpp bounds)\n','''// Type 1 = the encyclopedia entries (datRegistry lists[1]; the encyclopedia loader/writer, 0x55204c/0x55234c, work on it). The 1999
// file of the entries is datRegistry_p2.cpp (0x551f98-0x5528b8); class and member names are guesses (0.4): EncyclopediaEntry is the
// registered block name (FearDynamicDataPlugin registerClassBegin) and the strings "Encyclopedia date: %d", "Timeline Txt:",
// "Event Rich Txt:" of the echo function name +0x24, +0xc and +0x20.
struct EncyclopediaEntry
{
   char loaded;                          // +0x00 set (1) by the loader; the destructor frees the buffers only then
   int type;                             // +0x04 -1
   int int8;                             // +0x08
   char *timelineText;                   // +0x0c
   int int10;                            // +0x10 (written back by the writer: wrapped height, guess)
   int lineCount;                        // +0x14
   int *lineStarts;                      // +0x18
   int *lineLengths;                     // +0x1c
   char *eventRichText;                  // +0x20
   int date;                             // +0x24 (sort key, 0x551f98)
   EncyclopediaEntry();                  // 0x551fc8
   ~EncyclopediaEntry();                 // 0x552000
};
typedef EncyclopediaEntry Type1Obj;
''')
s=s.replace('extern DatRegistry datRegistry;','''extern Vector<EncyclopediaEntry *> encyclopedia;   // retail 0x74c0fc (datRegistry_p2.cpp)
extern DatRegistry datRegistry;''')
open(p,'w').write(s)
