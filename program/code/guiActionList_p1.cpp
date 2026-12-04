// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActionList, part 1 of guiActionList.cpp: retail 0x5042a0-0x505960 (compareRows .. assignText:
// 18 functions incl. the constructor, which emits the vtable and the ten Responder thunks) and the data 0x6db87c-0x6dbc.. (statics, header literals, literals, vtables). Bounds and layout: guiActionList.cpp, guiActionList.h.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal (C38, in this order)
#include "grdFile.h"
#include "simAction.h"
#include "guiActionList.h"

// 0x6db87c / 0x6db880: the sort key and direction of the list being sorted (set by sort(), read by the row compare callback)
static int sortKeyNow = 0;
static bool sortIncNow = true;

// the display-name buffers (retail _BSS 0x722a8c and 0x722adc)
static char modifierText[80];
static char nameText[256];

void keyName(const SimInputEvent *ev);     // 0x505518, defined below

// 0x5042a0: qsort callback, compares two rows (GUESS 0.4): the first key is the sort column, ties fall through to the action
// text, the device and the object
int _USERENTRY compareRows(const void *pa, const void *pb)
{
   const SimActionMap::Node *a = (const SimActionMap::Node *) pa;
   const SimActionMap::Node *b = (const SimActionMap::Node *) pb;
   bool aBreak = a->extraDataA && a->event.action == SI_BREAK;
   bool bBreak = b->extraDataA && b->event.action == SI_BREAK;
   if (aBreak && bBreak)
      return 0;
   if (aBreak)
      return 1;
   if (bBreak)
      return -1;
   bool tie = false;
   bool less = true;
   switch (sortKeyNow)
   {
      case 0:
      {
         int c = stricmp((const char *) a->extraDataB, (const char *) b->extraDataB);
         if (c == 0)
            tie = true;
         else
            less = c < 0;
         break;
      }
      case 1:
         if (a->event.deviceType == b->event.deviceType)
         {
            if (a->event.deviceInst == b->event.deviceInst)
               tie = true;
            else
               less = a->event.deviceInst < b->event.deviceInst;
         }
         else
            less = a->event.deviceType < b->event.deviceType;
         break;
      case 2:
      case 3:
         if (a->event.objType == b->event.objType)
         {
            if (a->event.modifier == b->event.modifier)
            {
               if (a->event.objInst == b->event.objInst)
               {
                  if (a->event.action == b->event.action)
                     tie = true;
                  else
                     less = a->event.action < b->event.action;
               }
               else if (a->event.deviceType == SI_KEYBOARD && b->event.deviceType == SI_KEYBOARD)
               {
                  if (DIKCodeList[a->event.objInst].name || DIKCodeList[b->event.objInst].name)
                  {
                     if (DIKCodeList[a->event.objInst].name && DIKCodeList[b->event.objInst].name)
                        less = strcmp(DIKCodeList[a->event.objInst].name, DIKCodeList[b->event.objInst].name) < 0;
                     else
                        less = DIKCodeList[a->event.objInst].name == 0;
                  }
                  else if (DIKCodeList[a->event.objInst].lower == 0 || DIKCodeList[b->event.objInst].lower == 0)
                     less = a->event.objInst < b->event.objInst;
                  else
                     less = DIKCodeList[a->event.objInst].lower < DIKCodeList[b->event.objInst].lower;
               }
               else
                  less = a->event.objInst < b->event.objInst;
            }
            else
               less = a->event.modifier < b->event.modifier;
         }
         else
            less = a->event.objType < b->event.objType;
         break;
   }
   if (tie)
   {
      int c = stricmp((const char *) a->extraDataB, (const char *) b->extraDataB);
      tie = c == 0;
      less = c < 0;
   }
   if (tie)
   {
      if (a->event.deviceType == b->event.deviceType)
      {
         if (a->event.deviceInst == b->event.deviceInst)
            tie = true;
         else
            less = a->event.deviceInst < b->event.deviceInst;
      }
      else
         less = a->event.deviceType < b->event.deviceType;
   }
   if (tie)
   {
      if (a->event.objType == b->event.objType)
      {
         if (a->event.modifier == b->event.modifier)
         {
            if (a->event.objInst == b->event.objInst)
               less = a->event.action <= b->event.action;
            else if (a->event.deviceType == SI_KEYBOARD && b->event.deviceType == SI_KEYBOARD)
            {
               if (DIKCodeList[a->event.objInst].name || DIKCodeList[b->event.objInst].name)
               {
                  if (DIKCodeList[a->event.objInst].name && DIKCodeList[b->event.objInst].name)
                     less = strcmp(DIKCodeList[a->event.objInst].name, DIKCodeList[b->event.objInst].name) < 0;
                  else
                     less = DIKCodeList[a->event.objInst].name == 0;
               }
               else if (DIKCodeList[a->event.objInst].lower == 0 || DIKCodeList[b->event.objInst].lower == 0)
                  less = a->event.objInst < b->event.objInst;
               else
                  less = DIKCodeList[a->event.objInst].lower < DIKCodeList[b->event.objInst].lower;
            }
            else
               less = a->event.objInst < b->event.objInst;
         }
         else
            less = a->event.modifier < b->event.modifier;
      }
      else
         less = a->event.objType < b->event.objType;
   }
   int result;
   if (less)
   {
      result = -1;
      if (!sortIncNow)
         result += 2;
   }
   else
   {
      result = 1;
      if (!sortIncNow)
         result += -2;
   }
   return result;
}


