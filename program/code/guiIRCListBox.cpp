// Reconstruction (retail 1.000), Starsiege-only guess name: SimGui::GuiIRCListBox, SimGui::GuiIRCPeopleListBox and
// SimGui::GuiIRCChannelListBox, the people list and the channel list of the IRC chat window (retail 0x4c4a30-0x4c5768).
// Layout and names: guiIRCListBox.h (names GUESSES 0.3 except the RTTI ones). Nearest Tribes references: FearGuiIRCNicks.cpp
// (FGIRCNicknames::onRightMouseUp, the people popup menu) and FearGuiIRCChanCtrl.cpp (FGIRCChannelCtrl::onRightMouseUp, the channel
// popup menu); rendering and layout are Starsiege-only (GuiTextList has SimpleText, not ArrayCtrl, as its base).
// Bounds (evidence): the file starts at 0x4c4a30, the constructor of GuiIRCListBox (it calls the GuiTextList constructor 0x4e349c and
// stores vtable 0x6cebe8); the lead's brief put that 80-byte constructor at the end of the previous file by its size. It ends with
// the Vector<UInt32> template triple (0x4c5548 destructor 48 B, 0x4c5578 constructor 28 B, 0x4c5594 resize 152 B), the type
// descriptor data (0x4c562c, "SimGui::GuiIRCListBox") and the Responder thunks 0x4c56a4-0x4c56f4/0x4c56fc; 0x4c5768 starts the next file.
#include <string.h>
#include "guiIRCListBox.h"

namespace SimGui
{

// 0x4c4a30
GuiIRCListBox::GuiIRCListBox()
: iconColumns(0), iconTags1(5), iconTags2(5), rowFlags(5)
{
}

// 0x4c4a80 (slot 7): the destructor of GuiTextList and SimpleText run inline here (see the header)
GuiIRCListBox::~GuiIRCListBox()
{
}

// 0x4c4b74 (slot 30)
void GuiIRCListBox::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (textList.size() != 0)
   {
      int topEdge = updateRect.fMin.y - offset.y;
      int bottomEdge = updateRect.fMax.y - offset.y;
      int firstRow = topEdge / cellHeight;
      int lastRow = bottomEdge / cellHeight;
      if (textList.size() <= firstRow)
         firstRow = textList.size() - 1;
      if (textList.size() <= lastRow)
         lastRow = textList.size() - 1;

      Resource<GFXBitmap> hBmp;
      Point2I base = offset;
      Point2I cur = base;
      cur.y += firstRow * cellHeight;

      for (int row = firstRow; row <= lastRow; row ++)
      {
         if (row == selectedRow)
         {
            DWORD color;
            if (root->getFirstResponder() == this)
               color = 0xed;
            else if (active)
               color = 0xee;
            else
               color = 0xf1;
            sfc->drawRect2d(&RectI(Point2I(cur.x + 2, cur.y + 1), Point2I(updateRect.fMax.x - 2, cur.y + cellHeight - 1)), color);
         }

         if (iconTags1[row] != 0)
         {
            Point2I pt(cur.x + 5, cur.y + textVPosDelta + 9);
            sfc->drawBitmap2d(hBmp = SimResource::loadByTag(manager, iconTags1[row], true), &pt);
         }
         if (iconTags2[row] != 0)
         {
            Point2I pt(cur.x + 17, cur.y + textVPosDelta + 9);
            sfc->drawBitmap2d(hBmp = SimResource::loadByTag(manager, iconTags2[row], true), &pt);
         }

         Point2I textPt(iconColumns * 12 + cur.x + 5, cur.y + textVPosDelta + 4);
         GFXFont *font;
         if (row == selectedRow && root->getFirstResponder() == this)
            font = hFontHL;
         else if (! active)
            font = hFontDisabled;
         else
            font = hFont;
         if (bool(hFontHL) && textList[row].text)
            sfc->drawText_p(font, &textPt, textList[row].text);

         cur.y += cellHeight;
         Point2I lineA(cur.x, cur.y - 1);
         Point2I lineB(updateRect.fMax.x - 1, cur.y - 1);
         if (row != selectedRow && lineA.y < updateRect.fMax.y)
            sfc->drawLine2d(&lineA, &lineB, 0xf0);
      }
   }
}

// 0x4c4fd4 (slot 68)
void GuiIRCListBox::onRightMouseDown(const Event &event)
{
   onMouseDown(event);
}

