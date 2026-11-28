// Private header of joinDelegate.cpp (reconstruction, retail 1.000, Starsiege-only; nothing else includes it).
// Layout evidence (all from retail 0x535400-0x537ea8, Ghidra export and retdis):
//  SimGui::AddressBook (name verified, RTTI 0x52e584; the 1999 script addrBook.cs and the strings "$addrbook::name%d" give it): 48 bytes, three Vector<Entry>
//  at +0x00 (IP: addresses), +0x10 (MODEM: entries) and +0x20 (IPX: addresses); the constructor 0x535400 builds them with chunk size 5,
//  the destructor 0x53542c clears all and destroys them in reverse order. Entry (was AddrEntry; RTTI name) is 12 bytes: name, address (both
//  strnew copies), favorite flag at +8. The kind of an address comes from its prefix (getKind 0x5354fc): "IP:" 0, "IPX:" 3, "MODEM:" 1,
//  anything else 4 (no entry for 2).
//  JoinDelegate (RTTI 336 B, bases SimGui::Delegate at 0 (0x4c bytes of SimObject?) and Responder at +0x4c; vtable 0x6e39ac, Responder
//  vtable 0x6e3a38): members from the constructor 0x535f74 and the member accesses of the functions: +0x58 canvas, +0x5c current list
//  kind (0 IP, 1 modem?, 3 IPX, 4 none yet), +0x60 AddressBook (48 B), +0x90 a flag (the "new/edit" dialog is an edit), +0x94, +0x95,
//  +0x96 bools (password dialog open / server needs a password / server has a password), +0x98 a GameInfo copy (0xb8 B, a
//  ServerInfo record: the 0xb8-byte list entries of the server list control, element size from its constructor 0x46073c(.., 5)),
//  +0x140 a Vector (chunk 5, 16 B), the last member at +0x148 (kind 336 B total).
#ifndef _JOINDELEGATE_P_H_
#define _JOINDELEGATE_P_H_
#include "simBase.h"
#include "console.h"
#include "tVector.h"
#include "base.h"
#include "simGuiBase.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiDelegate.h"
#include "simGuiSimpleText.h"
#include "simGuiActiveCtrl.h"
#include "simGuiFancyList.h"
#include "netCSDelegate.h"
#include "esCSDelegate.h"
#include "ircClient.h"

namespace SimGui
{
// SimGui::AddressBook (retail RTTI 0x52e584, 48 B; the namespace and the nested Entry from the RTTI name of its list,
// 0x530050 "Vector<SimGui::AddressBook::Entry>", 16 B). sources.py AddressBook AddrEntry (2026-11-27): no Tribes, fork, Tribes 2 or
// June 1999 debug-build name; only our joinDelegate files and persistent_p.h's local copy. Was: struct AddrEntry and class AddressBook
// at file scope (stand-ins, until 2026-11-27, W-048).
class AddressBook                    // 48 bytes (RTTI 0x52e584)
{
public:
   struct Entry                      // 12 bytes (name Entry verified by RTTI 0x530050; was AddrEntry, GUESS 0.4)
   {
      char *name;
      char *address;
      bool favorite;
   };
   enum Kind { IP = 0, Modem = 1, IPX = 3, Unknown = 4 };
   Vector<Entry> ip;                 // +0x00
   Vector<Entry> modem;              // +0x10
   Vector<Entry> ipx;                // +0x20

   AddressBook();                                   // 0x535400
   ~AddressBook();                                  // 0x53542c
   bool readQuoted(class StreamIO *stream, char *buf, int size);   // 0x535478 (name GUESS 0.3)
   static int getKind(const char *address);         // 0x5354fc (name GUESS 0.4)
   bool add(const char *name, const char *address, bool favorite, bool setFavorite);   // 0x535574 (GUESS 0.4)
   void remove(const char *address);                // 0x53576c (GUESS 0.4)
   void clearAll();                                 // 0x535970 (GUESS 0.4)
   void clearList(int kind);                        // 0x535998 (GUESS 0.4)
   Entry *find(const char *address);                // 0x535a44 (GUESS 0.4)
   void load();                                     // 0x535b58 (GUESS 0.4)
   void saveDefault();                              // 0x535c84 (GUESS 0.3)
   void save(const char *file, bool onlyFavorites); // 0x535c94 (GUESS 0.4)
};
}
typedef char AddressBookEntry_size_check[sizeof(SimGui::AddressBook::Entry) == 12 ? 1 : -1];
typedef char AddressBook_size_check[sizeof(SimGui::AddressBook) == 48 ? 1 : -1];             // RTTI 0x52e584: 48 B
typedef char AddressBookVector_size_check[sizeof(Vector<SimGui::AddressBook::Entry>) == 16 ? 1 : -1];   // RTTI 0x530050: 16 B