namespace SimGui
{

// 0x5046ec (C30: emits the vtable and the Responder thunks)
GuiActionList::GuiActionList()
   : maps(5)
{
   numColumns = 8;
   fixedSize.set(1, 0);
   fontNameTagHL = 0x251de;
   fontNameTagDisabled = 0x251df;
   numRows = 0;
   varPrefix = "$client::GFLAction";
   tag = 0x234df;
   message = 0x234df;
   current = 0;
   sortIncreasing = false;
   defaultMap = 0;
}

// 0x504784
bool GuiActionList::onAdd()
{
   if (!Parent::onAdd())
      return false;
   strcpy(columns[0].name, SimTagDictionary::getString(0x1fdeb));
   setColumnLimits(0, 30, 300);
   setColumnWidth(0, Console->getIntVariable("$client::GFLAction0", 200));
   strcpy(columns[1].name, SimTagDictionary::getString(0x1fdef));
   setColumnLimits(1, 30, 300);
   setColumnWidth(1, Console->getIntVariable("$client::GFLAction1", 70));
   strcpy(columns[2].name, SimTagDictionary::getString(0x1fdf0));
   setColumnLimits(2, 30, 300);
   setColumnWidth(2, Console->getIntVariable("$client::GFLAction2", 125));
   strcpy(columns[3].name, SimTagDictionary::getString(0x1fddb));
   setColumnLimits(3, 30, 500);
   setColumnWidth(3, Console->getIntVariable("$client::GFLAction3", 300));
   numColumns = 4;
   sortKey = Console->getIntVariable("$client::GFLActionSort", 0);
   if (numColumns <= sortKey)
      sortKey = 0;
   sortIncreasing = Console->getBoolVariable("$client::GFLActionSortInc", true);
   sort();
   loadColumns();
   loadMaps();
   return true;
}

// 0x5049b8: sort the rows of the displayed map by the column chosen (GUESS 0.4)
void GuiActionList::sort()
{
   sortKeyNow = sortKey;
   sortIncNow = sortIncreasing;
   if (current)
   {
      if (current->map->map.size() > 1)
      {
         m_qsort(current->map->map.address(), current->map->map.size(), sizeof(SimActionMap::Node), compareRows);
         pairNodes(current);
      }
   }
}

// 0x504a10
void GuiActionList::onRemove()
{
   Parent::onRemove();
}

}

// 0x504a18: name of the device of an input event ("Mouse", "Keyboard", "Joystick 2", ...) (GUESS 0.4)
const char *eventDeviceName(const SimInputEvent *ev)
{
   if (ev->deviceInst)
   {
      switch (ev->deviceType)
      {
         case SI_MOUSE:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fdf3), ev->deviceInst + 1);
            return nameText;
         case SI_POINTER:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fdf7), ev->deviceInst + 1);
            return nameText;
         case SI_KEYBOARD:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fdf4), ev->deviceInst + 1);
            return nameText;
         case SI_JOYSTICK:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fdf5), ev->deviceInst + 1);
            return nameText;
         default:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fdf2), ev->deviceInst + 1);
            return nameText;
      }
   }
   switch (ev->deviceType)
   {
      case SI_MOUSE:
         return SimTagDictionary::getString(0x1fdf3);
      case SI_POINTER:
         return SimTagDictionary::getString(0x1fdf7);
      case SI_KEYBOARD:
         return SimTagDictionary::getString(0x1fdf4);
      case SI_JOYSTICK:
         return SimTagDictionary::getString(0x1fdf5);
   }
   return SimTagDictionary::getString(0x1fdf2);
}

