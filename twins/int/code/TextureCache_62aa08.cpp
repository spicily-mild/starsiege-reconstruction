// Reconstruction (partial file, twin integration). Retail 1.000 0x62aa08-0x62aa34 (1 function, 45 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02, TextureCache::touch, verified SAME-SHAPE by scripts/twin_verify.py; 0x62aa08 twin).
// Class, member and file names are GUESSES (confidence 0.3). No callees; it moves an entry to the free-list tail.
// Offsets: entry next +0x14, prev +0x18; cache freeListTail +0x14.

struct TexCacheEntry_g { char _pad[0x14]; TexCacheEntry_g *next; TexCacheEntry_g *prev; };
struct TexCache_g
{
   char _pad[0x14];
   TexCacheEntry_g *freeListTail;
   void touch(TexCacheEntry_g *entry);
};

// 0x62aa08
void TexCache_g::touch(TexCacheEntry_g *entry)
{
   entry->next->prev = entry->prev;
   entry->prev->next = entry->next;

   entry->next = freeListTail;
   entry->prev = freeListTail->prev;

   freeListTail->prev = entry;
   entry->prev->next  = entry;
}
