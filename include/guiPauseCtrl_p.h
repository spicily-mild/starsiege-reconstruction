// Reconstruction (retail 1.000), Starsiege-only: private header of simGuiPauseCtrl*.cpp (run `pausectrl`, 2026-12-05; nothing else includes it).
// SimGui::GuiPauseCtrl: RTTI 0x4c9f4c, 432 B = 0x1b0, base Control at 0, vtable 0x6d5a1c (51 slots) overrides 14 onRemove, 43 onPreRender,
// 44 onWake; no declared constructor (TaggedClass<GuiPauseCtrl>::create 0x4cfc30 calls Control's ctor and writes both vptrs inline).
// Only member the three functions touch: +0x1ac (a state int: 0 = not yet paused; onPreRender sets it to 1, onWake clears it).
// guiPersTags_p.h declares the class with an opaque body; this header gives +0x1ac a name (member name a GUESS 0.3).
// Sources (sources.py GuiPauseCtrl, 2026-12-05): no Tribes / fork / June 1999 relative.
#ifndef _GUIPAUSECTRL_P_H_
#define _GUIPAUSECTRL_P_H_

#include "simGuiCtrl.h"

namespace SimGui
{
class GuiPauseCtrl : public Control
{
public:
   int paused;                          // +0x1ac (GUESS 0.3)
   virtual void onRemove();             // slot 14, 0x506e58
   virtual void onPreRender();          // slot 43, 0x506eb8
   virtual void onWake();               // slot 44, 0x506e34
};
}

#endif