// 0x504b64: name of the object of an input event ("Button 3", "Joystick axis X", "alt-shift-F5", ...) (GUESS 0.4)
const char *eventObjectName(const SimInputEvent *ev)
{
   if (ev->objType == SI_KEY)
   {
      keyName(ev);
      sprintf(nameText, "%s: %s", SimTagDictionary::getString(0x1fe01), modifierText);
      return nameText;
   }
   if (ev->objType == SI_BUTTON)
   {
      sprintf(nameText, "%s: %d", SimTagDictionary::getString(0x1fe03), ev->objInst + 1);
      return nameText;
   }
   if (ev->objInst)
   {
      switch (ev->objType)
      {
         case SI_POV:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fe04), ev->objInst + 1);
            return nameText;
         case SI_XPOV:
            sprintf(nameText, "%s %d: X", SimTagDictionary::getString(0x1fe04), ev->objInst + 1);
            return nameText;
         case SI_YPOV:
            sprintf(nameText, "%s %d: Y", SimTagDictionary::getString(0x1fe04), ev->objInst + 1);
            return nameText;
         case SI_UPOV:
            sprintf(nameText, "%s %d: %s", SimTagDictionary::getString(0x1fe04), ev->objInst + 1, SimTagDictionary::getString(0x1fe05));
            return nameText;
         case SI_DPOV:
            sprintf(nameText, "%s %d: %s", SimTagDictionary::getString(0x1fe04), ev->objInst + 1, SimTagDictionary::getString(0x1fe06));
            return nameText;
         case SI_LPOV:
            sprintf(nameText, "%s %d: %s", SimTagDictionary::getString(0x1fe04), ev->objInst + 1, SimTagDictionary::getString(0x1fe07));
            return nameText;
         case SI_RPOV:
            sprintf(nameText, "%s %d: %s", SimTagDictionary::getString(0x1fe04), ev->objInst + 1, SimTagDictionary::getString(0x1fe08));
            return nameText;
         case SI_XAXIS:
            sprintf(nameText, "%s %d: X", SimTagDictionary::getString(0x1fe02), ev->objInst + 1);
            return nameText;
         case SI_YAXIS:
            sprintf(nameText, "%s %d: Y", SimTagDictionary::getString(0x1fe02), ev->objInst + 1);
            return nameText;
         case SI_ZAXIS:
            sprintf(nameText, "%s %d: Z", SimTagDictionary::getString(0x1fe02), ev->objInst + 1);
            return nameText;
         case SI_RXAXIS:
            sprintf(nameText, "%s %d: X", SimTagDictionary::getString(0x1fe09), ev->objInst + 1);
            return nameText;
         case SI_RYAXIS:
            sprintf(nameText, "%s %d: Y", SimTagDictionary::getString(0x1fe09), ev->objInst + 1);
            return nameText;
         case SI_RZAXIS:
            sprintf(nameText, "%s %d: Z", SimTagDictionary::getString(0x1fe09), ev->objInst + 1);
            return nameText;
         case SI_SLIDER:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fe0b), ev->objInst + 1);
            return nameText;
         default:
            sprintf(nameText, "%s %d", SimTagDictionary::getString(0x1fe0a), ev->objInst + 1);
            return nameText;
      }
   }
   switch (ev->objType)
   {
      case SI_POV:
         sprintf(nameText, "%s", SimTagDictionary::getString(0x1fe04));
         return nameText;
      case SI_XPOV:
         sprintf(nameText, "%s: X", SimTagDictionary::getString(0x1fe04));
         return nameText;
      case SI_YPOV:
         sprintf(nameText, "%s: Y", SimTagDictionary::getString(0x1fe04));
         return nameText;
      case SI_UPOV:
         sprintf(nameText, "%s: %s", SimTagDictionary::getString(0x1fe04), SimTagDictionary::getString(0x1fe05));
         return nameText;
      case SI_DPOV:
         sprintf(nameText, "%s: %s", SimTagDictionary::getString(0x1fe04), SimTagDictionary::getString(0x1fe06));
         return nameText;
      case SI_LPOV:
         sprintf(nameText, "%s: %s", SimTagDictionary::getString(0x1fe04), SimTagDictionary::getString(0x1fe07));
         return nameText;
      case SI_RPOV:
         sprintf(nameText, "%s: %s", SimTagDictionary::getString(0x1fe04), SimTagDictionary::getString(0x1fe08));
         return nameText;
      case SI_XAXIS:
         sprintf(nameText, "%s: X", SimTagDictionary::getString(0x1fe02));
         return nameText;
      case SI_YAXIS:
         sprintf(nameText, "%s: Y", SimTagDictionary::getString(0x1fe02));
         return nameText;
      case SI_ZAXIS:
         sprintf(nameText, "%s: Z", SimTagDictionary::getString(0x1fe02));
         return nameText;
      case SI_RXAXIS:
         sprintf(nameText, "%s: X", SimTagDictionary::getString(0x1fe09));
         return nameText;
      case SI_RYAXIS:
         sprintf(nameText, "%s: Y", SimTagDictionary::getString(0x1fe09));
         return nameText;
      case SI_RZAXIS:
         sprintf(nameText, "%s: Z", SimTagDictionary::getString(0x1fe09));
         return nameText;
      case SI_SLIDER:
         sprintf(nameText, "%s 1", SimTagDictionary::getString(0x1fe0b));
         return nameText;
      default:
         sprintf(nameText, "%s 1", SimTagDictionary::getString(0x1fe0a));
         return nameText;
   }
}

