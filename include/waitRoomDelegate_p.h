// Reconstruction (retail 1.000), Starsiege-only: private LIGHT header of waitRoomDelegate*.cpp and recPlayerDelegate*.cpp (nothing else
// includes it; guessed names are marked GUESS). It declares the classes the two files need WITHOUT the real simGui headers: those pull in
// simAction.h, whose default-argument literal ".sae" would land in front of the data of a part that does not start a file (optionsDelegate_t.h,
// BORLAND_QUIRKS O3/C38). Layouts come from retail evidence only (RTTI sizes, member accesses of 0x53bbac-0x53f1f8):
//  SimGui::WaitRoomDelegate (RTTI 140 B, base SimGui::Delegate@0 = SimObject 0x4c + Responder vptr/next + bool = 0x58): +0x58 canvas,
//    +0x5c bool (a vehicle-change request is pending: set by onMessage 0x1fbdd/0x1fcd3 path, tested by the tick), +0x5d/+0x5e/+0x5f/+0x60
//    bools (dialog / launch flags), +0x64 the overlay control (GUESS, created in onNewContentControl), +0x68.. nine GuiTextFormat* (loop of
//    9 in 0x53cd00 and 0x53e3bc). 0x58 + 9 dwords at +0x68 = 0x8c = 140 B.
//  SimGui::RecPlayerDelegate (RTTI 108 B = 0x6c, base SimGui::Delegate@0, vtable 0x6e5824, 33 slots): +0x58 canvas, +0x5c
//    float (time of the last list refresh / last mouse move), +0x60/+0x64 two ints (the mouse position when last polled), +0x68 float
//    (the pref $pref::NextRecordingTimeOut). The constructor 0x53ea50 stores only +0x58 = 0.
// Member names that are swapped elsewhere keep their real mangled names (Canvas::getContentControl 0x5b44dc, Control::findControlWithTag
// 0x5ba768, Control::getTag 0x5ba980, Control::setUpdate 0x5baf8c, Canvas::makeFirstResponder 0x5b443c, resetMouse 0x5b46a8,
// resetUpdateRegions 0x5b69d8, TextWrap::setText 0x5cc5b8, TextEdit::getText 0x5be88c, TextFormat::formatControlString 0x5b7710 and
// setFont 0x5b7570, PlayerManager::sendReady/sendSelectVehicle/sendPlayerInfo/findClient, Vehicle::getDisplayName 0x47951c).
#ifndef _WAITROOMDELEGATE_P_H_
#define _WAITROOMDELEGATE_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include "m_qsort.h"
#include "bitset.h"
#include "simGuiBase.h"       // the real Responder / Event (no simAction.h in it)
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#define WR_V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

class SimWorld;
class SimGame                                       // placeholder of simGame.h (which would pull simAction.h in): the two calls used
{
public:
   enum WorldType { FOCUSED = 0, SERVER, CLIENT, CLIENT2, N_WORLDS };
   SimWorld *getWorld(WorldType w = FOCUSED);       // 0x58efdc
   static SimGame *get();                           // 0x58eff8
};

struct PlayerRep_g { char pad[0xc8]; bool flagC8; char padc9[0xdc - 0xc9]; void *vehicleData; void *vehicleExtra; };   // +0xdc / +0xe0: the vehicle description sent by the client (GUESS)
class PlayerManager : public SimObject             // 1260 B in retail; only the members these files use (findClient 0x41d760, sendReady 0x41d818)
{
public:
   virtual ~PlayerManager();                                    // declared only (the destructor is out of line in retail)
   char pad4c[0x51 - 0x4c];
   bool flag51;                                     // +0x51 (GUESS: read by the wait room as "the server runs this session")
   char pad52[0x58 - 0x52];
   char motd[4];                                    // +0x58 (GUESS: an embedded text buffer the wait room formats into its message control)
   char pad5c[0x468 - 0x5c];
   int clientCount;                                 // +0x468 (GUESS name: a count compared with 1 before the wait room is left)
   char pad46c[0x4d8 - 0x46c];
   bool flag4d8;                                    // +0x4d8 (GUESS)
   bool isServerSide() { return flag51; }           // (GUESS)
   PlayerRep_g *findClient(int id);            // 0x41d760
   void sendReady(bool ready);                      // 0x41d818
   void sendSelectVehicle(const void *data, int size);          // 0x4202b0
   void sendPlayerInfo(const char *name, const char *name2, BYTE value);   // 0x4202f0
   void suicide();                                  // 0x420354
};

