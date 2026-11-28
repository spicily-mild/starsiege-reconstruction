// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, part 3 of debriefDelegate.cpp: retail 0x542e3c-0x543478: onAdd and the five control helpers; data 0x6e6519-0x6e6573.
// Cut out of the whole-file draft debriefDelegate.cpp (bounds evidence, layout and names there and in debriefDelegate_p.h). The constructor 0x5424e4
// (it emits the vtable and the thunk 0x546e24, C30), onRemove 0x5425b8 (stop rule: register choice only), the other agent's 0x542738 / 0x543478 and the
// tail helper set 0x546e2c-0x546f20 stay out.
#include "debriefDelegate_p.h"

namespace SimGui
{

static inline Sfx::Manager *findSfx(SimManager *m) { return (Sfx::Manager *) m->findObject(0x15); }   // GUESS: an inline helper (as chatScheduler.cpp)
static inline BriefInfoView *briefView() { return (BriefInfoView *) gMissionBriefInfo; }

// 0x542e3c (slot 13)
bool DebriefDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   int i;
   Console->evaluate("cdAudioFadeStop();", false, 0, 0);
   canvas = (Canvas *) manager->findObject("simCanvas");
   missionBriefReload();
   completed = stricmp(Console->evaluate("missionObjStatus();", true, 0, 0), "ALL_COMPLETED") == 0;
   for (i = 0; i < primaryObjectives.size(); i++)
   {
      const char *status = primaryObjectives[i]->status;
      if (stricmp(status, SimTagDictionary::getString(0x1fe30)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe32)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe33)) != 0)
         primaryObjectives[i]->status = SimTagDictionary::getString(0x1fff0);
   }
   for (i = 0; i < secondaryObjectives.size(); i++)
   {
      const char *status = secondaryObjectives[i]->status;
      if (stricmp(status, SimTagDictionary::getString(0x1fe30)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe32)) != 0 &&
          stricmp(status, SimTagDictionary::getString(0x1fe33)) != 0)
         secondaryObjectives[i]->status = SimTagDictionary::getString(0x1fff0);
   }
   if (!completed)
   {
      startShellMusic();
      return true;
   }
   if (!briefView()->allowSalvage)
   {
      gSaveGame.inventory = gSaveGame2.inventory;
      for (i = 0; i < 10; i++)
         gSaveGame.campaign->inventory[i] = gSaveGame2.campaign->inventory[i];
   }
   if (gMissionBriefInfo->successWavFile != 0 && !briefView()->debriefed)
   {
      Console->evaluate("cdAudioFadeStop();", false, 0, 0);
      Sfx::Manager *sfx = findSfx(manager);
      sound = sfx->play(gMissionBriefInfo->successWavFile, 1.0f, sfx->findProfile(0x6ddd1));
   }
   else
      startShellMusic();
   buildScreen();
   if (!briefView()->debriefed)
   {
      for (i = 0; i < 4; i++)
         if (gSaveGame.current[i] != 0)
         {
            gSaveGame.current[i]->combatDrops++;
            gSaveGame.current[i]->updateSkills();
         }
   }
   briefView()->debriefed = true;
   return true;
}

// 0x5430ac: a text-wrap control (GuiTextWrap) with the given font, text and rectangle, added to parent; its height is then set from its lines
void DebriefDelegate::addTextWrap(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext)
{
   GuiTextWrap *w = new GuiTextWrap;
   manager->addObject(w);
   w->setFont(fontTag);
   w->setFontDisabled(fontTag);
   w->resize(pos, ext);
   w->setText(text != 0 && *text != '\0' ? text : " ");
   w->setVisible(true);
   w->active = false;
   parent->addObject(w);
   ext.y = w->getMinYExtent() + 5;
   w->resize(pos, ext);
   ext.y -= 5;
}

// 0x5431d4: a SimpleText with the three fonts, text, rectangle and alignment (+0x2dc, the last dword of the 736 B)
void DebriefDelegate::addSimpleText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext, SimpleText::AlignmentType align)
{
   SimpleText *t = new SimpleText;
   manager->addObject(t);
   t->setFont(fontTag);
   t->setFontHL(fontTag);
   t->setFontDisabled(fontTag);
   t->setText(text != 0 && *text != '\0' ? text : " ");
   t->setVisible(true);
   t->resize(pos, ext);
   t->alignment = align;
   parent->addObject(t);
}

// 0x543288: an opaque panel (fill colour 0xf1)
void DebriefDelegate::addPanel(const Point2I &pos, const Point2I &ext, Control *parent)
{
   Control *c = new Control;
   c->mbOpaque = true;
   c->fillColor = 0xf1;
   c->resize(pos, ext);
   c->setVisible(true);
   manager->addObject(c);
   parent->addObject(c);
}

// 0x5432f4: a GuiTextFormat with two fonts and formatted text; its height is then set from the first font line
void DebriefDelegate::addTextFormat(long fontTag, const char *text, Control *parent, const Point2I &pos, Point2I &ext)
{
   GuiTextFormat *f = new GuiTextFormat;
   manager->addObject(f);
   f->setFont(0, fontTag);
   f->setFont(1, fontTag);
   f->resize(pos, ext);
   f->formatControlString(text != 0 && *text != '\0' ? text : " ", ext.x, false, true);
   f->setVisible(true);
   parent->addObject(f);
   ext.y = f->getHeight() + 2;
   f->resize(pos, ext);
}

// 0x5433d0: a BulletSimpleText with the three fonts and text
void DebriefDelegate::addBulletText(long fontTag, const char *text, Control *parent, const Point2I &pos, const Point2I &ext)
{
   BulletSimpleText *t = new BulletSimpleText;
   manager->addObject(t);
   t->setFont(fontTag);
   t->setFontHL(fontTag);
   t->setFontDisabled(fontTag);
   t->setText(text != 0 && *text != '\0' ? text : " ");
   t->setVisible(true);
   t->resize(pos, ext);
   parent->addObject(t);
}


};
