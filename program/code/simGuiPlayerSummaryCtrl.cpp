// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiPlayerSummaryCtrl (functions of retail 0x4da688-0x4da808).
// Layout and names: guiPlayerSummaryCtrl_p.h (names GUESSES 0.3). Run plsummary 2026-12-03.
// Bounds (evidence): the file starts at the constructor 0x4da688 (the only user of vtable 0x6d6288); before it helperSet_4da594.cpp
// (0x4da594-0x4da688). After onWake 0x4da6d8 comes the header helper set 0x4da808-0x4da8fc (helperSet_4da808.cpp), then GuiVehicleSummaryCtrl.
// Data: literals "%d" "%d" 0x6d6273-0x6d627b (end on the dword 0x6d627c), type descriptor pointer and vtable 0x6d6288. A tail part: the header default-argument literals are not needed (O3b).
#include "guiPlayerSummaryCtrl_p.h"

namespace SimGui
{

// 0x4da688
GuiPlayerSummaryCtrl::GuiPlayerSummaryCtrl()
{
}

// 0x4da6a4 (slot 7, the deleting destructor)
GuiPlayerSummaryCtrl::~GuiPlayerSummaryCtrl()
{
}

// 0x4da6d8 (slot 44): fills the panel from the current pilot (tags 0x23411 head bitmap, 0x23412 name, 0x23413 rank, 0x23414 drops, 0x23415 kills)
void GuiPlayerSummaryCtrl::onWake()
{
   BitmapCtrl *head = (BitmapCtrl *)findControlWithTag(0x23411);
   SimpleText *name = (SimpleText *)findControlWithTag(0x23412);
   SimpleText *rank = (SimpleText *)findControlWithTag(0x23413);
   SimpleText *drops = (SimpleText *)findControlWithTag(0x23414);
   SimpleText *kills = (SimpleText *)findControlWithTag(0x23415);
   char buf[52];
   Pilot *p = &gSaveGame.pilot;
   head->setBitmap(p->headMedia);
   name->setText(p->name);
   bool notCybrid = stricmp(gSaveGame.pilot.race, SimTagDictionary::getString(0x1fe2f)) != 0;
   rank->position.x = notCybrid ? 0x92 : 0x78;
   Point2I &ext = rank->extent;
   ext.x = 300;
   ext.y = 0x10;
   rank->resize(rank->position, rank->extent);
   rank->setText(p->printRank());
   sprintf(buf, "%d", p->combatDrops);
   drops->setText(buf);
   sprintf(buf, "%d", p->kills);
   kills->setText(buf);
}

};
