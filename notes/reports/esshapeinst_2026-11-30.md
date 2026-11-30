# esshapeinst run, 2026-11-30 (stopped early: nothing writable in isolation)

Bounds decision: 0x464c44-0x46545c is NOT a separate 1999 file. It is the communal/typeinfo tail of the Damage/ESDamage file
(esDamage.cpp, 0x462268...): the static ctor/dtor 0x46492c/0x464958 are followed by Borland's end-of-TU output (type descriptors and
communal inline functions interleaved), up to the next file at 0x465474 (shieldState). 0x46545c-0x465474 (helperSet A) opens the next file.

Evidence (retdis/gfn/strings, retail 1.000):
- 0x464c44 (104 B): ESShapeInstance deleting dtor (vtable 0x6ccb80 slot 0): ~MaterialList at +0x168/+0x138/+0x108, FUN_004bce1c +0x198,
  ~ShapeInstance 0x61e340, operator delete 0x448508. A communal copy: the class's own file (esShapeInstance_p1, 0x4bbed8) has no dtor.
  It exists here because the Damage TU deletes/holds an ESShapeInstance.
- 0x464cac-0x46516c (1,216 B): NOT code. Type descriptors (names: TS::MaterialList, Vector<ESPluginInstance *>, Vector<TS::ObjectInfo>,
  SortableVectorPtr<TS::ObjectInfo *>, Vector<TMat3F>, TS::ShapeInstance::ThreadList, VectorPtr<...NodeInstance *>, Resource<TS::MaterialList>,
  Vector<TS::PackedVertex>, Vector<TS::CelAnimMesh::Face/Frame>, Vector<char>). Preceded by descriptors TS::Shape::Mesh, CelAnimMesh,
  ShapeInstance, ESShapeInstance at 0x4649a4-0x464b18.
- 0x46516c (1 B, `ret`): Damage::onAdd, the pure-virtual stub (esDamage.h slot 1, already noted there).
- 0x465170 (52 B): Resource<TS::MaterialList> deleting dtor (ResourceManager::unlock 0x561130); 0x4651a4, 0x4651cc, 0x4651f4 (36 B each):
  three identical deleting dtors calling 0x402528 (Vector-family dtors). All communal copies.
- 0x46521c-0x46545c: more type descriptors (Vector<TS::Material>, VectorPtr<ShapeInstance::Thread *>, ...).
So only 5 functions (+1 stub) of 2,072 B, interleaved with descriptors; every one is compiler-emitted communal output.

Why it cannot be a part: order and presence of communals and descriptors in a Borland TU follow first use across the WHOLE file.
The Damage file is not matched (esDamage_p2 draft: ~25 functions DIFF/UNPLACED, port_file run today), and a stand-in TU that only
forces these dtors would also emit its own code and a different descriptor set. Needs the whole esDamage.cpp (p2 + tail 0x464974-0x46545c,
with the Vector<Damage::CollisionImageProfile> triple 0x464b60-0x464bac) to be matched first. No file written; no header change.

Function table (all not written, communal, confidence on names 0.3):
464c44 ESShapeInstance deleting dtor (104 B) | 46516c Damage::onAdd pure stub (1 B) | 465170 Resource<MaterialList> deleting dtor (52 B)
4651a4/4651cc/4651f4 Vector-family deleting dtors via 0x402528 (36 B each)

## Lab proposals
none

```records
start:
  addr: 0x464974
  evidence: type descriptors then communal deleting dtors (ESShapeInstance 0x464c44, Resource<MaterialList> 0x465170, 3x via 0x402528), tail of esDamage.cpp up to 0x46545c
log:
  session: esshapeinst 2026-11-30
  text: 0x464c44-0x46545c is the end-of-TU communal and typeinfo tail of the Damage/ESDamage file; 1216 B at 0x464cac are type descriptors; only the whole esDamage.cpp can place it
```
