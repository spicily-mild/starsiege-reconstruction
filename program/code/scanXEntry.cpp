// Reconstruction (retail 1.000 0x52c498-, data 0x6e03fc-0x6e04a4): the ScanX entries and their script commands scanXLoad/Write/Flush/Echo
// (names from FearDynamicDataPlugin_p.h, 0x52c550-0x52cb8c). FILE NAME AND ALL NAMES ARE GUESSES (0.3): written 2026-11-28 as a copy of
// its twin, the encyclopedia file datRegistry_p2.cpp (0x551f98-0x5528b8, swapped), which retail shows was copied from this one (its
// loader keeps the message "ScanX is already loaded, call flush first"). Differences from the twin, from retail: one more field (+0x28,
// the echo's "type"), the entries are datRegistry.lists[0] (0x74c06c), the list is scanXEntries (0x72b7a8), the version tag "scanX000",
// the writer wraps the long text (+0x10, not the first text).
// Bounds: starts at the qsort comparison 0x52c498 (after dlgIRCChat.cpp's Responder thunks 0x52c480-0x52c498); the data starts with
// the header default-argument literals ".dtb .dtf .sae" at 0x6e03fc (C38, as the twin's at 0x6e8394); the next file is persistent.cpp
// (0x52ce00, data 0x6e04a4). The Vector<ScanXEntry*> template functions 0x52cc08-0x52cd.. end it (compiler-emitted).
#include "scanXEntry_p.h"
#include "datRegistry_p.h"
#include <filstrm.h>
#include <simBase.h>
#include <simGame.h>
#include <m_qsort.h>
#include <simResource.h>
#include <simGuiTextWrap.h>
#include <g_font.h>
#include <string.h>

Vector<ScanXEntry *> scanXEntries;     // retail 0x72b7a8 (guessed name, 0.3)
void scanXFlush();

// The qsort comparison of the writer (0x52c498): entries by +0x24 (the echo's "date"), ascending.
int _USERENTRY scanXCompare(ScanXEntry **a, ScanXEntry **b)
{
   ScanXEntry &ea = **a;
   ScanXEntry &eb = **b;
   int diff = ea.date - eb.date;
   if(diff < 0)
      return -1;
   if(diff > 0)
      return 1;
   return 0;
}

ScanXEntry::ScanXEntry()
{
   used = 0;
   type4 = -1;
   int8 = 0;
   used = 0;
   shortTxt = 0;
   longTxt = 0;
   height = 0;
   lineCount = 0;
   lineStart = 0;
   lineLen = 0;
   date = 0;
   type = 0;
}

ScanXEntry::~ScanXEntry()
{
   if(used)
   {
      delete[] shortTxt;
      delete[] longTxt;
      delete[] lineStart;
      delete[] lineLen;
   }
}

// Names of the stream fields are guesses (0.3): the file is "scanX000", the entry count, then per entry the timeline text, the event
// text (length + bytes each), a line table (count, then a start and a length per line), +0x14, +0x24 and +0x28.
void scanXLoad(const char *fileName)
{
   if(scanXEntries.size())
   {
      Console->printf("ScanX is already loaded, call flush first");
      return;
   }
   FileRStream frs;
   if(frs.open(fileName))
   {
      char version[9];
      frs.read(8, version);
      version[8] = 0;
      bool versionOk = strcmp(version, "scanX000") == 0;
      if(!versionOk)
      {
         Console->printf("Invalid version: %s", fileName);
         frs.close();
         return;
      }
      int count;
      frs.read(&count);
      scanXEntries.setSize(count);
      for(int i = 0; i < count; i++)
      {
         ScanXEntry *entry = new ScanXEntry;
         entry->used = 1;
         int len;
         frs.read(&len);
         if(len)
         {
            entry->shortTxt = new char[len];
            frs.read(len, entry->shortTxt);
         }
         frs.read(&len);
         if(len)
         {
            entry->longTxt = new char[len];
            frs.read(len, entry->longTxt);
         }
         frs.read(&entry->lineCount);
         if(entry->lineCount)
         {
            entry->lineStart = new Int32[entry->lineCount];
            entry->lineLen = new Int32[entry->lineCount];
            for(int j = 0; j < entry->lineCount; j++)
            {
               frs.read(&entry->lineStart[j]);
               frs.read(&entry->lineLen[j]);
            }
         }
         frs.read(&entry->height);
         frs.read(&entry->date);
         int tag;                         // retail reads +0x28 through a local (0x52c7a7), unlike the fields before it
         frs.read(&tag);
         entry->type = tag;
         scanXEntries[i] = entry;
         if(frs.getStatus())
         {
            Console->printf("Error reading: %s", fileName);
            frs.close();
            scanXEntries.setSize(i + 1);
            scanXFlush();
            return;
         }
      }
      frs.close();
   }
}

// Parameters: file name, font tag, text width, extra height (guess names, 0.3).
void scanXWrite(const char *fileName, int fontTag, int width, int extraHeight)
{
   Resource<GFXFont> font = SimResource::loadByTag(SimGame::get()->getManager(SimGame::CLIENT), fontTag, true);
   FileWStream fws;
   if(fws.open(fileName))
   {
      Vector<DatEntry> &list = datRegistry.lists[0];
      scanXEntries.setSize(list.size());
      int i;
      for(i = 0; i < list.size(); i++)
         scanXEntries[i] = (ScanXEntry *) list[i].object;
      m_qsort(scanXEntries.address(), scanXEntries.size(), 4, (int (_USERENTRY *)(const void *, const void *)) scanXCompare);
      fws.write(8, "scanX000");
      fws.write(scanXEntries.size());
      Vector<Int32> starts;
      Vector<Int32> lens;
      for(i = 0; i < scanXEntries.size(); i++)
      {
         starts.clear();
         lens.clear();
         SimGui::wrapText(font, scanXEntries[i]->longTxt, width, starts, lens);
         scanXEntries[i]->height = font->getHeight() * (starts.size() + 1) + extraHeight;
         int len = strlen(scanXEntries[i]->shortTxt) + 1;
         fws.write(4, &len);
         fws.write(len, scanXEntries[i]->shortTxt);
         len = strlen(scanXEntries[i]->longTxt) + 1;
         fws.write(4, &len);
         fws.write(len, scanXEntries[i]->longTxt);
         fws.write(starts.size());
         for(int j = 0; j < starts.size(); j++)
         {
            fws.write(starts[j]);
            fws.write(lens[j]);
         }
         fws.write(scanXEntries[i]->height);
         fws.write(scanXEntries[i]->date);
         fws.write(scanXEntries[i]->type);
      }
      fws.close();
   }
   scanXFlush();
}

void scanXFlush()
{
   for(int i = 0; i < scanXEntries.size(); i++)
      delete scanXEntries[i];
   scanXEntries.setSize(0);
}

void scanXEcho()
{
   for(int i = 0; i < scanXEntries.size(); i++)
   {
      Console->printf("ScanX type: %d, date: %d", scanXEntries[i]->type, scanXEntries[i]->date);
      Console->printf(" Short Txt: %s", scanXEntries[i]->shortTxt);
      Console->printf(" Long  Txt: %s", scanXEntries[i]->longTxt);
   }
}
