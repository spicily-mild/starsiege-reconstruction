// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPilotSummaryCtrl (functions of retail 0x4d9c78-0x4da594).
// Layout and names: guiPilotSummary_w15_p.h (names GUESSES 0.3).
// Bounds (evidence, run pilotsumw15 2026-12-05): the file starts at the constructor 0x4d9c78 (the only user of vtable 0x6d614c); the header helper set before it,
// 0x4d9b84-0x4d9c78, is helperSet_4d9b84.cpp (swapped). After showPilot (0x4d9cd0-0x4da594) comes the header helper set 0x4da594-0x4da688 (helperSet_4da594.cpp).
// Data: the header literals ".dtb"/".dtf"/".sae" (C38), the type descriptor pointer and vtable 0x6d614c, Responder vtable 0x6d6220.
#include "grdBlock.h"          // for their literals only: retail _DATA has ".dtb", ".dtf", ".sae" before the first literal (C38)
#include "grdFile.h"
#include "simAction.h"
#include "guiPilotSummary_w15_p.h"

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8

namespace SimGui
{

// 0x4d9c78
GuiPilotSummaryCtrl::GuiPilotSummaryCtrl()
{
   shown = 0;
}

// 0x4d9c9c (slot 7, the deleting destructor)
GuiPilotSummaryCtrl::~GuiPilotSummaryCtrl()
{
}

// 0x4d9cd0 (GUESS 0.3): fill the panel with the data of the pilot of that name
void GuiPilotSummaryCtrl::showPilot(const char *name)
{
   StringTableEntry n = stringTable.insert(name);
   if (n == shown)
      return;
   shown = n;
   Pilot *pilot = 0;
   const char *none = SimTagDictionary::getString(manager, 0x1fdba);
   if (name == 0)
      return;
   for (Pilot **p = gSaveGame.pilotsA.begin(); p < gSaveGame.pilotsA.end(); p++)
   {
      if (stricmp((*p)->name, name) == 0)
      {
         pilot = *p;
         break;
      }
   }
   if (pilot == 0)
      return;
   bool cyb = stricmp(pilot->race, SimTagDictionary::getString(manager, 0x1fe2f)) != 0;   // GUESS: the name "cyb" is a placeholder for "not the default race"
   GuiHeadAnimate *head = (GuiHeadAnimate *)root->getContentControl()->findControlWithTag(0x2337b);
   head->open(pilot->headMedia);
   head->setForceEnd(true);
   SimpleText *t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2337c);
   t->setText(pilot->name ? pilot->name : none);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2337a);
   if (cyb)
   {
      t->setVisible(true);
      t->setText(pilot->callsign ? pilot->callsign : none);
   }
   else
      t->setVisible(false);
   SimpleText *rank = (SimpleText *)root->getContentControl()->findControlWithTag(0x2337d);
   if (root->getContentControl()->getTag() == 0x186b6)
      rank->position.x = cyb ? 0x92 : 0x73;
   Point2I *re = &rank->extent;
   re->x = 300;
   re->y = 0x10;
   rank->resize(rank->position, *re);
   rank->setText(pilot->printRank() ? pilot->printRank() : none);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2337e);
   t->setText(pilot->printSkillLevel() ? pilot->printSkillLevel() : none);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2337f);
   t->setText(pilot->printAccuracyLevel() ? pilot->printAccuracyLevel() : none);
   char buf[52];
   sprintf(buf, "%d", pilot->combatDrops);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23381);
   t->setText(buf);
   sprintf(buf, "%d", pilot->kills);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23380);
   t->setText(buf);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23371);
   const char *lbl;
   if (cyb)
      lbl = SimTagDictionary::getString(manager, 0x1ffe1);
   else
      lbl = SimTagDictionary::getString(manager, 0x1ffe0);
   t->setText(lbl);
   int y = t->position.y + t->extent.y - 8;
   TextWrap *bio = (TextWrap *)root->getContentControl()->findControlWithTag(0x23372);
   bio->setText(pilot->birthDate ? pilot->birthDate : none);
   int bw = bio->extent.x;
   int bnh = bio->getMinYExtent() + 5;
   Point2I bext(bw, bnh);
   Point2I bext2 = bext;
   Point2I bnew(bio->position.x, y);
   Point2I bpos = bnew;
   bio->resize(bpos, bext2);
   int bh = bio->getMinYExtent();
   int by = bio->position.y;
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2336d);
   t->setVisible(false);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23377);
   t->setVisible(false);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2336c);
   t->resize(Point2I(t->position.x, bh + by + 5), t->extent);
   y = t->position.y;
   int eh = t->extent.y;
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23382);
   t->setText(pilot->personality ? pilot->personality : none);
   Point2I p2(t->position.x, y + eh - 3);
   t->resize(p2, t->extent);
   y = t->position.y + t->extent.y + 1;
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23375);
   t->setVisible(!cyb);
   if (!cyb)
   {
      t->setText(SimTagDictionary::getString(manager, 0x1ffe3));
      Point2I p3(t->position.x, y);
      t->resize(p3, t->extent);
      y = t->position.y + t->extent.y - 3;
   }
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23376);
   t->setVisible(!cyb);
   if (!cyb)
   {
      t->setText(pilot->affiliation ? pilot->affiliation : none);
      Point2I p4(t->position.x, y);
      t->resize(p4, t->extent);
      y = t->position.y + t->extent.y + 3;
   }
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x2336f);
   t->setVisible(false);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23370);
   t->setVisible(false);
   t = (SimpleText *)root->getContentControl()->findControlWithTag(0x23378);
   Point2I p5(t->position.x, y);
   t->resize(p5, t->extent);
   y = t->position.y + t->extent.y - 5;
   TextFormat *tf = (TextFormat *)root->getContentControl()->findControlWithTag(0x23383);
   tf->formatControlString(pilot->bioRichText ? pilot->bioRichText : none, tf->extent.x, true, false);
   int w = tf->extent.x;
   Point2I tfext(w, tf->getHeight());
   Point2I p6(tf->position.x, y);
   tf->resize(p6, tfext);
   Point2I mine(extent.x, tf->position.y + tf->extent.y);
   resize(position, mine);
   tf->setUpdate();
   ScrollCtrl *sc = (ScrollCtrl *)root->getContentControl()->findControlWithTag(0x2336e);
   sc->scrollTo(0, 0);
}

};
