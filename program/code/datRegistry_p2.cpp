// Reconstruction (retail 1.000 0x551f98-0x5528b8): the encyclopedia entries and their script commands. FILE NAME AND CLASS NAMES ARE
// GUESSES (0.4). A second 1999 file in this class run's range (the first is datRegistry.cpp, 0x551a44-0x551f98).
// Bounds, from retail evidence: lens at 0x551f98 (the qsort comparison of two EncyclopediaEntry pointers by +0x24, used by the writer
// 0x55234c); no earlier function belongs to it (0x551f00 is Vector<DatEntry>::setSize of the file before). It holds the entry
// constructor/destructor, encyclopediaLoad/Write/Flush/Echo (the names FearDynamicDataPlugin_p.h gives 0x55204c-0x55264c), the static
// constructor/destructor of the global Vector<EncyclopediaEntry*> at 0x74c0fc and that vector's dtor/ctor/resize (0x5526e0, 0x552710,
// 0x55272c, Vector<void*>-like instance), which end the file: the next function 0x5528b8 reads the resource manager (a third file).
// The buffers are new[]/delete[] (0x4484b8/0x44854c are the array operators of MDFmem).
// The loader's first message is "ScanX is already loaded, call flush first": the encyclopedia code was copied from the ScanX
// commands (0x52c550), message unchanged (a developer's copy-paste; retail shows it).
#include "datRegistry_p.h"
#include <filstrm.h>
#include <simBase.h>
#include <simGame.h>
#include <m_qsort.h>
#include <simResource.h>
#include <simGuiTextWrap.h>
#include <g_font.h>
#include <string.h>

Vector<EncyclopediaEntry *> encyclopedia;     // retail 0x74c0fc (guessed name, 0.5)
void encyclopediaFlush();

// The qsort comparison of the writer (0x551f98): entries by date, ascending.
int _USERENTRY encyclopediaCompare(EncyclopediaEntry **a, EncyclopediaEntry **b)
{
   EncyclopediaEntry &ea = **a;
   EncyclopediaEntry &eb = **b;
   int diff = ea.date - eb.date;
   if(diff < 0)
      return -1;
   if(diff > 0)
      return 1;
   return 0;
}

EncyclopediaEntry::EncyclopediaEntry()
{
   loaded = 0;
   type = -1;
   int8 = 0;
   loaded = 0;
   timelineText = 0;
   int10 = 0;
   lineCount = 0;
   lineStarts = 0;
   lineLengths = 0;
   eventRichText = 0;
   date = 0;
}

EncyclopediaEntry::~EncyclopediaEntry()
{
   if(loaded)
   {
      delete[] timelineText;
      delete[] eventRichText;
      delete[] lineStarts;
      delete[] lineLengths;
   }
}

// Names of the stream fields are guesses (0.3): the file is "ency0000", the entry count, then per entry the timeline text, the event
// text (length + bytes each), a line table (count, then a start and a length per line), +0x10 and the date.
void encyclopediaLoad(const char *fileName)
{
   if(encyclopedia.size())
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
      bool versionOk = strcmp(version, "ency0000") == 0;
      if(!versionOk)
      {
         Console->printf("Invalid version: %s", fileName);
         frs.close();
         return;
      }
      int count;
      frs.read(&count);
      encyclopedia.setSize(count);
      for(int i = 0; i < count; i++)
      {
         EncyclopediaEntry *entry = new EncyclopediaEntry;
         entry->loaded = 1;
         int len;
         frs.read(&len);
         if(len)
         {
            entry->timelineText = new char[len];
            frs.read(len, entry->timelineText);
         }
         frs.read(&len);
         if(len)
         {
            entry->eventRichText = new char[len];
            frs.read(len, entry->eventRichText);
         }
         frs.read(&entry->lineCount);
         if(entry->lineCount)
         {
            entry->lineStarts = new int[entry->lineCount];
            entry->lineLengths = new int[entry->lineCount];
            for(int j = 0; j < entry->lineCount; j++)
            {
               frs.read(&entry->lineStarts[j]);
               frs.read(&entry->lineLengths[j]);
            }
         }
         frs.read(&entry->int10);
         frs.read(&entry->date);
         encyclopedia[i] = entry;
         if(frs.getStatus())
         {
            Console->printf("Error reading: %s", fileName);
            frs.close();
            encyclopedia.setSize(i + 1);
            encyclopediaFlush();
            return;
         }
      }
      frs.close();
   }
}

// Parameters: file name, font tag, text width, extra height (guess names, 0.3).
void encyclopediaWrite(const char *fileName, int fontTag, int width, int extraHeight)
{
   Resource<GFXFont> font = SimResource::loadByTag(SimGame::get()->getManager(SimGame::CLIENT), fontTag, true);
   FileWStream fws;
   if(fws.open(fileName))
   {
      Vector<DatEntry> &list = datRegistry.lists[1];
      encyclopedia.setSize(list.size());
      int i;
      for(i = 0; i < list.size(); i++)
         encyclopedia[i] = (EncyclopediaEntry *) list[i].object;
      m_qsort(encyclopedia.address(), encyclopedia.size(), 4, (int (_USERENTRY *)(const void *, const void *)) encyclopediaCompare);
      fws.write(8, "ency0000");
      fws.write(encyclopedia.size());
      Vector<Int32> starts;
      Vector<Int32> lens;
      for(i = 0; i < encyclopedia.size(); i++)
      {
         starts.clear();
         lens.clear();
         SimGui::wrapText(font, encyclopedia[i]->timelineText, width, starts, lens);
         encyclopedia[i]->int10 = font->getHeight() * (starts.size() + 1) + extraHeight;
         int len = strlen(encyclopedia[i]->timelineText) + 1;
         fws.write(4, &len);
         fws.write(len, encyclopedia[i]->timelineText);
         len = strlen(encyclopedia[i]->eventRichText) + 1;
         fws.write(4, &len);
         fws.write(len, encyclopedia[i]->eventRichText);
         fws.write(starts.size());
         for(int j = 0; j < starts.size(); j++)
         {
            fws.write(starts[j]);
            fws.write(lens[j]);
         }
         fws.write(encyclopedia[i]->int10);
         fws.write(encyclopedia[i]->date);
      }
      fws.close();
   }
   encyclopediaFlush();
}

void encyclopediaFlush()
{
   for(int i = 0; i < encyclopedia.size(); i++)
      delete encyclopedia[i];
   encyclopedia.setSize(0);
}

void encyclopediaEcho()
{
   for(int i = 0; i < encyclopedia.size(); i++)
   {
      Console->printf("Encyclopedia date: %d", encyclopedia[i]->date);
      Console->printf(" Timeline Txt:     %s", encyclopedia[i]->timelineText);
      Console->printf(" Event Rich Txt:   %s", encyclopedia[i]->eventRichText);
   }
}
