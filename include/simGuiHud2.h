//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of the second half of the HUD meter file
// (0x5244d4-0x52962c: HudMtrChatRecieve, HudMtrTimer, HudTimerEvent, HudMtrCommand, HudDlgChat, HudDlgScoreBoard, HudDlgPrefPopUp).
// Includes simGuiHud.h (layout of Control > ActiveCtrl > HudBaseCtrl > HudMtrCtrl). Names are GUESSES (0.2-0.3).
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUD2_H_
#define _SIMGUIHUD2_H_

#include "simGuiHud.h"
#include "simGuiTextFormat.h"

namespace SimGui
{

// retail RTTI: SimGui::GuiTextFormat 764 B (0x2fc), base TextFormat. HudMtrChatRecieve::addLine builds one inline
// (operator new(0x2fc), TextFormat::TextFormat, the two vtable stores at +0 and +0x6c), so the constructor is inline here.
// Its persistent/virtual members live in another file (retail 0x4c2c48 RTTI); only the constructor is needed here.
class GuiTextFormat : public TextFormat
{
public:
   GuiTextFormat() {}
};

// What the chat message event holds (offsets from retail 0x524ef8; names GUESSES 0.2): +0x20 sender id, +0x24 target id,
// +0x28 team mask (a byte), +0x75 the text. Event type 0x800 is a system message (plain text, no colour prefix).
struct HudChatMsg
{
   char pad0[0x20];
   int senderId;
   int targetId;
   BYTE teamMask;
   char pad29[0x75 - 0x29];
   char text[1];
};
// The manager's field at +0x3c (compared with the message ids: the local client's id; GUESS 0.2) and the object found by id 0x28b (+0x270).
struct HudManagerView { char pad0[0x3c]; int localId; };
inline int hudLocalId(SimManager *m) { return reinterpret_cast<HudManagerView *>(m)->localId; }
// access to the protected member list of a SimSet (retail 0x524905: the set's list at +0x4c is addressed once, then size and data are read from it)
class HudMsgSet : public SimSet
{
public:
   SimObjectList &items() { return objectList; }
};
struct HudLocalPlayer { char pad0[0x428]; BYTE team; };      // *(findObject(0x27c) + 0x68): the local player's vehicle (+0x428 team)

// one HUD size mode's constants (0x34 B; the constructor writes 0x298.. fontTag[3], size[3], extra)
struct HudChatConsts
{
   Int32 fontTag[3];        // +0x00 (0x24a4a, 0x24a48, 0x24a46 / 0x24a4b, 0x24a49, 0x24a47)
   Point2I size[3];         // +0x0c
   Int32 extra;             // +0x24 (0)
   char pad28[0x34 - 0x28];
   HudChatConsts() {}
};

// retail: HudMtrChatRecieve 784 B (0x310), base HudMtrCtrl, vtable 0x6dedd8, 82 slots, ctor 0x5246b8.
class HudMtrChatRecieve : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrChatRecieve);   // getClass 0x4c5d04 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   HudChatConsts cc[2];           // 0x298
   Int32 chatSize;                // 0x300 (0..2, the three window heights; the size state: mtrState 1 = small, 2 = big)
   Control *frameCtrl;            // 0x304
   Control *listCtrl;             // 0x308 (the lines: GuiTextFormat children)
   Int32 scrollOffset;            // 0x30c

   HudMtrChatRecieve();
   virtual bool onAdd();
   virtual void onRemove();
   virtual bool processEvent(const SimEvent *ev);
   virtual void hudSlot65(int);
   virtual void hudSlot69();
   virtual void hudSlot70();
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void onPreRender();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   // slot 36 override, retail 0x525308 = a bare `ret` (an inline virtual emitted after the Responder array constructor 0x5252e0; hudchat 2026-11-26).
   // A non-void function with no code returns whatever eax holds (this): written as `return this` (GUESS: the 1999 body may be empty).
   virtual Control *findHitControl(const Point2I &pt) { return this; }
   void addLine(HudChatMsg *msg, bool sound);     // 0x524ef8 (GUESS 0.3)
   void layoutLines();                            // 0x524ad0 (GUESS 0.3)
   bool setChatSize(int n);                       // 0x5251dc (GUESS 0.3)
};