struct PlayerInfoRecord                             // 47 B filled by GuiPlayerInfoController::getInfo 0x4ee5d8, sent by PlayerManager::sendPlayerInfo
{                                                  // (copy of simGuiPlayerInfoController_p.h; was PlayerInfoRec_g name/name2/value)
   char name[0x17];
   char squad[0x17];
   BYTE team;
};

namespace SimGui
{

// the Control view: the offsets are those of the retail member accesses (flags +0x190, position +0x19c, extent +0x1a4, 0x1ac B in all);
// the virtual slots are those of Control's 51-slot vtable (simGuiCtrl.h: resize 32, setVisible 39, onWake 44) and the derived classes' own
class Control : public SimGroup, public Responder
{
public:
   virtual ~Control();                                    // declared only (the destructor is out of line in retail)
   virtual void c28(); virtual void c29(); virtual void c30(); virtual void c31();   // slots 28-31 (SimGroup has 28 slots: 0-27)
   virtual void resize(const Point2I &position, const Point2I &extent);   // slot 32 (+0x80)
   virtual void c33(); virtual void c34(); virtual void c35(); virtual void c36(); virtual void c37(); virtual void c38();
   virtual void setVisible(bool visible);                                 // slot 39 (+0x9c)
   virtual void c40(); virtual void c41(); virtual void c42(); virtual void c43();
   virtual void onWake();                                                 // slot 44 (+0xb0)
   virtual void c45(); virtual void c46(); virtual void c47(); virtual void c48(); virtual void c49(); virtual void c50();
   char pad0[0x190 - 0x74];                         // SimGroup 0x6c + Responder 8 = 0x74
   BitSet32 flags;                                  // +0x190, bit 0 = Visible
   char pad1[0x19c - 0x194];
   Point2I position;                                // +0x19c
   Point2I extent;                                  // +0x1a4
   enum Flags { Visible = 1 };
   bool isVisible() { return flags.test(Visible); }
   Control *findControlWithTag(DWORD tag);          // 0x5ba768
   DWORD getTag();                                  // 0x5ba980
   void setUpdate();                                // 0x5baf8c
};

class ActiveCtrl : public Control                   // slot 51 is inHitArea in the real class; onAction is slot 52 (+0xd0)
{
public:
   virtual ~ActiveCtrl();                                    // declared only (the destructor is out of line in retail)
   virtual void c51();
   virtual void onAction();
   char pad2[0x1b4 - 0x1ac];
   bool active;                                     // +0x1b4 (GUESS name)
   char pad3[3];
   DWORD message;                                   // +0x1b8 the message tag (run H hb 2026-12-05: guiSlider_p.h names it `message`, ActiveCtrl layout "onSelectedCursorTag +0x1b0, active +0x1b4,
                                                    // message +0x1b8"; simGuiMisBriefController.cpp TAGSET stores a tag here, one `mov [obj+0x1b8], imm`)
   virtual void c53(); virtual void c54(); virtual void c55(); virtual void c56(); virtual void c57(); virtual void c58();
   virtual void c59(); virtual void c60(); virtual void c61();
   virtual int getTextHeight();                     // slot 62 (+0xf8, GUESS name)
   virtual void c63(); virtual void c64();
};
class SimpleText : public ActiveCtrl                // RTTI 736 B; setText at slot 65 (+0x104)
{
public:
   virtual ~SimpleText();                                    // declared only (the destructor is out of line in retail)
   char pad4[0x1d0 - 0x1bc];
   const char *text;                                // +0x1d0: the text (read by the wait room's confirm dialog to tell which question it is)
   char pad4b[0x2e0 - 0x1d4];
   virtual void setText(const char *text);          // slot 65
};
class TextFormat : public ActiveCtrl                // RTTI base of GuiTextFormat (the wait room's formatted text columns)
{
public:
   virtual ~TextFormat();                                    // declared only (the destructor is out of line in retail)
   TextFormat();                                    // 0x5b73b4
   char padtf[0x2f0 - 0x1bc];
   void formatControlString(const char *text, int width, bool a, bool b);   // 0x5b7710
   void setFont(int index, long tag);               // 0x5b7570
};
class GuiTextFormat : public TextFormat             // RTTI 764 B (its constructor is inline in the 1999 file: vptr stores after TextFormat::TextFormat)
{
public:
   virtual ~GuiTextFormat();                                    // declared only (the destructor is out of line in retail)
   char padg[0x2fc - 0x2f0];
};
class GuiButton : public SimpleText                 // RTTI 1052 B
{
public:
   virtual ~GuiButton();                                    // declared only (the destructor is out of line in retail)
   char pad5[0x355 - 0x2e0];
   bool disabled;                                   // +0x355 (GUESS name: written by the wait room with its "locked" state)
};
class GuiTextList : public SimpleText               // RTTI 768 B
{
public:
   virtual ~GuiTextList();                                    // declared only (the destructor is out of line in retail)
   void addEntry(const char *text);                 // 0x4e36b0 (swapped twin)
   int findEntry(const char *text);                 // 0x4e3280 (swapped twin)
   int getSelectedIndex();                          // 0x4e3884
   const char *getSelectedText();                   // 0x4e388c
   void removeSelected();                           // 0x4e38e0 (GUESS)
   int getNumEntries();                             // 0x4e3504
   void setSelected(int index);                     // 0x4e3838
};

// the three other pages of the wait room (tags 0x22921, 0x22985, 0x229e9; classes and method names GUESSES, only the retail addresses are known)
class GuiChatController : public Control            // was PageA_g (chatrec 2026-11-26: retail class GuiChatController, simGuiChatRecieve.cpp; full class in guiChatRecieve_p.h)
{
public:
   virtual ~GuiChatController();                          // declared only (the destructor is out of line in retail)
   void onClientChanged(int v); void onClientAdded(int v); void onClientRemoved(int v);   // 0x4f5b7c 0x4f59f0 0x4f5b34 (was m4f5b7c m4f59f0 m4f5b34; GUESSES 0.3)
};
typedef GuiChatController PageA_g;
class GuiServerInfoController : public Control      // was PageB_g (srvinfo 2026-11-23: retail class GuiServerInfoController, guiServerInfo.cpp)
{
public:
   virtual ~GuiServerInfoController();                    // declared only (the destructor is out of line in retail)
   void onClientChanged(int v); void onClientAdded(int v); void onClientRemoved(int v); void onVehicleChanged(int v); void showMissionName();   // 0x4faec8 0x4fada0 0x4fae34 0x4faedc 0x4faef0 (GUESSES 0.3)
};
typedef GuiServerInfoController PageB_g;
class GuiAdminController : public Control         // was PageC_g (adminplayerl 2026-12-01: retail 0x506c94/0x506cb0/0x506ccc are GuiAdminController members, list at +0x1ac; full class guiAdminPlayerList_p.h, not includable here: light views)
{
public:
   virtual ~GuiAdminController();                         // declared only (the destructor is out of line in retail)
   void playerChanged(int v); void playerAdded(int v); void playerRemoved(int v);   // 0x506ccc 0x506c94 0x506cb0 (was m506ccc m506c94 m506cb0; GUESS names 0.3)
};
// (typedef PageC_g removed 2026-12-01, H-009: the callers name GuiAdminController. sources.py GuiAdminController: the full class is
// guiAdminPlayerList_p.h with the same three members and signatures (int), so the names link as they are; including it here waits on the
// light views of Control/ActiveCtrl/SimpleText above, which clash with simGuiCtrl.h / simGuiActiveCtrl.h / simGuiSimpleText.h, W-063.)
// H-013 (2026-12-01): the full class is guiLoadDisplay_p.h (sources.py GuiLoadDisplay; same setWaiting(bool) 0x4f462c, so the names link as
// they are); header_clash.py waitRoomDelegate_p.h guiLoadDisplay_p.h: Control, ActiveCtrl, SimpleText, GuiLoadDisplay clash, so it stays a light view (W-063).
class GuiLoadDisplay : public SimpleText            // RTTI 756 B (the loading-progress display; GUESS use here: shows the ghosting state)
{
public:
   virtual ~GuiLoadDisplay();                                    // declared only (the destructor is out of line in retail)
   void setWaiting(bool waiting);                   // 0x4f462c (GUESS name)
};
class GuiTabCtrl : public SimpleText                // RTTI 860 B; only a cast target and a callee's this
{
public:
   virtual ~GuiTabCtrl();                                    // declared only (the destructor is out of line in retail)
   void setTabState(bool state);                    // 0x4f2ff0 (GUESS name 0.2)
};
class GuiChatRecieve : public SimpleText            // RTTI 748 B (the chat log of the wait room; the retail spelling of the name)
{
public:
   virtual ~GuiChatRecieve();                                    // declared only (the destructor is out of line in retail)
   GuiChatRecieve();                                // 0x4f519c
   char pad6[0x2ec - 0x2e0];
};
class TextWrap : public SimpleText                  // RTTI 528 B
{
public:
   virtual ~TextWrap();                                    // declared only (the destructor is out of line in retail)
   void setText(const char *text);                  // 0x5cc5b8
};
class GuiTextWrap : public TextWrap                 // RTTI 540 B
{
public:
   virtual ~GuiTextWrap();                              // declared only
};
class TextEdit : public SimpleText                  // RTTI base of GuiTextEdit
{
public:
   virtual ~TextEdit();                                    // declared only (the destructor is out of line in retail)
   void getText(char *buffer);                      // 0x5be88c
};
class GuiTextEdit : public TextEdit                 // RTTI 1116 B
{
public:
   virtual ~GuiTextEdit();                              // declared only
};

// the object 0x27c of the manager (GUESS: the game / session record): +0x4c a record whose +0x9e8 is the session mode (3 = dedicated?), +0x54 a flag
struct SessionInfo_g { char pad[0x9e8]; int mode; };
class SessionObject_g : public SimObject
{
public:
   SessionInfo_g *info;                             // +0x4c
   int pad50;
   bool flag54;                                     // +0x54
};

// the vehicle laboratory control the wait room hosts (tag 0x2259c; RTTI name unknown, GUESS; 0x4f0184 is vehicleLab__calculateVehicleStats)
class Vehicle
{
public:
   char pad0[0x210];
   int field210;                                    // +0x210 (GUESS: non-zero while the vehicle is dead / ghosting)
   char pad214[0x430 - 0x214];
   bool field430;                                   // +0x430 (GUESS)
   const char *getDisplayName();                    // 0x47951c
};
// (was the stand-in struct PlayerInfoRec_g: it is ::PlayerInfoRecord of simGuiPlayerInfoController_p.h, the playerinfoctrl run 2026-11-30;
// fields there: name, squad, team. That header cannot be included here (this header's own Control/Canvas views clash), so a copy.)
typedef ::PlayerInfoRecord PlayerInfoRec_g;
// (was the stand-in class PlayerInfo_g: it is SimGui::GuiPlayerInfoController, retail RTTI, file simGuiPlayerInfoController.cpp
// (playerinfoctrl run 2026-11-30); a view of it here because simGuiPlayerInfoController_p.h clashes with this header's Control view.
// Method names follow that file (was checkValid, setEnabled, m4ee74c, m4ee5a4; placeholder_names.csv).)
class GuiPlayerInfoController : public Control      // the player / vehicle info page (tag 0x226c9)
{
public:
   virtual ~GuiPlayerInfoController();                         // declared only (the destructor is out of line in retail)
   bool dirty;                                      // +0x1ac: the player edited something (cleared when sent; was `changed`)
   bool b1ad;                                       // +0x1ad (wait room: an edit is waiting to be sent, moved to `dirty` by Ready; was field1ad;
                                                    //  the class's own file never reads it)
   bool takeChanged() { bool c = dirty; dirty = false; return c; }   // inline in retail (GUESS)
   void getInfo(PlayerInfoRecord *rec);             // 0x4ee5d8
   const char *checkName();                         // 0x4ee65c: 0 or the text of what is wrong with the entered player info (was checkValid)
   void setEditable(bool locked);                   // 0x4ee6b4 (was setEnabled(bool enabled): the wait room passes its `enabled`; the class file
                                                    //  reads it as `locked`; meaning open, GUESS both)
   void selectPlayer(int clientId);                 // 0x4ee74c (was m4ee74c)
   void applyPending(bool apply);                   // 0x4ee5a4 (was m4ee5a4)
};
typedef GuiPlayerInfoController PlayerInfo_g;      // the old stand-in name, kept for the draft
// was the stand-in VehicleLab_g (kept as a typedef below): retail's class at these addresses is SimGui::GuiVehCustController
// (vehCustController_p.h; RTTI); 2026-12-03 renamed so the calls into the swapped vehCustController parts resolve. A second, partial
// view of that class: no TU includes both headers.
class GuiVehCustController : public Control
{
public:
   virtual ~GuiVehCustController();                                    // declared only (the destructor is out of line in retail)
   Vehicle *vehicle;                                // +0x1ac: the vehicle being designed / chosen (0 = none)
   int limit1b0, limit1b4, limit1b8, limit1bc, limit1c0;   // +0x1b0..+0x1c0: the server's vehicle limits (GUESS; copied from the globals 0x6b76a4..0x6b76b4)
   char pad1c4[0x1d4 - 0x1c4];
   void setLimits(int a, int b, int c, int d, int e) { limit1b0 = a; limit1b8 = b; limit1b4 = c; limit1c0 = d; limit1bc = e; }   // inline in retail (GUESS)
   bool changed;                                    // +0x1d4: set when the player picked another vehicle
   bool takeChanged() { bool c = changed; changed = false; return c; }   // inline in retail (GUESS)
   bool saved;                                      // +0x1d5: the design is the saved one
   void setSaved(bool value) { saved = value; }     // inline in retail (GUESS)
   char pad1d6[0x1e8 - 0x1d6];
   bool statsValid;                                 // +0x1e8
   bool hasVehicle() { return vehicle != 0; }       // inline in retail (GUESS name)
   bool isSaved() { return vehicle ? saved : true; }   // inline in retail (GUESS name; two copies in 0x53bc08)
   const char *getName() { return vehicle ? vehicle->getDisplayName() : 0; }   // inline in retail (two copies in 0x53c0c0)
   const char *checkValid();                        // 0x4f22fc: 0 or the text of the reason the vehicle is refused (GUESS)
   void getVehicleData(void **data, int *size);     // 0x4f20fc
   void setEnabled(bool enabled);                   // 0x4f240c
   void setVehicle(const char *name);               // 0x4ef3ac (was setVehicleName: the name of vehCustController_p.h, the class's own file, decides)
   void setVehicleFromMemory(int size, const void *data, bool fromNet);   // 0x4ef5f8 (was setVehicle(void *data, void *extra, bool c))
   void rebuildAndSelect();                         // 0x4f10c0 (GUESS name, vehCustController_p.h; was clearVehicle)
   void setTeamMode(bool on);                       // 0x4ef844 (was setTeamFlag)
   void calculateStats();                           // 0x4f0184 (the carried name vehicleLab__calculateVehicleStats)
   bool isModified();                               // 0x4f09d8
   void refresh();                                  // 0x4ef920
   void deleteCustomVehicle();                      // 0x4f0df8 (the carried name vehicleLab__deleteCustomVehicle)
   void setPhase(int phase);                        // 0x4f2084 (GUESS)
};
typedef GuiVehCustController VehicleLab_g;         // the old stand-in name

struct GWCanvasPart_g                               // SimCanvas' GWCanvas half: 0x150 bytes, primary vtable of 153 slots (RTTI Canvas)
{
   WR_V10(a) WR_V10(b) WR_V10(c) WR_V10(d) WR_V10(e) WR_V10(f) WR_V10(g) WR_V10(h) WR_V10(i) WR_V10(j)
   WR_V10(k) WR_V10(l) WR_V10(m) WR_V10(n) WR_V10(o)
   virtual void p0();
   virtual DWORD onMessage(SimObject *sender, DWORD msg);   // slot 151, +0x25c
   char pad[0x150 - 4];
};
class Canvas : public GWCanvasPart_g, public SimObject
{
public:
   char padc[0x1fc - 0x19c];
   float cursorX;                                   // +0x1fc, +0x200: the cursor position (GUESS names; truncated to ints by 0x53ebc0)
   float cursorY;
   Point2I getCursorPos() { return Point2I((int) cursorX, (int) cursorY); }   // GUESS (inline in the 1999 header)
   char padd[0x33d - 0x204];
   bool flag33d;                                    // +0x33d (GUESS: set while the wait room hides the cursor)
   Control *getContentControl();                    // 0x5b44dc
   void makeFirstResponder(Control *ctrl);          // 0x5b443c
   void resetMouse();                               // 0x5b46a8
   void resetUpdateRegions();                       // 0x5b69d8
};

class Delegate : public SimObject, public Responder
{
public:
   bool mbDeleteOnLoseContent;                      // +0x54
   virtual void preRender();                        // slot 23
   virtual void onLoseDelegation();
   virtual void onGainDelegation();
   virtual void onRegainTopDelegation();
   virtual void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);
   virtual Int32 onDialogPop(Control *dialogGui, Int32 message);          // slot 28
   virtual void onNewContentControl(Control *oldGui, Control *newGui);    // slot 29
   virtual void setHelpTag(Int32 helpTag, float timeElapsed, bool mouseClicked);
   virtual void setHelpText(const char *text, float timeElapsed, bool mouseClicked);
};
}

