// Reconstruction (retail 1.000), Starsiege-only guess name: SimGui::GuiIRCView, the IRC chat window's message view
// (retail 0x4c4034-0x4c4a30). Back-port of Tribes tribes/program/code/FearGuiIRCView.cpp (class FearGui::FGIRCView): the retail 1.000
// file is the same class in an earlier, slimmer form (layout and the list of what retail lacks: guiIRCView.h). Names are the Tribes
// names (they agree with the retail strings and call shapes); the Starsiege name of the helper at 0x4c4624 is a GUESS (0.3).
// Bounds (evidence): 0x4c4034 is the constructor (it calls ActiveCtrl::ActiveCtrl): the file start; the Vector template triple,
// the ten 8-byte thunks and 0x4c3e40-0x4c4034 before it end the GuiIRCTextEdit file. The file ends with the type descriptor data
// (0x4c498c, "SimGui::GuiIRCView"), the nine 8-byte Responder thunks 0x4c49e8-0x4c4a28 and the constructor of GuiIRCListBox at 0x4c4a30
// (vtable 0x6cebe8), which starts the GuiIRCListBox file (guiIRCListBox.cpp), not this one.
// Retail 1.000 differences from Tribes (each one a `// retail 1.000:` note below): no "$ConnectedToServer" test,
// no onPreRender / ghosting / last-read pointer, the console commands name `simCanvas` (Tribes: MainWindow) and use other
// join-server scripts, addMessage has no scroll-to-bottom and resizes once at the end, the fonts come from a table (0x6ce864).
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "guiIRCView.h"
#include "simTagDictionary.h"