// ---- HudMtrTimer (retail 748 B = 0x2ec, base HudMtrCtrl, vtable 0x6df214, 82 slots, ctor 0x525bac, dtor 0x525ccc) ----
// A countdown/count-up clock label. The file keeps three timer slots in a static array (BSS 0x72b464, 0x10c B each; next two statics at
// 0x72b788 / 0x72b798 have destructors, retail 0x5280c4). Names are GUESSES (0.2-0.3).
struct HudTimerSlot
{
   bool expired;              // +0x000
   char label[0x103];         // +0x001 (copied from the message text)
   float endTime;             // +0x104 (manager time at which it runs out)
   int countUp;               // +0x108 (1: counts up)
};
struct HudTimerConsts { Int32 fontTag; Point2I size; Int32 extra; Int32 unk; HudTimerConsts() {} };   // 0x14 B

class HudMtrTimer : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrTimer);   // getClass 0x4c5d1c (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   HudTimerConsts tc[2];          // 0x298
   Control *listCtrl;             // 0x2c0 (two TextWrap lines: a title and the clock)
   Resource<GFXFont> font;        // 0x2c4
   int textWidth;                 // 0x2c8
   char *text;                    // 0x2cc (heap copy of the shown label)
   char label[8];                 // 0x2d0 ("00:00")
   int timerState;                // 0x2d8 (0 counting down, 1 counting up, 2 finished/flashing, 3 idle)
   float duration;                // 0x2dc
   float curTime;                 // 0x2e0 (-1: none)
   float lastTime;                // 0x2e4
   bool dirty;                    // 0x2e8

   HudMtrTimer();
   virtual ~HudMtrTimer();
   virtual bool onAdd();
   virtual void onRemove();
   virtual void hudSlot65(int);
   virtual void hudSlot71(int);
   virtual int hudSlot73();
   virtual void onPreRender();
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   void layoutLines();                          // 0x525f88 (GUESS 0.3)
   void showText(const char *s);                // 0x526310 (GUESS 0.3)
   void clearDisplay();                         // 0x525e8c (GUESS 0.3)
   void updateClock();                          // 0x526710 (GUESS 0.3)
   void startFromSlot();                        // 0x526248 (GUESS 0.3)
   int addLine(int y);                          // 0x5265fc (GUESS 0.3)
   TextWrap *lineAt(int n);                     // 0x5266ec (GUESS 0.3)
   SimObject *nextChild(Control::iterator *it); // 0x526708 (GUESS 0.3)
};

// ---- HudMtrCommand (retail 748 B = 0x2ec, base HudMtrCtrl, vtable 0x6df530, 82 slots, ctor 0x526e00) ----
// The command-menu HUD ("$Client::InCommandMenu", "$Order::..." variables, orders sent per key). Only the virtuals written so far are declared;
// the members are not decoded yet (the file keeps its flags in _DATA statics 0x6df3a8-0x6df3b1 and reads three globals at 0x74c2d0-0x74c2d8).
class HudMtrCommand : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrCommand);   // getClass 0x4c5d24 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   virtual void hudSlot71(int);
   virtual int hudSlot73();
};

