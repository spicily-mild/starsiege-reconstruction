# renderimage run, 2026-12-01 (SimTerrain::RenderImage, TS::RenderItem, retail 0x40c0d0-0x40c6a0)

Result: NOT A CLASS RUN. Nothing written (0 files, 0 swaps lines). The range is the communal tail of the SimCameraEasy file.

## Bounds and evidence
- Hard limits 0x40bef4-0x40c8c0 hold no ordinary function of RenderImage. 0x40bef4 is SimCameraEasy::initPersistFields (8 B: call Persistent::Base::initPersistFields; ret), the end of that file's TaggedClass block.
- Everything else in 0x40befc-0x40c6a0 is an interleaved run of type descriptors (strings: SimCameraEasy, VectorPtr<SimRenderImage *>, SimGroup, SimGui::Responder, SimRenderImage, GridRender, Resource<GridFile>, Vector<GridRender::Square>, Vector<GridRender::DLightInfo>, Vector<GridRender::Point>, Vector<int>, GridEdgeTable, TS::RenderItem, SimNameDictionary, GridEdgeTable::DetailData[10], ::DetailData, ::Table, Vector<GridRange<int>>) and the deleting destructors of those classes (swapped retail dtor starts: 0x40bf5c AbstractTaggedClass, 0x40c0a8 SimCollisionTerrImage, 0x40c0d0 SimTerrain::RenderImage, 0x40c234 Resource<GridFile>, 0x40c410 SimRenderImage, 0x40c4c8 (0x402528), 0x40c4f0 TS::RenderItem, 0x40c598 and 0x40c620 (Vector-type, call 0x5e0650)).
- That is the member and base set of SimTerrain: communal (COMDAT) typeinfo and dtors, placed by the linker at the first object that defines them. The vtable 0x6eaec0 of RenderImage is referenced only by SimTerrain::SimTerrain 0x56c13e (inlined ctor, already swapped in simTerrain.cpp at 0x56bfa4), so the TU that emits these communals is the SimCameraEasy file (0x408800-0x40c6a0; recon/program/code/simCameraEasy.cpp says the file's block of descriptors runs from 0x40befc, I extend it to the end of the dtor/typeinfo run at 0x40c6a0, ForceScopeHandler::processEvent 0x40c6a0 starts the next file).
- Probes with the real headers (simTerrain.h): `delete RenderImage*`, a stack `RenderImage`, and a `SimTerrain*->getSurfaceInfo` call (what groundZ does) emit NO communal dtor, vtable or typeinfo (ctor/dtor expand inline; delete goes through the vtable). Which source construct in the camera file makes the compiler emit these 18 dtors is unknown; it needs the rest of the file (0x4089ac onwards) written first.
- Member and base classes need no new header: RenderImage layout in simTerrain.h (gridRender +0x14, gridFile +0x4e4) matches the dtor at 0x40c0d0 (unlock of +0x4e4, ~GridRender at +0x14).

## Functions (none written)
| addr | size | what | verdict |
| 0x40c0d0 | 76 | SimTerrain::RenderImage deleting dtor (implicit; communal) | not written, cannot be emitted standalone |
| 0x40c410 | 28 | SimRenderImage deleting dtor | not written |
| 0x40c4f0 | 23 | TS::RenderItem dtor (stores vptr 0x6b5530); twin job11 J11V40c4f0 is the same shape | not written (second_tier already lists the twin) |
| 0x40c11c, 0x40c42c | 756, 196 | type descriptor data, not functions | n/a |

## Requests
- Write the SimCameraEasy file's remaining functions first (simCameraEasy.cpp drafts); its communal tail then falls out of the same TU. Only then try this block as a tail part.
- 0x40c11c and 0x40c42c in the status rows are data blocks (descriptors), not unstarted functions.

## Lab proposals
none

```records
not_run
  range: 0x40c0d0-0x40c6a0
  name: SimTerrain::RenderImage / TS::RenderItem
  why: communal tail (typeinfo and 18 deleting dtors of SimTerrain's members) of the SimCameraEasy file 0x408800-0x40c6a0; no function of its own, no emitting construct reproducible standalone
```