// ---- placeholders for classes whose retail code is in other files (names GUESSES; the twin-swapped ones keep their real names:
// TextList_g::findEntry 0x4e3280, ComboBox_g::updateFromArrayCtrl 0x4dd3b8, as in optionsDelegate_p.h)
// was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList (RTTI 0x4c56fc; guiTextEdit_p.h declares it whole,
// simGuiTextEdit_p0a..p7 define these members); only the members this file calls, as in optionsDelegate_p.h
namespace SimGui
{
class GuiTextList
{
public:
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void clear();                           // 0x4e3260
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   int getSelectedIndex();                 // 0x4e3884 (was getSelected, GUESS; the name of guiTextEdit_p.h)
   const char *getSelectedText();          // 0x4e388c
};
}
typedef SimGui::GuiTextList TextList_g;    // was the stand-in struct TextList_g
namespace SimGui
{
// the combo box's list (RTTI SimGui::GuiComboTextList, guiCombo_p.h): the two members this file calls were TextList_g::setLastEntryTag
// and getSelectedTag (stand-ins, 2026-11-26); retail has them as the subclass's 0x4dc048 / 0x4dc074 (names GUESSES, guiCombo_p.h)
class GuiComboTextList : public GuiTextList
{
public:
   void setLastEntryData(void *data);      // 0x4dc048 (was TextList_g::setLastEntryTag)
   void *getSelectedData();                // 0x4dc074 (was TextList_g::getSelectedTag)
};
}
namespace SimGui
{
class GuiComboBox
{
   // was ComboBox_g (stand-in, 2026-11-26): the real class is SimGui::GuiComboBox (RTTI; guiCombo_p.h)
public:
   GuiComboTextList *getArrayCtrl();       // 0x4dd3a8 (returns the popup's array control; retail type as guiCombo_p.h)
   void updateFromArrayCtrl();             // 0x4dd3b8 (swapped twin)
};
}

