// Reconstruction NOTE (no code; retail 1.000 0x47ae00-0x47afb4, 436 B). Findings of agent aitails, 2026-12-03. NOT a swappable part:
// these are the communal destructors/inline virtuals of the classes whose type descriptors end Vehicle file A (0x47a19c-0x47ad84), laid out
// after the descriptors, like the Arrived/TimedOut event block at 0x42d904 (aiManeuver_p51.cpp). Owners (from the data words that point at them):
//   0x47ae00 28 B  SimGui::Event (48 B, SimEvent-derived; descriptor 0x47aa5c, vtable 0x6f5e0c slot 9 = 0x6f5e30): the IMPLICIT destructor
//                  (push ebx/esi form; an explicit ~X(){} gives a different 23-B form, measured).
//   0x47ae1c 84 B  SimGui::Cursor (28 B, descriptor 0x47a9a8, pointer at 0x47a9d0): two Resource<> members, unlocked +8 then +4.
//   0x47af20 88 B  SimMarker::~SimMarker (vtable 0x6c642c, hShape +0x138, collisionImage +0x140, Tribes simMarker.h inline dtor; descriptor 0x47a8b4).
//   0x47af78  8 B  `return 1000000` = an inline virtual of SimMarker's vtable (slot 45, 0x6c64e0) (GUESS 0.2).
//   0x47af80 52 B  Resource<GFXBitmapArray>::~Resource (descriptor 0x47ae74, pointer at 0x47ae9c).
// Data 0x47ae74-0x47ae9f (Resource<GFXBitmapArray> descriptor) and 0x47aecc-0x47af1f (GWCanvas descriptor) lie between them.
// Why no part: a stack-built object only emits its dtor when the class' vtable is emitted in the same TU (aiManeuver_p51.cpp does it for the events);
// for these classes the emitting uses are in file A's code (not yet written), and a SimMarker stack object did not emit the dtor (measured).
// So they wait for file A's parts and communal pins. Nothing to compile here.
