// Reconstruction (private header of inputConfig*.cpp; nothing else includes it). Not a 1999 header: every name is a GUESS
// (confidence 0.4-0.7) taken from the console commands the 1999 script actionTable.cs calls (icDefaultButtonAction,
// icDefaultAxialAction, icEchoDefaultActionTable, icNewActionMapType, icActionAllowed) and their usage strings in retail.
// Layout evidence (retail 1.000): RTTI InputConfig::Plugin 16 B, base SimConsolePlugin (12 B) + one pointer at +0xc
// (the ctor 0x40c8c0 clears it; icActionAllowed tests it: "must first call icNewActionMapType"); vtable 0x6b57f4.
// ActionDefault 0x24 B (operator new size seen at 0x40cef8): tag at +0, Vector<ButtonDefault> at +4 (elements 0x10 B, see
// 0x40ce70) and Vector<AxialDefault> at +0x14 (elements 0x14 B, 0x40ceb4). ActionMapType 0x18 B (0x40ca3c case 3): name +0,
// description +4, Vector<int> allowed tags at +8 (array pointer at +0x14). Two global vectors at 0x71d3c0 / 0x71d3d0.
#ifndef _INPUTCONFIG_H_
#define _INPUTCONFIG_H_
#include <base.h>
#include "tVector.h"
#include "stringTable.h"
#include "console.h"
#include "simConsolePlugin.h"

namespace InputConfig
{

// 0x10 B element of ActionDefault::buttons (icDefaultButtonAction: <action tag>, <make-break paired>, <make value>, <break value>, <moreInfoDesc>)
struct ButtonDefault
{
   bool  makeBreakPaired;   // +0
   float makeValue;         // +4
   float breakValue;        // +8
   StringTableEntry moreInfo;   // +0xc
};

// 0x14 B element of ActionDefault::axials (icDefaultAxialAction: <action tag>, <axisFlipped>, <deadzone>, <scale>, <centered>, <rangeType>, <moreInfoDesc>)
struct AxialDefault
{
   bool  axisFlipped;       // +0
   bool  centered;          // +1
   float deadzone;          // +4
   float scale;             // +8
   int   rangeType;         // +0xc: 0 linear, 1 squared, 2 cubed
   StringTableEntry moreInfo;   // +0x10
};

struct ActionDefault     // 0x24 B
{
   int tag;
   Vector<ButtonDefault> buttons;
   Vector<AxialDefault>  axials;
};

struct ActionMapType     // 0x18 B
{
   StringTableEntry name;
   StringTableEntry description;
   Vector<Int32> allowed;   // Int32 (= long): the retail copy of its Vector code at 0x40d240 is the one SimGui::TextWrap etc. use (Vector<Int32>)
};

class Plugin : public SimConsolePlugin
{
   enum CallbackID
   {
      DefaultButtonAction,
      DefaultAxialAction,
      EchoDefaultActionTable,
      NewActionMapType,
      ActionAllowed
   };
   ActionMapType *current;   // +0xc
   static Vector<ActionDefault *> actionDefaults;
   static Vector<ActionMapType *> actionMapTypes;

   static ActionDefault *findAction(int tag);            // 0x40cf80
   static ActionMapType *findMapType(const char *name);  // 0x40cfa8
   bool getTag(const char *s, Int32 &tag);                 // 0x40cd78
   bool getBool(const char *s, bool &b);                 // 0x40cdc0
   bool getRangeType(const char *s, int &t);             // 0x40ce08
   bool addButton(int tag, ButtonDefault b);             // 0x40ce70
   bool addAxial(int tag, AxialDefault a);               // 0x40ceb4
   ActionDefault *getAction(int tag);                    // 0x40cef8 (find or create)
   void echoTable();                                     // 0x40cfe4
public:
   Plugin();
   virtual ~Plugin();
   virtual const char *consoleCallback(CMDConsole *, int id, int argc, const char *argv[]);
   virtual void init();
   virtual void startFrame();
   virtual void endFrame();
};

}
#endif
