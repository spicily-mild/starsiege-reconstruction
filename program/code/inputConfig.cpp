// Reconstruction (Starsiege-only; guessed file name "inputConfig.cpp", confidence 0.6: the 1999 script actionTable.cs says
// "All console commands are prefixed with 'ic' for inputConfig"). Retail 1.000 _TEXT 0x40c8c0-0x40d546, _DATA 0x6b556c-0x6b580c,
// _BSS 0x71d3c0-0x71d3e0.
// File bounds (matcher6, evidence from the retail exe): starts at 0x40c8c0, the constructor of InputConfig::Plugin (first vtable user; the
// block before it, 0x40c84c, is the SimMessageEvent type descriptor, tools/communal_pins.txt, of the previous file). Ends at 0x40d546: the Vector<> communals of the file's
// five element types (0x40d074-0x40d324 Button, Axial, int; the type descriptor 0x40d324; 0x40d380-0x40d546 the two pointer vectors)
// follow its code, then 0x40d548 starts another file (a 20-byte float getter, then a class whose constructor 0x40d560 clears
// {ptr, bool, bool}; its data starts at 0x6b580c). The brief's "may reach 0x40f84c" is wrong: 0x40d548-0x40f84c is the next file(s)
// (ToggledSystem 0x40eae0, the Database/DatabasePlugin code at 0x40f158 are later, separate objects).
// Data: the header default-argument literals ".dtb", ".dtf", ".sae" (BORLAND_QUIRKS O3) open _DATA at 0x6b556c, then this file's strings
// (0x6b557b "Plugin" ... 0x6b57c0 the echo format), the type descriptor reference and the vtable 0x6b57f4 (consoleCallback, ~Plugin,
// SimConsolePlugin::setManager, init, startFrame, endFrame). BSS: the two static Vectors at 0x71d3c0 / 0x71d3d0 (static members here:
// that order of communals, xt after Vector<int>, matches only with them declared in the class, see O4).
// Retail forms found: `atoi(s)` is a macro in Borland's stdlib.h that calls atol (0x6ae17c); echoTable's printf uses the global Console
// and SimTagDictionary::getString(int) (0x591378); the console command callbacks print through the `con` parameter, init through
// the member `console`; a `delete p` of a struct that owns two Vectors inlines the member destructors (flag 2).
// Naming (all GUESSES from the usage strings and actionTable.cs): ButtonDefault/AxialDefault/ActionDefault/ActionMapType.
#include <string.h>
#include <stdlib.h>
#include "inputConfig.h"
#include "grdBlock.h"        // GUESS (these three includes only reproduce retail's _DATA head: the header default-argument literals ".dtb",
#include "grdFile.h"         // ".dtf" and ".sae", BORLAND_QUIRKS O3, at 0x6b556c; which 1999 headers brought them is unknown). They come
#include "simAction.h"       // after inputConfig.h because retail emits Vector<ButtonDefault>, <AxialDefault> and <int> first (O4).
#include "simTagDictionary.h"

