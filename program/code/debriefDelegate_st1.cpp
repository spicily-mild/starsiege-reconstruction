// Reconstruction (retail 1.000), Starsiege-only: SimGui::DebriefDelegate, part st1 of debriefDelegate.cpp (second-tier integration, st_int 2026-12-03):
// the five-function control helper set 0x5430ac-0x543478 (addTextWrap, addSimpleText, addPanel, addTextFormat, addBulletText); the literal is " ".
// Cut out of the whole-file draft debriefDelegate.cpp (bounds evidence, layout and names there and in debriefDelegate_p.h; all names GUESSES).
#include "debriefDelegate_p.h"

namespace SimGui
{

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