// ---- other files' functions (retail addresses; names GUESSES 0.2-0.3)
extern bool gFlag_6b76b9;                            // 0x6b76b9 (GUESS 0.1)
extern int gLimit_6b76a4, gLimit_6b76a8, gLimit_6b76ac, gLimit_6b76b0, gLimit_6b76b4;   // 0x6b76a4..b4 (GUESS)
extern bool gFlag_6b76b8;                            // 0x6b76b8 (GUESS)
extern SimGui::Vehicle *findGhostPlayer(SimGroup *root);     // 0x478cc4 (vehicle_p1.cpp)
extern void __cdecl releaseVehicleData(void *data);          // 0x44854c (GUESS 0.3: frees the buffer getVehicleData returned)
extern void startShellMusic();                       // 0x55ac00
extern void stopShellMusic();                        // 0x55ac80
extern void setMusicList(const char *list);          // 0x460e10 (GUESS 0.3: takes the ";"-separated track-set names)
namespace SimGui { void hudSetMode(bool a, bool b); }   // 0x509350 (hudManager_p3.cpp, swapped; was setMenuMode (stand-in), 2026-12-04)
extern int isDemoPlaying(SimManager *mgr);          // 0x45bbb8 (GUESS 0.2)
// 0x45c3d0 is DustManager::clearPools() (dustManager.h, dustManager_p2.cpp swapped; isDemoPlaying 0x45bbb8 is DustManager::get): was extern void stopDemo() (stand-in), 2026-12-04