namespace SimGui
{
// retail RTTI SimGui::GuiServerList (916 B = 0x394, base GuiFancyList 0x360; vtable users: this file's functions only read it). Members
// from the accesses: +0x384 a Vector of GameInfo pointers (count, size, chunk, flags, array at +0x390). GUESS names (0.3).
struct GameInfoVec
{
   int count;
   int arraySize;
   short chunk;
   short flags;
   ESCSDelegate::GameInfo **items;
};
class GuiServerList : public GuiFancyList
{
public:
   char pad360[0x384 - 0x360];
   GameInfoVec servers;                    // +0x384
   ~GuiServerList();                       // declared only (retail: out of line elsewhere)
   void clear();                           // 0x4e5d3c
   void addAddress(const char *name, const char *address, bool favorite);   // 0x4e583c (GUESS 0.3)
   void addServer(ESCSDelegate::GameInfo *info);                          // 0x4e5974 (GUESS 0.3)
   void removeAddress(const char *address);                               // 0x4e5c68 (GUESS 0.3)
};
// retail RTTI SimGui::GuiPhoneList (888 B = 0x378): +0x368 a Vector of {name, number} (8 B each; array at +0x374)
struct PhoneEntry { char *name; char *number; };
struct PhoneVec
{
   int count;
   int arraySize;
   short chunk;
   short flags;
   PhoneEntry *items;
};
class GuiPhoneList : public GuiFancyList
{
public:
   char pad360[0x368 - 0x360];
   PhoneVec phones;                        // +0x368
   ~GuiPhoneList();                        // declared only
   void clear();                           // 0x4e6dbc
   void addPhone(const char *name, const char *number);    // 0x4e6af4 (GUESS 0.3)
   void removeNumber(const char *number);                  // 0x4e6cf4 (GUESS 0.3)
   void setNumber(const char *number);                     // 0x4e6a88 (GUESS 0.2)
};
// the scroll containers of the two lists (RTTI GuiServerScrollList / GuiPhoneScrollList / GuiPlayerScrollList, 476 B each, base
// GuiFancyScrollList): constructed inline by onNewContentControl and onDialogPush with their tag set in the constructor (GUESS 0.4)
class GuiServerScrollList : public GuiFancyScrollList { public: GuiServerScrollList() { tag = 0x230f2; } ~GuiServerScrollList(); bool onAdd(); };   // onAdd: declared only, so the vtable is external as in retail (key function elsewhere)
class GuiPhoneScrollList : public GuiFancyScrollList { public: GuiPhoneScrollList() { tag = 0x230f4; } ~GuiPhoneScrollList(); bool onAdd(); };   // onAdd: declared only, so the vtable is external as in retail (key function elsewhere)
class GuiPlayerScrollList : public GuiFancyScrollList { public: GuiPlayerScrollList() { tag = 0x230fe; } ~GuiPlayerScrollList(); bool onAdd(); };   // onAdd: declared only, so the vtable is external as in retail (key function elsewhere)

// the 1999 IRCClient has a member the Tribes one lacks: onJoinServer (0x667b80; arguments from the call in onMessage; names GUESS 0.3)
struct IRCClientEx : public IRCClient
{
   void onJoinServer(const char *game, const char *host, const char *address, bool invalid, bool passworded);
};

// reads the two pending counters of the client delegate (the lists of open ping and game requests, +0xb4 and +0xc4; GUESS 0.3)
struct CDelPeek : public Net::CSDelegate
{
   int pending() { return pingList.size() + gameList.size(); }
};

class JoinDelegate : public Delegate
{
   typedef Delegate Parent;
public:
   Canvas *canvas;                         // +0x58 (found as "simCanvas", onAdd)
   int kind;                               // +0x5c which list is shown: 0 IP, 1 modem, 3 IPX, 4 none yet (GUESS 0.4)
   AddressBook book;                       // +0x60
   int editMode;                           // +0x90 (0 add, 1 edit: the add/edit dialog 0x1adb7; GUESS 0.3)
   bool passwordPending;                   // +0x94 (the password dialog is open; GUESS 0.4)
   bool needsPassword;                     // +0x95 (the chosen server has a password; GUESS 0.4)
   bool hasPassword;                       // +0x96 (GUESS 0.3)
   ESCSDelegate::GameInfo info;            // +0x98 (0xb8 B; the picked server's record)

   JoinDelegate();                         // 0x535f74
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x52ce08 (other file)
   virtual ~JoinDelegate();                // slot 7, 0x52e538 (other file)
   bool onAdd();                           // slot 13, 0x536080
   void onRemove();                        // slot 14, 0x536104
   void preRender();                       // slot 23, 0x536870
   void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);   // slot 27, 0x537844
   Int32 onDialogPop(Control *dialogGui, Int32 message);                       // slot 28, 0x537d04
   void onNewContentControl(Control *oldGui, Control *newGui);                 // slot 29, 0x537194
   DWORD onMessage(SimObject *sender, DWORD msg);                              // slot 32, 0x537324

   void setupConnectionCombo();            // 0x536134 (GUESS 0.3)
   void showList(bool useKind, int newKind);   // 0x536214 (GUESS 0.4)
   void updateButtons();                   // 0x536514 (GUESS 0.4)
   void pollMaster();                      // 0x536758 (GUESS 0.4)
   void pingAll();                         // 0x536a44 (GUESS 0.3)
   bool checkSelected();                   // 0x536ad0 (GUESS 0.3)
   void joinSelected();                    // 0x536ce8 (GUESS 0.4)
   void removeSelected();                  // 0x536da0 (GUESS 0.4)
   void pickServer();                      // 0x536eac (GUESS 0.4)
   void onGameInfo(ESCSDelegate::GameInfo *gi);   // 0x537104 (called by ESCSDelegate::gotGameInfo on object 0x281; GUESS 0.4)
   void saveConnectionType();              // 0x53780c (GUESS 0.3)
   void setupAddDialog(Control *dialog);   // 0x537900 (GUESS 0.3)
   void addFromDialog(Control *dialog);    // 0x537aa4 (GUESS 0.3)
};
};
#endif