namespace SimGui
{

// 0x50517c: the text of the value column of a row: the values of a button (make/break pair), or the flags of an axis
// binding (flip, center, square, cube, dead zone, scale) (GUESS 0.4)
const char *GuiActionList::valueText(SimActionMap::Node *node)
{
   if (!isAxialEvent(&node->event))
   {
      if (node->extraDataA)
      {
         if (node->event.action == SI_MAKE)
            sprintf(nameText, "%s: %.1f, %s: %.1f", SimTagDictionary::getString(0x1fdf8), (double) node->action.fValue,
                    SimTagDictionary::getString(0x1fdf9), (double) ((SimActionMap::Node *) node->extraDataA)->action.fValue);
         else
            return 0;
      }
      else if (node->flags & SimActionFlagValue)
      {
         if (node->event.action == SI_MAKE)
            sprintf(nameText, "%s: %.1f", SimTagDictionary::getString(0x1fdfd), (double) node->action.fValue);
         else
            sprintf(nameText, "%s: %.1f", SimTagDictionary::getString(0x1fdfd), (double) node->action.fValue);
      }
      else
         return 0;
      return nameText;
   }
   nameText[0] = 0;
   if (node->flags & SimActionFlagFlip)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      strcat(nameText, SimTagDictionary::getString(0x1fe00));
   }
   if (node->flags & SimActionFlagCenter)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      strcat(nameText, SimTagDictionary::getString(0x1fdfe));
   }
   if (node->flags & SimActionFlagDeadZone)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      char text[80];
      sprintf(text, "%s: %.1f", SimTagDictionary::getString(0x1fdff), (double) node->action.deadZone);
      strcat(nameText, text);
   }
   if (node->flags & SimActionFlagSquare)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      strcat(nameText, SimTagDictionary::getString(0x1fdfb));
   }
   if (node->flags & SimActionFlagCube)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      strcat(nameText, SimTagDictionary::getString(0x1fdfc));
   }
   if (node->flags & SimActionFlagScale)
   {
      if (nameText[0])
         strcat(nameText, ", ");
      char text[80];
      sprintf(text, "%s: %.1f", SimTagDictionary::getString(0x1fe24), (double) node->action.scale);
      strcat(nameText, text);
   }
   return nameText;
}

// 0x5053f8: draw one cell of a row: the action text, the device, the object or the value (GUESS 0.4)
void GuiActionList::onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row)
{
   if (current)
   {
      GFXFont *font = (row == selectedRow) ? hFontHL : hFontDisabled;
      SimActionMap::Node *node = &current->map->map[row];
      const char *text = 0;
      switch (columns[col].id)
      {
         case 0:
            text = (const char *) node->extraDataB;
            break;
         case 1:
            text = eventDeviceName(&node->event);
            break;
         case 2:
            text = eventObjectName(&node->event);
            break;
         case 3:
            text = valueText(node);
            break;
      }
      if (text && *text)
      {
         Point2I textPos(4, ((cellHeight - font->getHeight()) >> 1) - 3);
         textPos += pos;
         sfc->drawText_p(font, &textPos, text);
      }
      Parent::onRenderCell(sfc, col, pos, row);
   }
}

};

