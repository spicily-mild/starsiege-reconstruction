// Twin job job02: guessed reconstructions (all names are guesses).
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <tString.h>

int __fastcall bitCount_guess(int v)
{
   int n = 0;
   for (; v != 0; v >>= 1)
      n++;
   return n;
}

// 0x5649a4
char * __fastcall copyString_guess(const char *src, char *dst)
{
   strcpy(dst, src);
   return dst;
}

// 0x62aa08
struct TexCacheEntry_g { char _pad[0x14]; TexCacheEntry_g *next; TexCacheEntry_g *prev; };
struct TexCache_g
{
   char _pad[0x14];
   TexCacheEntry_g *freeListTail;
   void touch(TexCacheEntry_g *entry);
};
void TexCache_g::touch(TexCacheEntry_g *entry)
{
   entry->next->prev = entry->prev;
   entry->prev->next = entry->next;

   entry->next = freeListTail;
   entry->prev = freeListTail->prev;

   freeListTail->prev = entry;
   entry->prev->next  = entry;
}

// 0x62bc50
int __fastcall nextPow2_guess(unsigned int v)
{
   int count = 0;
   int bit = -1;
   for (; v != 0; v >>= 1)
   {
      if (v & 1)
         count++;
      bit++;
   }
   if (count > 1)
      bit++;
   return 1 << bit;
}

// 0x553738
struct Chunker_g
{
   void freeBlocks();
   ~Chunker_g();
};
Chunker_g::~Chunker_g()
{
   freeBlocks();
}

// 0x55c570
struct Vec_g
{
   int data;
   int size;
   bool resize();
   void reserve(int n);
};
void Vec_g::reserve(int n)
{
   if (size < n)
   {
      int save = data;
      if (resize())
         data = save;
   }
}

// 0x4aedb4
int _USERENTRY compareNames_guess(const void *a, const void *b)
{
   return stricmp(*(const char **)a, *(const char **)b);
}

// 0x5e404c
int __fastcall lowBit_guess(int v)
{
   int n = 0;
   if (v != 0)
      for (; (v & 1) == 0; v >>= 1)
         n++;
   return n;
}

// 0x5e4484
struct Obj22c_g
{
   char _pad[0x22c];
   int value;
   void setValue(int, int, int v);
};
void Obj22c_g::setValue(int, int, int v)
{
   value = v;
}

// 0x4e2c90
struct TLEntry_g { int stdTag; char *text; void *data; };
int _USERENTRY compareEntries_guess(const void *a, const void *b)
{
   const TLEntry_g *e1 = (const TLEntry_g *)a;
   const TLEntry_g *e2 = (const TLEntry_g *)b;
   return stricmp(e1->text, e2->text);
}

// 0x62976c already above (bitCount_guess)

// 0x629fc8: Glide grTexSource-style call through a pointer (guess)
struct GrTexInfo_g { int smallLod; int largeLod; int aspectRatio; int format; void *data; };
typedef void (__stdcall *GrTexSourceFn_g)(int tmu, unsigned long startAddress, unsigned long evenOdd, GrTexInfo_g *info);
extern GrTexSourceFn_g g_grTexSource;
struct GlideTex_g { char _pad[8]; unsigned long startAddress; char _pad2[8];
                    unsigned short smallLod; unsigned short largeLod; int aspectRatio; int format; };
struct GlideTMU_g { int _0; GlideTex_g *tex; int tmu; void source(void *data); };
void GlideTMU_g::source(void *data)
{
   GrTexInfo_g info;
   info.smallLod    = tex->smallLod;
   info.largeLod    = tex->largeLod;
   info.aspectRatio = tex->aspectRatio;
   info.format      = tex->format;
   info.data        = data;
   g_grTexSource(tmu, tex->startAddress, 3, &info);
}

// 0x58a358: SimActionEvent ctor (guess)
struct BitSet32_g { unsigned int mask; BitSet32_g() { mask = 0; } };
struct SimAddress_g { int a; int b; int c; SimAddress_g() { a = 0; b = -1; c = 0; } };
class SimEvent_g : public Persistent::Base
{
public:
   int type;
   BitSet32_g flags;
   float time;
   SimAddress_g address;
   int sourceManagerId;
   virtual void dump();
};
class SimActionEvent : public SimEvent_g
{
public:
   char _pad[0x34 - 0x20];
   int action;
   SimActionEvent();
   virtual void read();
};
SimActionEvent::SimActionEvent()
{
   type = 0x40b;
   action = 0;
}

// GuiTextList-like (guess)
#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4(); \
               virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); virtual void v##n##8(); virtual void v##n##9();