// ---- HUD dialogs (HudDlgChat 696 B, HudDlgScoreBoard 644 B, HudDlgPrefPopUp 744 B; base HudTitleWin 640 B < HudSimpleText 632 B < HudBaseCtrl) ----
// The two bases live in other files (HudSimpleText ctor 0x50ad94..., HudTitleWin::onAdd 0x50ca4c, slot 65 0x50ae00); only what the dialogs use is
// declared. Layout evidence: the dialog constructors write 0x1e8.. in two sets of 0x1c bytes (width, height, font tag; set 1 at 0x204), the
// title tag at 0x220; HudTitleWin helper 0x50b230 reads 0x1fc + mode*0x1c (a resource pointer) and 0x278 + mode*4. Names GUESSES (0.2).
// size was `Int32 width, height` until 2026-11-26: the scoreboard ctor 0x528640 sets the pair through a pointer (lea eax,[ebx+0x1e8]; [eax], [eax+4]), Point2I::set
struct HudTitleSet { Point2I size; Int32 fontTag; char pad[0x1c - 12]; };
class HudSimpleText : public HudBaseCtrl
{
public:
   DECLARE_PERSISTENT(HudSimpleText);   // getClass 0x4c5cb4 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   HudTitleSet sets[2];              // 0x1e8
   Int32 titleTag;                   // 0x220
   // Overrides in retail's HudSimpleText vtable 0x6dd61c (found by its getClass 0x4c5cb4 in slot 5; slots that differ from HudBaseCtrl's,
   // 2026-11-26, scoreboard whole file). Bodies not written (the parts call retail's); names = the HudBaseCtrl/Control virtuals of the slots.
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50cd70
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x50ccac
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x50ce3c
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x50cf88
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50d0dc
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50b9c8
   virtual void hudSlot65(int);                  // slot 65, 0x50c9f8 (HudTitleWin's 0x50ae00 calls it first)
   // Responder override: retail 0x50cbac = the last slot (66) of the dialogs' main tables (ScoreBoard 0x6df878 has 67 slots, ours had 66):
   // plays sound 0x708c8 when byte 0x1b4 is set, then Responder::onMouseEnter on the +0x6c base. Borland appends an override of a second
   // base's virtual to the main table. Name from the call it ends with (Tribes simGuiBase.h).
   void onMouseEnter(const Event &event);
   char padS[0x278 - 0x224];
};
class HudTitleWin : public HudSimpleText
{
public:
   DECLARE_PERSISTENT(HudTitleWin);   // getClass 0x4c5c7c (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   Int32 spacing[2];                 // 0x278
   HudTitleWin();                    // retail 0x50ad94 (vtable 0x6dcbe4; spacing 2, 3; byte 0x1bc = 0); defined in the HudButton file, not written
   // overrides in vtable 0x6dcbe4 that differ from HudSimpleText's 0x6dd61c (2026-11-26; without them the relink gave the base names
   // to these addresses): bodies not written
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50b298
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x50b274
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x50b2bc
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x50b2c4
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50af64
   virtual Int32 getMouseCursorTag();            // slot 40, 0x50b1c4
   virtual void onWake();                        // slot 44, 0x50adcc (Control::onWake, then clears byte 0x1bc)
   virtual bool hudSlot62(Point2I);              // slot 62, 0x50aee4
   virtual bool onAdd();             // retail 0x50ca4c (slot 13)
   virtual void hudSlot65(int);      // retail 0x50ae00
   int titleHeight(int mode);        // 0x50b230 (bitmap height of set `mode` plus twice spacing[mode]; 0 without one)
};
// the score list the scoreboard creates (0x2f8 B, constructor 0x4feff0; Control based: position/extent at 0x19c/0x1a4); names GUESSES
// it is SimGui::GuiScoreBoardController (score 2026-11-23, guiScoreList.cpp; the real base is SimpleText, this view keeps the stand-in base)
class GuiScoreBoardController : public ActiveCtrl
{
public:
   char padL[0x2f8 - 0x1bc];
   GuiScoreBoardController();
   void setHudSize(int size);        // 0x4ff200 (was setMode; GUESS 0.3)
   void rebuild();                   // 0x4ff270 (was refresh; GUESS 0.3)
};
// was: typedef GuiScoreBoardController HudScoreList; the users now say GuiScoreBoardController (W-012, 2026-11-24)
class HudDlgScoreBoard : public HudTitleWin
{
public:
   DECLARE_PERSISTENT(HudDlgScoreBoard);   // getClass 0x4c5d34 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   GuiScoreBoardController *scoreList;          // 0x280
   HudDlgScoreBoard();                          // 0x528640
   virtual bool onAdd();
   virtual void hudSlot65(int);
};

};

#endif