// 0x505518
void keyName(const SimInputEvent *ev)
{
   modifierText[0] = 0;
   if (ev->modifier & SI_ALT)
      strcat(modifierText, "alt-");
   if (ev->modifier & SI_SHIFT)
      strcat(modifierText, "shift-");
   if (ev->modifier & SI_CTRL)
      strcat(modifierText, "ctrl-");
   if (DIKCodeList[ev->objInst].name)
      strcat(modifierText, DIKCodeList[ev->objInst].name);
   else
   {
      int n = strlen(modifierText);
      modifierText[n++] = DIKCodeList[ev->objInst].lower;
      modifierText[n] = 0;
   }
}

namespace SimGui
{

// 0x5055b8
void GuiActionList::onWake()
{
}

// 0x5055bc: show the action map of that name (GUESS 0.4)
void GuiActionList::load(StringTableEntry mapName)
{
   current = 0;
   numRows = 0;
   for (int i = 0; i < maps.size(); i++)
   {
      if (mapName == maps[i]->name)
      {
         current = maps[i];
         if (current == defaultMap)
         {
            ActionCoordinator *obj = ActionCoordinator::find(manager);
            if (obj)
               obj->unmapActions();
            pairNodes(current);
         }
         numRows = maps[i]->unpaired;
      }
   }
   sort();
   setSelectedRow(0);
}

// 0x505654: write every loaded action map as a "newActionMap( file );" script block (GUESS 0.4)
void GuiActionList::save(StreamIO &stream)
{
   for (int i = 0; i < maps.size(); i++)
   {
      if ((bool) maps[i]->map)
      {
         char text[256];
         sprintf(text, "newActionMap( %s", maps[i]->file);
         text[strlen(text) - 4] = 0;
         strcat(text, " );\r\n");
         int n = strlen(text);
         stream.write(n, text);
         SimInputPlugin::writeActionMap(stream, maps[i]->map);
         stream.write(4, "\r\n\r\n");
      }
   }
}

// 0x505734: load (or create, by script) the action map of every type the InputConfig plugin knows (GUESS 0.4)
void GuiActionList::loadMaps()
{
   for (int i = 0; i < InputConfig::Plugin::actionMapTypes.size(); i++)
   {
      GuiActionList::Category *m = new GuiActionList::Category;
      m->file = InputConfig::Plugin::actionMapTypes[i]->description;
      m->map = SimResource::get(manager)->load(m->file, true);
      if (!(bool) m->map)
      {
         char text[256];
         sprintf(text, "newActionMap( %s", m->file);
         text[strlen(text) - 4] = 0;
         strcat(text, " );");
         Console->evaluate(text, true, 0, 0);
         m->map = SimResource::get(manager)->load(m->file, true);
      }
      m->unpaired = 0;
      m->name = InputConfig::Plugin::actionMapTypes[i]->name;
      if ((bool) m->map)
         pairNodes(m);
      if (stricmp(m->name, SimTagDictionary::getString(0x7a443)) == 0)
         defaultMap = m;
      maps.push_back(m);
   }
}

// 0x5058e0: the display text of a row: the action's name, or the "more info" text of the matching default (GUESS 0.4)
void GuiActionList::assignText(SimActionMap::Node *node)
{
   node->extraDataB = (void *) SimTagDictionary::getString(node->action.action);
   InputConfig::ActionDefault *def = InputConfig::Plugin::findAction(node->action.action);
   if (def)
   {
      float value = 0;
      if (node->extraDataA)
         value = ((SimActionMap::Node *) node->extraDataA)->action.fValue;
      int index = findMatchingOption(def, node, node->extraDataA != 0, value);
      if (index >= 0)
      {
         if (isAxialEvent(&node->event))
         {
            const char *info = def->axials[index].moreInfo;
            if (info)
               node->extraDataB = (void *) info;
         }
         else
         {
            const char *info = def->buttons[index].moreInfo;
            if (info)
               node->extraDataB = (void *) info;
         }
      }
   }
}

};