struct Event_g;
struct Responder_g { int _r; };
struct Root_g { char _pad[0x268]; Responder_g *firstResponder; Responder_g *getFirstResponder() { return firstResponder; } };
struct Control_g
{
   V10(0) V10(1) V10(2) V10(3) V10(4)
   virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
   virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
   virtual void onKeyDown(const Event_g &event);
   char _pad[0x6c - 4];
   Responder_g responder;
   char _pad2[0x80 - 0x70];
   Root_g *root;
   void onRemove();
};
struct TextList_g : public Control_g
{
   char _pad3[0x1b4 - 0x84];
   bool active;
   char _pad4[0x2ec - 0x1b5];
   TLEntry_g *textList;
   int getNumEntries();
   void clear();
   int findEntry(const char *text);
   bool becomeFirstResponder();
   void onKeyRepeat(const Event_g &event);
   void onRemove();
};
int TextList_g::findEntry(const char *text)
{
   for (int i = 0; i < getNumEntries(); i++)
   {
      if (stricmp(textList[i].text, text) == 0)
         return i;
   }
   return -1;
}
bool TextList_g::becomeFirstResponder()
{
   return (active && getNumEntries());
}
void TextList_g::onKeyRepeat(const Event_g &event)
{
   if (root->getFirstResponder() == &responder)
      onKeyDown(event);
}
void TextList_g::onRemove()
{
   clear();
   Control_g::onRemove();
}

// 0x4e2cac
struct SimManager_g;
struct SimTagDictionary_g { static const char *getString(SimManager_g *manager, int tag); };
struct TextList2_g
{
   char _pad[0x44];
   SimManager_g *manager;
   TLEntry_g createEntry(int stdTag, const char *text);
};
TLEntry_g TextList2_g::createEntry(int stdTag, const char *text)
{
   TLEntry_g entry;

   entry.stdTag = stdTag;
   if (stdTag)
   {
      const char* temp = SimTagDictionary_g::getString(manager, stdTag);
      entry.text = new char[strlen(temp) + 1];
      strcpy(entry.text, temp);
      return entry;
   }

   if (text)
   {
      entry.text = new char[strlen(text) + 1];
      strcpy(entry.text, text);
   }
   else
      entry.text = NULL;

   entry.data = NULL;
   return entry;
}

// 0x695468
struct SimInterior_g
{
   char _pad[0x94];
   char *m_pFileName;
   bool missionLitName();
   void getBaseFilename(String &str);
};
bool SimInterior_g::missionLitName()
{
   char * ptr = m_pFileName;
   char * end = ptr + strlen( m_pFileName );

   while( ( end != ptr ) && ( *end != '.' ) )
      end--;
   end--;
   while( ( end != ptr ) && ( *end != '.' ) )
   {
      if( !isdigit( *end ) )
         return( false );
      end--;
   }

   return( ( *end == '.' ) ? true : false );
}

struct ITRShape_g { static const char *sm_pShapeFileExtension; };
void SimInterior_g::getBaseFilename( String & str )
{
   if( !missionLitName() )
   {
      str = m_pFileName;
      return;
   }

   char * file = new char[ strlen( m_pFileName ) + 1 ];
   strcpy( file, m_pFileName );

   char * end = file + strlen( file );

   int count = 0;
   while( end != file )
   {
      if( *end == '.' )
         count++;
      if( count == 2 )
         break;
      end--;
   }

   sprintf( end, "%s", ITRShape_g::sm_pShapeFileExtension );
   str = file;
   delete [] file;
}

// 0x461ddc / 0x461e64: SSTimerSet::FixedSet (Starsiege-only; layout as SimTimerSet, guess)
#include <sim.h>
#include <simEvDcl.h>
namespace SSTimerSet {
class FixedSet : public SimSet
{
   typedef SimSet Parent;
protected:
   SimTime timerInterval;
public:
   bool onAdd();
   bool processEvent(const SimEvent*);
};
bool FixedSet::onAdd()
{
   SimTimeEvent::post(this,(float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}
bool FixedSet::processEvent(const SimEvent* event)
{
	switch (event->type)
	{
		case SimTimeEventType:
		{
			SimTimerEvent ev;
			ev.time = manager->getCurrentTime();
         ev.timerId = id;
			ev.timerInterval = timerInterval;
			for (int i=0;i<objectList.size();i++)
				objectList[i]->processEvent(&ev);
			SimTimeEvent::post(this,(float)manager->getCurrentTime() + timerInterval);
			return true;
		}
	}
	return Parent::processEvent(event);
}
}

// 0x5e6d4c: terrain morph height (guess)
struct Pt2I_g { int x; int y; };
struct GridStride_g { char _pad[0x1c]; int xStride; int yStride; };
struct GridMorph_g
{
   float morphHeight(const Pt2I_g &p, const GridStride_g *g, float *h, float t);
};
float GridMorph_g::morphHeight(const Pt2I_g &p, const GridStride_g *g, float *h, float t)
{
   int off = 0;
   switch (((p.y & 1) << 1) | (p.x & 1))
   {
      case 1:
         off = g->xStride;
         break;
      case 2:
         off = g->yStride;
         break;
      case 3:
         off = g->yStride;
         if ((p.x ^ p.y) & 2)
            off -= g->xStride;
         else
            off += g->xStride;
         break;
   }
   float avg = (h[off] + *(h - off)) * 0.5f;
   if (t >= 1.0f)
      return avg;
   return (avg - *h) * t + *h;
}