namespace SimGui
{

#define IDFNT_IRC_FIRST   0x251cc    // the font-set id addMessage passes to setFontSet (the first tag of the first row of the table)
#define IDCUR_HAND        0x224d6    // retail's cursor tag for a clickable message (Tribes: IDBMP_CURSOR_HAND)

// retail 0x6ce864: four rows of seven font tags (each row one font set: tags 0x251cc.., 0x251e0.., 0x24a47.., 0x24a46..).
// Rows 1-3 are never selected by retail 1.000 code (GUESS: the sets of the other IRC views). Row 0 is Tribes' list of the seven
// setFont calls in addMessage / onWake (IDFNT_9_STANDARD, "sf_yellow200_9b.pft", ... as numeric tags in 1.000).
static const Int32 fontSets[4][7] =
{
   { 0x251cc, 0x251cb, 0x251ca, 0x251cd, 0x251ce, 0x251cf, 0x251d1 },
   { 0x251e0, 0x251df, 0x251de, 0x251e1, 0x251e2, 0x251e3, 0x251e4 },
   { 0x24a47, 0x24a4f, 0x24a51, 0x24a49, 0x24a4b, 0x24a53, 0x24a45 },
   { 0x24a46, 0x24a4e, 0x24a50, 0x24a48, 0x24a4a, 0x24a52, 0x24a44 }
};

// 0x4c4034
GuiIRCView::GuiIRCView()
: fEnabled(true), iMouseTag(0)
{
   active = true;
}

// 0x4c4078 (slot 7)
GuiIRCView::~GuiIRCView()
{
}

// 0x4c40ac (slot 40)
Int32 GuiIRCView::getMouseCursorTag()
{
   // retail 1.000: no "$ConnectedToServer" test
   return (iMouseTag);
}

// 0x4c40b4 (slot 53)
void GuiIRCView::onMouseMove(const Event &event)
{
   Point2I loc_extent;
   Point2I loc_offset = getPosition();
   Point2I mouse = globalToLocalCoord(event.ptMouse);

   if (inHitArea(mouse))
   {
      iMouseTag    = 0;
      loc_offset.y = 0;

      for (const Message *current = messages.getHead();
           current; current = current->next)
      {
         loc_extent    = current->msg->getExtent();
         loc_extent.y -= 2;

         if (mouse.x >= loc_offset.x && mouse.y >= loc_offset.y &&
             mouse.x <= loc_offset.x + loc_extent.x && mouse.y <= loc_offset.y + loc_extent.y)
         {
            current->msg->setStateOver(true);

            if (current->msg->isClickable())
            {
               iMouseTag = IDCUR_HAND;
            }
            setHelpText(current->msg->getHelpText(0.0f));
         }
         else
         {
            current->msg->setStateOver(false);
         }

         loc_offset.y += loc_extent.y;
      }
   }
}

// 0x4c41b4 (slot 54)
void GuiIRCView::onMouseDown(const Event &event)
{
   Point2I loc_extent;
   Point2I loc_offset = getPosition();
   Point2I mouse = globalToLocalCoord(event.ptMouse);
   loc_offset.y = 0;

   // retail 1.000: no "$ConnectedToServer" test
   if (inHitArea(mouse))
   {
      for (const Message *current = messages.getHead();
           current; current = current->next)
      {
         loc_extent    = current->msg->getExtent();
         loc_extent.y -= 2;

         // Can only MouseDown on one format ctrl
         if (mouse.x >= loc_offset.x && mouse.y >= loc_offset.y &&
             mouse.x <= loc_offset.x + loc_extent.x && mouse.y <= loc_offset.y + loc_extent.y)
         {
            current->msg->onMouseDown(event);
            break;
         }

         loc_offset.y += loc_extent.y;
      }
   }
}

// 0x4c4274 (slot 57)
void GuiIRCView::onMouseLeave(const Event &)
{
   for (const Message *current = messages.getHead();
        current; current = current->next)
   {
      current->msg->setStateOver(false);
   }
}

// 0x4c4294 (6 B; not in the vtable; retail 1.000 has it after all: the Tribes order)
void GuiIRCView::enable(bool fEnable)
{
   fEnabled = fEnable;
}

// 0x4c429c
void GuiIRCView::parseEmbeddedCmds(GuiIRCActiveTextFormat *msg, const char *lpszMsg)
{
   int   iDots;
   char  szBuf[512];
   bool  fPasswordRequired;
   bool  fPasswordRequired2;
   char *lpszStart, *lpszEnd, *lpszTok, *lpszTmp, *lpszPort;
   char *lpszDup = strupr(strnew(lpszMsg));

   // retail 1.000: no connectedToServer test, and the scripts name simCanvas

   // Hypertext embedded commands
   if ((lpszStart = strstr(lpszDup, lpszTok = "HTTP://")) != NULL ||
       (lpszStart = strstr(lpszDup, lpszTok = "WWW."))    != NULL)
   {
      lpszEnd = lpszStart;

      while (*lpszEnd != ' ' && *lpszEnd != '\t' && *lpszEnd != '\0')
      {
         lpszEnd ++;
      }

      // Make sure there's more than the prefix on the line
      if ((lpszStart + strlen(lpszTok)) != lpszEnd)
      {
         // Get original format of string
         strcpy(lpszDup, lpszMsg);

         // Truncate at end of hypertext
         *lpszEnd = '\0';

         //if there is no "http://" prior to "www." insert it...
         if (strnicmp(lpszStart, "http://", 7))
         {
            sprintf(szBuf, "HTMLOpenAndGoWin(simCanvas, \"http://%s\");", lpszStart);
            msg->setClickAction(szBuf);
            sprintf(szBuf, "Click to go to http://%s", lpszStart);
         }
         else
         {
            sprintf(szBuf, "HTMLOpenAndGoWin(simCanvas, \"%s\");", lpszStart);
            msg->setClickAction(szBuf);
            sprintf(szBuf, "Click to go to %s", lpszStart);
         }
         msg->setHelpText(szBuf);
      }
   }

   // Join-server embedded commands
   else if ((lpszStart = strstr(lpszDup, lpszTok = "[IP:")) != NULL)
   {
      // Skip label
      lpszStart += strlen(lpszTok);
      lpszEnd    = lpszStart;

      // Seek end delimiter
      while (*lpszEnd != ']' && *lpszEnd != '\0' && *lpszEnd != ' ' && *lpszEnd != '\t')
      {
         lpszEnd ++;
      }

      // Make sure there's more than the delimiters, and that the delimiters
      // are correct
      if (lpszStart != lpszEnd && *lpszEnd == ']')
      {
         // First validate the IP address
         for (iDots = 0, lpszTok = lpszStart; lpszTok < lpszEnd; lpszTok ++, iDots ++)
         {
            lpszTmp = lpszTok;

            // Find the next dot
            if ((lpszTok = strchr(lpszTok, '.')) != NULL)
            {
               *lpszTok = '\0';

               // Check to be sure that this is a valid sub-IP
               if (atoi(lpszTmp) || *lpszTmp == '0')
               {
                  continue;
               }

               // If this was an invalid sub-IP, whole IP is invalid
               iDots = 0;
            }
            break;
         }

         // If we have three dots, IP is valid, now check port
         if (iDots == 3)
         {
            // Get rid of interim NULs
            strcpy(lpszDup, lpszMsg);

            // Terminate string at token and find port delimiter
            *lpszEnd = '\0';

            // See if a port was specified
            if ((lpszPort = strchr(lpszStart, ':')) != NULL)
            {
               *(lpszPort ++) = '\0';

               // Check for 'password may be required' boolean
               if ((lpszTok = strchr(lpszPort, ':')) != NULL)
               {
                  *(lpszTok ++) = '\0';

                  // Make sure port is valid
                  if (atoi(lpszPort))
                  {
                     fPasswordRequired = (*lpszTok == '1');

                     // Make sure this isn't the end of the string ...
                     if (*lpszTok != '\0')
                     {
                        // And check for the second boolean
                        if (*(++ lpszTok) != '\0')
                        {
                           fPasswordRequired2 = (*lpszTok == '1');

                           sprintf(szBuf, "Click to join server %s", lpszStart);
                           msg->setHelpText(szBuf);

                           if (fPasswordRequired2)
                           {
                              sprintf(szBuf,
                                 "$Client::ConnectTo = \"IP:%s:%s\";$Dlg::Password = \"%s\";GuiPushDialog(simCanvas, \"password.dlg\");",
                                 lpszStart, lpszPort,
                                 SimTagDictionary::getString(manager, 0x1fd5d));
                           }
                           else if (fPasswordRequired)
                           {
                              sprintf(szBuf,
                                 "$Client::ConnectTo = \"IP:%s:%s\";$Dlg::Password = \"%s\";GuiPushDialog(simCanvas, \"password.dlg\");",
                                 lpszStart, lpszPort,
                                 SimTagDictionary::getString(manager, 0x1fd5e));
                           }
                           else
                           {
                              sprintf(szBuf,
                                 "$Dlg::Password = \"\";joinServer(\"IP:%s:%s\", \"\", \"irc.gui\");",
                                 lpszStart, lpszPort);
                           }
                           msg->setClickAction(szBuf);
                        }
                     }
                  }
               }
            }
         }
      }
   }

   delete [] lpszDup;
}

// 0x4c4624 (non-virtual, called from addMessage and, under this name, from the swapped HUD chat files simGuiHudChat*.cpp: a free
// function, eax = the format control, edx = the font-set id). Name GUESS (0.3), taken from those files.
void setFontSet(TextFormat *msg, Int32 fontSet)
{
   for (int row = 0; row < 4; row ++)
   {
      if (fontSets[row][0] == fontSet)
      {
         for (int i = 0; i < 7; i ++)
         {
            msg->setFont(i, fontSets[row][i]);
         }
         return;
      }
   }
}

// 0x4c4668
void GuiIRCView::addMessage(const char *lpszMsg)
{
   Point2I newExtent = extent;

   Message *message = new Message;

   message->msg = new GuiIRCActiveTextFormat;

   // Check for "active" text
   parseEmbeddedCmds(message->msg, lpszMsg);

   // Set the fonts
   setFontSet(message->msg, IDFNT_IRC_FIRST);

   // Format the string and size the control
   message->msg->formatControlString(lpszMsg, newExtent.x - 15);
   message->msg->resize(Point2I(0, 0), Point2I(newExtent.x, message->msg->getHeight()));

   // Add it to the vector and get our new needed size
   messages.push(message);

   // Step ahead
   newExtent.y += message->msg->getHeight() - 2;

   // If this fills up our buffer, pop the front and resize
   // the control
   while (messages.size() > objIRCClient->getHistorySize())
   {
      newExtent.y -= messages.getHead()->msg->getHeight() - 2;

      messages.pop();
   }

   // retail 1.000: no scroll-to-bottom; one resize with the new extent
   resize(getPosition(), newExtent);
}

// 0x4c47d8
void GuiIRCView::clear()
{
   // Delete everything
   while (messages.size())
   {
      messages.pop();
   }

   // Resize the control
   resize(getPosition(), Point2I(extent.x, 5));
}

// 0x4c484c (slot 44)
void GuiIRCView::onWake()
{
   // retail 1.000: no assert, no last-read pointer, no ghost fonts
   objIRCClient = IRCClient::find(manager);

   resize(getPosition(), Point2I(extent.x, 5));
}

// 0x4c4890 (slot 14)
void GuiIRCView::onRemove()
{
   clear();
   Parent::onRemove();
}

// 0x4c48a4 (slot 30)
void GuiIRCView::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   int            iHeight;
   const Message *current;

   Parent::onRender(sfc, offset, updateRect);

   offset.x += 2;

   // Skip the messages we can't see
   for (current = messages.getHead(); current; current = current->next)
   {
      iHeight = current->msg->getHeight() - 2;

      // If any part of it is visible, we need to draw it
      if (offset.y >= (updateRect.fMin.y - iHeight))
      {
         break;
      }
      offset.y += iHeight;
   }

   // Render those we can see
   for (; current && offset.y < updateRect.fMax.y; current = current->next)
   {
      current->msg->onRender(sfc, offset, updateRect);
      offset.y += current->msg->getHeight() - 2;
   }
}


// 0x4c4948 (GuiIRCView::Message constructor, called out of line by addMessage)
GuiIRCView::Message::Message()
: next(NULL), msg(NULL)
{
}

// 0x4c4954 (GuiIRCView::Message destructor, called out of line by FIFO::pop)
GuiIRCView::Message::~Message()
{
   if (msg)
   {
      delete msg;
      msg = NULL;
   }
}

};