// 0x4c4fe0 (slot 69 of GuiIRCPeopleListBox)
void GuiIRCPeopleListBox::onRightMouseUp(const Event &event)
{
   Point2I pt = globalToLocalCoord(event.ptMouse);
   if (! inHitArea(pt))
      return;

   IRCClient *client = IRCClient::find(manager);
   IRCClient::Person *person = client->getMe();
   IRCClient::Channel *channel = client->findChannel(NULL);
   if (! person || ! channel)
      return;
   IRCClient::PersonInfo *info = channel->findPerson(person->nick);
   if (! info || selectedRow == -1)
      return;

   GuiPopUpMenu *menu = new GuiPopUpMenu;
   manager->addObject(menu);
   menu->onWake();
   menu->setPos(event.ptMouse);

   // KICK is disabled unless we are an operator and the selected entry is not us
   menu->appendMenu(MENU_STRING |
      ((!(info->flags & IRCClient::PERSON_OPERATOR) || !(stricmp(textList[selectedRow].text, person->nick))) ? MENU_DISABLED : 0),
      0x233b2, SimTagDictionary::getString(manager, 0x1fff6));
   menu->appendMenu(MENU_STRING | ((info->flags & IRCClient::PERSON_OPERATOR) ? 0 : MENU_DISABLED),
      0x233b1, SimTagDictionary::getString(manager, 0x1fff7));
   menu->appendMenu(MENU_SEPARATOR);

   bool fIsMe = (stricmp(textList[selectedRow].text, person->nick) == 0);

   menu->appendMenu(MENU_STRING | (fIsMe ? MENU_DISABLED : 0), 0x233ae, SimTagDictionary::getString(manager, 0x2001e));
   menu->appendMenu(MENU_STRING | (fIsMe ? MENU_DISABLED : 0), 0x233af, SimTagDictionary::getString(manager, 0x2001f));
   menu->appendMenu(MENU_STRING | (fIsMe ? MENU_DISABLED : 0), 0x233ad, SimTagDictionary::getString(manager, 0x20020));
   menu->appendMenu(MENU_SEPARATOR);

   menu->appendMenu(MENU_STRING | (rowFlags[selectedRow] & IRCClient::PERSON_AWAY ? MENU_CHECKED : 0) | (fIsMe ? 0 : MENU_DISABLED),
      0x233be, SimTagDictionary::getString(manager, 0x1feba));
   menu->appendMenu(MENU_STRING | (rowFlags[selectedRow] & IRCClient::PERSON_IGNORE ? MENU_CHECKED : 0) | (fIsMe ? MENU_DISABLED : 0),
      0x233ba, SimTagDictionary::getString(manager, 0x1fff3));
   menu->appendMenu(MENU_SEPARATOR);

   menu->appendMenu(MENU_STRING |
      ((rowFlags[selectedRow] & IRCClient::PERSON_OPERATOR) ? MENU_CHECKED : 0) |
      ((info->flags & IRCClient::PERSON_OPERATOR) ? 0 : MENU_DISABLED),
      0x233bf, SimTagDictionary::getString(manager, 0x1fff8));
   menu->appendMenu(MENU_STRING |
      ((!(rowFlags[selectedRow] & IRCClient::PERSON_OPERATOR) &&
        ((rowFlags[selectedRow] & IRCClient::PERSON_SPEAKER) || (!(channel->flags & IRCClient::CHANNEL_MODERATED)))) ? MENU_CHECKED : 0) |
      ((info->flags & IRCClient::PERSON_OPERATOR) ? 0 : MENU_DISABLED),
      0x233c4, SimTagDictionary::getString(manager, 0x1fff9));
   menu->appendMenu(MENU_STRING |
      (((info->flags & IRCClient::PERSON_OPERATOR) && (channel->flags & IRCClient::CHANNEL_MODERATED)) ? 0 : MENU_DISABLED) |
      ((!(rowFlags[selectedRow] & IRCClient::PERSON_OPERATOR) && (!(rowFlags[selectedRow] & IRCClient::PERSON_SPEAKER)) &&
        (channel->flags & IRCClient::CHANNEL_MODERATED)) ? MENU_CHECKED : 0),
      0x233c3, SimTagDictionary::getString(manager, 0x1fffa));

   root->pushDialogControl(menu);
}

// 0x4c53c8 (slot 69 of GuiIRCChannelListBox)
void GuiIRCChannelListBox::onRightMouseUp(const Event &event)
{
   bool fShowOpts;
   Point2I pt = globalToLocalCoord(event.ptMouse);
   if (! inHitArea(pt) || selectedRow == -1)
      return;

   IRCClient::Channel *channel = IRCClient::find(manager)->findChannel(NULL);
   fShowOpts = (channel && channel->members.size() > 0) || (stricmp(textList[selectedRow].text, "status"));

   GuiPopUpMenu *menu = new GuiPopUpMenu;
   manager->addObject(menu);
   menu->onWake();
   menu->setPos(event.ptMouse);

   menu->appendMenu(MENU_STRING | (fShowOpts ? 0 : MENU_DISABLED), 0x233b9, SimTagDictionary::getString(manager, 0x1fffc));
   menu->appendMenu(MENU_SEPARATOR);

   fShowOpts = (channel && channel->members.size() > 0);

   menu->appendMenu(MENU_STRING | (fShowOpts ? 0 : MENU_DISABLED), 0x233bb, SimTagDictionary::getString(manager, 0x20023));
   menu->appendMenu(MENU_STRING | (fShowOpts ? 0 : MENU_DISABLED), 0x233b0, SimTagDictionary::getString(manager, 0x1fffd));

   root->pushDialogControl(menu);
}

};
