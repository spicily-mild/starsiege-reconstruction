// Reconstruction (retail 1.000 0x5319b0-0x531be4): HostDelegate::buildVehicleButtons, cut from the draft hostDelegate.cpp on 2026-12-06 (190th): strict exact there
// (scripts/draft_classes.py class "exact"); the function between the two, buildWeaponButtons 0x531be4, is 69.9% and stays in the draft.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"
#include "guiActiveList.h"


// the {id, name} pair the button builders sort by name
struct NamedEntry
{
   int id;
   const char *name;
};

// 0x530f68: the file-local qsort comparator of the 1999 file (static there; its body is in the draft hostDelegate.cpp and in the parked part
// hostDelegate_x1.cpp). Declared here without a body so that this part holds one function only: the relink resolves it from the fixup site.
// The name is a stand-in (the 1999 name compareNames is a public of another swapped file at 0x4aedb4: with that name the relink bound the
// push at 0x531b21 to it: 24 bytes differed in the 190th relink; neither swap_preflight.py nor target_sweep.py saw it beforehand).
int __cdecl compareNames_530f68(const void *pa, const void *pb);

namespace SimGui
{


// Stand-in (2026-12-05, 178th): retail builds the Point2I temporary before it reloads the array pointer (0x531a04, 0x531a34): the 1999
// header had inline accessors taking Point2I by value (setGap/setCellSize: GUESSED names 0.3; no source names them; sources.py GuiActiveArray).
// They belong in GuiActiveArray (guiActiveList.h) / GuiActiveArray_hd (recruitDelegate_p.h): a header request. With them buildVehicleButtons
// 0x5319b0 and buildItemButtons 0x531df0 are strict SAME-SHAPE (with `defs` declared after the cellSize line).
struct ActiveArrayAcc_hd : SimGui::GuiActiveArray_hd { void setGap(Point2I p) { gap = p; } void setCellSize(Point2I p) { cellSize = p; } };

// 0x5319b0: the vehicle buttons of the host screen (one per selectable vehicle, sorted by name; every listed vehicle starts allowed)
void HostDelegate::buildVehicleButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      int i;
      GuiActiveArray_hd *array = (GuiActiveArray_hd *) canvas->getContentControl()->findControlWithTag(0x22ea6);
      ((GuiActiveArray *) array)->setNumCols(1);   // 0x4f639c: the stand-in GuiActiveArray_hd::setMode of recruitDelegate_p.h is GuiActiveArray::setNumCols (guiActiveList.h, in the relink as guiActiveList_p1.cpp); the cast makes no code
      ((ActiveArrayAcc_hd *) array)->setGap(Point2I(5, 5));
      ((ActiveArrayAcc_hd *) array)->setCellSize(Point2I(0x13c, 0x14));
      VectorPtr<VehDef_rd *> &defs = vehicleDefs;
      Vector<NamedEntry> entries(5);
      for (i = 0; i < defs.size(); i++)
      {
         if (defs[i]->kind != 2 && defs[i]->selectable && !defs[i]->noSelect)
         {
            NamedEntry e;
            e.id = defs[i]->id;
            e.name = SimTagDictionary::getString(manager, defs[i]->nameTag);
            entries.push_back(e);
            defs[i]->allowed = true;
         }
      }
      m_qsort(entries.address(), entries.size(), sizeof(NamedEntry), compareNames_530f68);
      for (i = 0; i < entries.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(entries[i].name);
         b->value = entries[i].id;
         b->message = 0x22ea6;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
   }
}

} // namespace SimGui