// the three record lists the wait room shows (retail globals; record layouts from the member accesses of 0x53cd00, names GUESSES)
struct VehicleRec_g
{
   char p0[4]; int id; int kind; bool hidden; bool available; char pe[2]; int nameTag;
   char p14[0x64 - 0x14]; int cost; char p68[4]; int type; char p70[0x17c - 0x70]; bool restricted;
};
struct WeaponRec_g
{
   int id; int cost; char p8[0x94 - 8]; int kind; char p98[0xa0 - 0x98]; int nameTag; char pa4[0x178 - 0xa4]; bool restricted;
};
struct ComponentRec_g
{
   int id; UInt32 flags; char p8[8]; int cost; int kind; char p18[0xac - 0x18]; int nameTag; bool restricted;
};
extern VectorPtr<VehicleRec_g *> gVehicleList;          // 0x71f860
extern VectorPtr<WeaponRec_g *> gWeaponList;            // 0x7208c0
extern VectorPtr<ComponentRec_g *> gComponentList;      // 0x71e064

// ---- the wait room class and its helpers (shared by the parts of waitRoomDelegate.cpp)
struct ListEntry                            // 20 B (GUESS names): one row of the vehicle / weapon / ... pick lists built by 0x53cd00
{
   int id;
   const char *name;
   bool restricted;
   int cost;
   int kind;
};

