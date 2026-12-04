# palettectrl2 (SimGui::PaletteCtrl 0x4d5204-0x4d5324), 2026-12-04 -- not a file of its own; nothing written

Bounds: 0x4d3ef4-0x4d54fc is the communal tail of the unstarted game-GUI persist-tag file (tables/not_class_runs.csv row 0x4cad64-0x4ce4ac,
file guess 0.3, tail "0x4ce4ac-0x4d51bc TaggedClass<X>, then 4 more destructors to 0x4d54fc"). Evidence:
- 0x4d3ef4: Persistent::TaggedClass<GuiButton> slot 2 (calls Base::initPersistFields, 8 B); 0x4d3efc-0x4d51bc: ~120 identical 40 B
  `~TaggedClass<X>` (calls ~AbstractTaggedClass, deletes if flag&1).
- 0x4d51bc ScrollCtrl dtor (72 B), 0x4d5204 PaletteCtrl dtor (152 B, unlock hPal +0x1ac, ~Control), 0x4d529c TextWrap dtor (136 B, brief mislabels
  it; ghidra: unlocks +0x1cc/+0x1c8, two member dtors +0x1dc/+0x1ec), 0x4d5324 ArrayCtrl dtor (472 B listed, really ~52 B + more).
- All are implicit/inline virtual dtors and TaggedClass instances emitted as communals by the TU that owns those vtables (BORLAND_QUIRKS C84, C49):
  they exist only together with that TU's vtables/type descriptors (.data 0x6d3ff8 on). PaletteCtrl's own file is swapped (simGuiPaletteCtrl.cpp 5c0734).
  A part of this range alone has no function to anchor vtables or data: not writable without the whole persist-tag file.

Written: 0. Functions: 0x4d5204 PaletteCtrl::~PaletteCtrl (implicit, guess 0.9), 0x4d529c TextWrap dtor: both NOT WRITTEN (communal tail).
No files written, no records beyond not_run. Lab proposals: none.

```records
not_run
  range: 0x4d3ef4-0x4d54fc
  name: SimGui::PaletteCtrl
  why: communal tail (TaggedClass dtors and implicit class dtors) of the unstarted game-GUI persist-tag file 0x4cad64-0x4d54fc; no function anchors the vtables, no file of its own
```
