// Reconstruction (partial file, twin integration). Retail 1.000 0x4d73ac-0x4d7448 (3 functions, 156 B, no _DATA).
// Code from recon/twins/left1_left1_j04.cpp (twin left1 / job04: SETFONT_J04 variants, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). These are three SimpleText::setFont variants of different classes
// (font tag at +0x2f4/+0x2f8/+0x2fc, handle at +0x35c/+0x360/+0x364). SimResource::loadByTag and ResourceManager::unlock
// are real names (swapped files simResource.cpp, resManager.cpp), declared minimally.
struct SimManager;
struct ResourceManager;
struct ResourceObject { char _pad[0x40]; ResourceManager *manager; };
struct ResourceManager { void unlock(ResourceObject *obj, int flag); };
struct SimResource { static ResourceObject *loadByTag(SimManager *manager, long tag, bool block); };

#define SETFONT_J04(CLS, TAGOFF, HOFF) \
struct CLS { char _pad0[0x44]; SimManager *manager; char _pad1[TAGOFF - 0x48]; int fontNameTag; \
             char _pad2[HOFF - TAGOFF - 4]; ResourceObject *hFont; void setFont(int tag); }; \
void CLS::setFont(int tag) \
{ \
   fontNameTag = tag; \
   ResourceObject *&slot = hFont; \
   ResourceObject *h = SimResource::loadByTag(manager, fontNameTag, true); \
   if (slot) slot->manager->unlock(slot, 0); \
   slot = h; \
}
// 0x4d73ac, 0x4d73e0, 0x4d7414
SETFONT_J04(SetFontA_g, 0x2f4, 0x35c)
SETFONT_J04(SetFontB_g, 0x2f8, 0x360)
SETFONT_J04(SetFontC_g, 0x2fc, 0x364)