// the PlayerManager of a simulation manager (object id 0x273; an inline helper of a 1999 header in retail: its copies pass the manager in a register)
inline PlayerManager *findPlayerManager(SimManager *m)
{
   return dynamic_cast<PlayerManager *>(m->findObject(0x273));
}

namespace SimGui
{

class WaitRoomDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                          // +0x58
   bool ready;                              // +0x5c (GUESS: the player pressed Ready)
   bool flag5d;                             // +0x5d (GUESS: the vehicle lab was left with Ok)
   bool dialogReturns;                      // +0x5e (GUESS: a confirm dialog is up for a tab switch)
   bool endPending;                         // +0x5f (GUESS: the mission end is to be fired by the next tick)
   bool confirmed;                          // +0x60 (GUESS: the "unsaved vehicle" confirm was accepted)
   GuiChatRecieve *chat;                    // +0x64
   TextFormat *columns[9];                  // +0x68

   WaitRoomDelegate();                      // 0x53bbac
   bool onAdd();                            // slot 13, 0x53c834
   void preRender();                        // slot 23, 0x53c6f8
   void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);    // slot 27, 0x53e4fc
   Int32 onDialogPop(Control *dialogGui, Int32 message);                        // slot 28, 0x53e5fc
   void onNewContentControl(Control *oldGui, Control *newGui);                  // slot 29, 0x53c8c8
   DWORD onMessage(SimObject *sender, DWORD msg);                               // slot 32, 0x53bc08

   void cancelReady();                      // 0x53c070
   void fireMissionEnd();                   // 0x53c0c0 (the brief's name fire_onMissionEnd_2)
   void updateButtons();                    // 0x53c204
   int getVisibleTabMessage();              // 0x53c500
   void showTab(int tabTag);                // 0x53c55c
   void buildLists();                       // 0x53cd00
   void focusControl(int tag);              // 0x53de1c
   void setButtonsEnabled(bool enabled);    // 0x53de84
   void checkVehicleAllowed(int playerId, int reason);              // 0x53def4
   void setTabA(int v);                     // 0x53e040
   void setTabB(int v);                     // 0x53e0c0
   void setTabC(int v);                     // 0x53e130
   void setTabD(int v);                     // 0x53e188
   void setTabE();                          // 0x53e1d0
   void setHelpTagText(const char *text);   // 0x53e1ec
   void layoutLists();                      // 0x53e3bc
};
}

extern int _USERENTRY compareEntries(const void *a, const void *b);        // 0x53bb40

#endif
