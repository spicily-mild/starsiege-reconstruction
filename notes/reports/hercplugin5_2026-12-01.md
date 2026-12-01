# hercplugin5 report, 2026-12-01 (nothing written)

Limits 0x4a8fb4-0x4a95e4. Evidence (blockmap.py, retdis.py, brief):
- 0x4a8fb4, 0x4a905c, 0x4a9160 (168/260/664 B) are NOT code: retdis shows type-descriptor
  records (strings "SimTreeView", "MissionEditor::SelectionSet", "GWEditBox" etc.). They are
  the end-hint blocks of the brief (0x4a9160: SimTreeView, SelectionSet; 0x4a93f8: GWEditBox,
  FileInfo, RenderImage, VectorPtr<MissionMenu*>). Data of other classes, no HercPlugin link.
- Code in range is only three virtual deleting-dtor shapes of other classes:
  0x4a93f8 MissionEditor::RenderImage::~RenderImage (28 B, only `delete` call 0x448508),
  0x4a9414 GWEditBox::~GWEditBox (40 B, ~GWWindow + delete),
  0x4a943c MissionEditor::SelectionSet::~SelectionSet (424 B, vtable slot 7; 3x ResourceManager::unlock
  at +0x250/+0x24c/+0x248, member dtors at +0x238 (array, 2), +0x120, +0x88, ~SimSet, delete).
  (0x4a9524 "MORE STARTS" is again a type-descriptor block, data.)
- None of the three is in tools/swaps.txt. They are not HercPlugin's: no HercPlugin vtable user,
  string or callee. They belong with the MissionEditor (SelectionSet/RenderImage, recon/simobjects
  MissionSelect.cpp, Tribes MissionEditor.h) and GWEditBox (recon/window/code/gwEditBox.cpp) files
  whose class headers define the dtors; each is a compiler-emitted dtor of a class whose 1999 file
  is elsewhere (type descriptors here = those classes' RTTI emitted in the GWTreeView/SimTreeView file group).
- HercPlugin file bounds are decided by the other agents; nothing in 0x4a8fb4-0x4a95e4 belongs.

Written 0, exact 0. Suggested owners: a MissionEditor/SelectionSet class run (dtor 0x4a943c needs
the SelectionSet layout: size 608, members at 0x88,0x120,0x238,0x248-0x250), GWEditBox/RenderImage twins.
No tool calls beyond ~9. Lab proposals: none.

```records
not_run
  range: 0x4a8fb4-0x4a95e4
  name: HercPlugin tail
  why: type-descriptor data of SimTreeView/SelectionSet/GWEditBox plus three dtors of MissionEditor and GWEditBox classes; no HercPlugin content
```