namespace InputConfig
{


Plugin::Plugin()
{
   current = 0;
}

Vector<ActionDefault *> Plugin::actionDefaults;      // 0x71d3c0
Vector<ActionMapType *> Plugin::actionMapTypes;      // 0x71d3d0

Plugin::~Plugin()
{
   int i;
   for (i = 0; i < actionDefaults.size(); i++)
      delete actionDefaults[i];
   actionDefaults.setSize(0);
   for (i = 0; i < actionMapTypes.size(); i++)
      delete actionMapTypes[i];
   actionMapTypes.setSize(0);
}

void Plugin::startFrame()
{
}

void Plugin::endFrame()
{
}

void Plugin::init()
{
   console->printf("Plugin");
   console->addCommand(DefaultButtonAction,    "icDefaultButtonAction",    this);
   console->addCommand(DefaultAxialAction,     "icDefaultAxialAction",     this);
   console->addCommand(EchoDefaultActionTable, "icEchoDefaultActionTable", this);
   console->addCommand(NewActionMapType,       "icNewActionMapType",       this);
   console->addCommand(ActionAllowed,          "icActionAllowed",          this);
}

const char *Plugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])
{
   switch (id)
   {
      case DefaultButtonAction:
         if (argc == 5 || argc == 6)
         {
            Int32 tag;
            ButtonDefault b;
            if (getTag(argv[1], tag) && getBool(argv[2], b.makeBreakPaired))
            {
               b.makeValue = atof(argv[3]);
               b.breakValue = atof(argv[4]);
               b.moreInfo = argc == 6 ? stringTable.insert(argv[5]) : 0;
               if (addButton(tag, b))
                  return "true";
            }
         }
         else
            con->printf("icDefaultButtonAction(<action tag>, <make-break paired>, <make value>, <break value>, <optional moreInfoDesc>);");
         break;
      case DefaultAxialAction:
         if (argc == 7 || argc == 8)
         {
            Int32 tag;
            AxialDefault a;
            if (getTag(argv[1], tag) && getBool(argv[2], a.axisFlipped))
            {
               a.deadzone = atof(argv[3]);
               a.scale = atof(argv[4]);
               if (getBool(argv[5], a.centered) && getRangeType(argv[6], a.rangeType))
               {
                  a.moreInfo = argc == 8 ? stringTable.insert(argv[7]) : 0;
                  if (addAxial(tag, a))
                     return "true";
               }
            }
         }
         else
            con->printf("icDefaultAxialAction(<action tag>, <axisFlipped>, <deadzone>, <scale>, <centered>, <rangeType;linear;squared;cubed>, <optional moreInfoDesc>);");
         break;
      case EchoDefaultActionTable:
         echoTable();
         return "true";
      case NewActionMapType:
         if (argc == 3)
         {
            if (findMapType(argv[1]))
               con->printf("%s already exits", argv[1]);
            else
            {
               ActionMapType *m = new ActionMapType;
               m->name = stringTable.insert(argv[1], true);
               m->description = stringTable.insert(argv[2]);
               actionMapTypes.push_back(m);
               current = actionMapTypes.last();
               return "true";
            }
         }
         else
            con->printf("icNewActionMapType(<action map desc>, <sae name>);");
         break;
      case ActionAllowed:
         if (argc == 2)
         {
            if (!current)
               con->printf("must first call icNewActionMapType");
            else
            {
               Int32 tag;
               if (getTag(argv[1], tag))
               {
                  current->allowed.push_back(tag);
                  return "true";
               }
            }
         }
         else
            con->printf("icActionAllowed(<action tag>);");
         break;
   }
   return "false";
}

bool Plugin::getTag(const char *s, Int32 &tag)
{
   if (!s)
      return false;
   tag = atoi(s);
   if (!tag)
   {
      console->printf("invalid action tag");
      return false;
   }
   return true;
}

bool Plugin::getBool(const char *s, bool &b)
{
   if (!s)
      return false;
   if (!stricmp(s, "true"))
      b = true;
   else if (!stricmp(s, "false"))
      b = false;
   else
      return false;
   return true;
}

bool Plugin::getRangeType(const char *s, int &t)
{
   if (!s)
      return false;
   if (!stricmp(s, "linear"))
      t = 0;
   else if (!stricmp(s, "squared"))
      t = 1;
   else if (!stricmp(s, "cubed"))
      t = 2;
   else
      return false;
   return true;
}

bool Plugin::addButton(int tag, ButtonDefault b)
{
   ActionDefault *a = getAction(tag);
   a->buttons.push_back(b);
   return true;
}

bool Plugin::addAxial(int tag, AxialDefault x)
{
   ActionDefault *a = getAction(tag);
   a->axials.push_back(x);
   return true;
}

ActionDefault *Plugin::getAction(int tag)
{
   ActionDefault *a = findAction(tag);
   if (!a)
   {
      ActionDefault *n = new ActionDefault;
      n->tag = tag;
      actionDefaults.push_back(n);
      a = actionDefaults.last();
   }
   return a;
}

ActionDefault *Plugin::findAction(int tag)
{
   for (int i = 0; i < actionDefaults.size(); i++)
      if (actionDefaults[i]->tag == tag)
         return actionDefaults[i];
   return 0;
}

ActionMapType *Plugin::findMapType(const char *name)
{
   for (int i = 0; i < actionMapTypes.size(); i++)
      if (!stricmp(actionMapTypes[i]->name, name))
         return actionMapTypes[i];
   return 0;
}

void Plugin::echoTable()
{
   for (int i = 0; i < actionDefaults.size(); i++)
      Console->printf("%s num: def button: %d: def axial: %d", SimTagDictionary::getString(actionDefaults[i]->tag), actionDefaults[i]->buttons.size(), actionDefaults[i]->axials.size());
}

}
