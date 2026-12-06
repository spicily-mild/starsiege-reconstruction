# rettype_scan (2026-12-06)

Tool: `scripts/probes/rettype_scan.py` (table `tables/rettype_conflicts.csv`). Finds functions that recon/ declares or defines more than once with different return types.
Usage: `python3 -I scripts/probes/rettype_scan.py [--root DIR] [--csv FILE] [--top N]` (5 s; `--root` writes no table unless `--csv` is given).

## The claim, by experiment (work/t190/rettype_scan/x/code)
`bool f(int)` + `bool K::get()` defined in a.cpp; b.cpp declares `int f(int)` and `int K::get()` and calls them. Symbols in both objects: `@f$qqri`, `@K@get$qqrv` (the callee side carries no return type; the reference in b.obj says `call -> @f$qqri`). Same callers with the `int` declaration: `call; test eax, eax; je`; with the `bool` declaration (c.cpp): `call; test al, al; je`. Also `bool b = f(y); return b;` gives `setne al; and eax,1; movsx edx,al` for int and a different tail for bool. Confirmed: a wrong return type links and changes the caller code only.

## Gate
Round 1 of 2 (second not needed). Truth 1, fixture work/t190/rettype_scan/fixture (free fn in two extern lines, member in two headers, class body vs out-of-line, namespace, __fastcall, pointer vs int, typedef'd same type, overload): 6 of 6 conflicts found, 0 of 2 non-conflicts reported. Truth 2: first 20 rows read against the source lines: 20 of 20 real. Command: `python3 -I scripts/probes/rettype_scan.py` (and `--root work/t190/rettype_scan/fixture --csv /tmp/f.csv`). Before the count, parser fixes made while reading the tree (definition `{`, nested types such as `Entry` against `Database::Entry`, base-class lookup, `typedef` in classes) removed false conflicts (first runs showed 37 then 90 rows before the fixes; not counted as gate).

## Result
57 conflicts in 11590 keys (25731 declarations, 2206 files, 1339 swapped, 286 headers in their include closure): A1 34 (a swapped .cpp itself declares one type, another file another), A2 8 (through an included header), R 11 (both sides on the relink side), B 4 (drafts only). By class and kind: A1 prim 18, ptr-vs-int 2, ptr-only 14; R prim 8, ptr-only 2, ptr-vs-int 1; A2 prim 8; B prim 3, ptr-only 1; rows with a flag (`same-last-name?`, `enum-vs-int`) sort last.
Left out (last output line): anonymous namespace 34; constructor/destructor 2280; extern "C" 511; macro-declared CAPS name 29; no return type (macro) 612; odd operator 10; static free function 418; template 54 (+1 class body); not a function (function-pointer variables, `char pad[..sizeof..]`, `p##9`) 679. Not seen: declarations inside function bodies, macro-declared functions, `#define`d types, inherited nested types of template bases (`iterator`).

## Top 25 (class, kind, name, types, exact = type of the swapped file)
1 A1 prim sub_419414(const char*,SimManager*): char | int, exact int (spMainDelegate and 3 simGuiPlayerInfoController files; missionBrief_p2.h says char)
2 A1 prim StreamIO::read(int*): int(Bool) | void, "exact" void is only the twin GuiBitmapCtrl_4be338.cpp:27, a local class that declares `void read(int*)`; streamio.h has Bool
3 A1 prim Damage::hasPart(int): bool | char, exact bool (esDamage_p1.cpp:203); vehicle_p.h:271 and vehicle_vm_p.h:267 say char
4 A1 prim SimObject::processEvent(const SimEvent*): bool | void, exact bool (simBase.cpp:585); twin drafts declare void/bool in local classes
5 A1 prim SimCameraPathRep::processEvent: bool | void, exact bool (simCameraWaypoint.cpp:335); twins/job06.cpp void
6 A1 prim Turret::sub_4461e0(char*): bool | void, exact bool (turret_w7_p6.cpp:15); turret_q.h:126 void
7 A1 prim GuiTextList::createEntry(int,const char*): Entry | TLEntry_g (by value), exact the twin's TLEntry_g; guiTextEdit_p.h says Entry
8 A1 prim SimObject::onAdd(): bool | void, exact bool (simBase.cpp:541); SimActionHandler_g twin void
9, 10 A1 prim BitStream::read/write: bool (bitstream.cpp:198/204, swapped) | Bool=int (bitstream.h:67/66)
11 A1 prim OpenGL::HandleCache::HandleEqual: bool (gOGLTx.cpp:753, swapped) | Bool (gOGLTx.h:297)
12 A1 prim SimMovement::removeForce(int): bool (simMovement.cpp) | void (twin SimVolumetric_66091c)
13 A1 ptr-vs-int Vehicle::getUnk1fc(): int (vehicle_p1.cpp:738, swapped) | Peer1fc* (herc_p.h:222, herc_w14_p.h:207)
14 A1 ptr-vs-int sub_4bd0d0(SimObject*,Point3F*): Point3F* (esShapeInstance2.cpp:51, swapped) | void (vehicle_p.h:91, vehicle_vm_p.h:91, vehicle_p2j.cpp:20)
15-25 A1 ptr-only: findWeaponData (38 decls, 3 types), findComponent (33), loadVehicleFromMemory (23), findVehicleDefinition (21), PlayerManager::findClient (3 overloads), Damage::getPart (Component* | unsigned char*), GFXGlideDevice::create (GFXDevice* | GFXDevice_g*), findEcmRecord, findToggledRecord. The private headers each pick their own stand-in class for one retail function; same register width, so only type checks and field offsets can differ.
Full list: `tables/rettype_conflicts.csv`.

## Findings (about our records; nothing was changed)
- 1. vehicle_p.h:271 declares `char Damage::hasPart(int)`, esDamage.h and the swapped esDamage_p1.cpp say bool. Shows: `grep -n "hasPart" recon/include/vehicle_p.h recon/include/esDamage.h`.
- 2. herc_p.h:222 and herc_w14_p.h:207 declare `Peer1fc* getUnk1fc()` (H-058), vehicle_p.h:905 and the swapped vehicle_p1.cpp:738 `int`: the swapped file proves int; the pointer form is unproven. Same shape for sub_4bd0d0 (swapped file Point3F*, vehicle headers void).
- 3. bitstream.h declares `Bool read/write`, the swapped bitstream.cpp defines bool; gOGLTx.h `Bool HandleEqual` against the swapped definition bool. Bool is `typedef int Bool`: callers compiled against the header get `test eax,eax`, not `test al,al`.
- 4. StreamIO::read(int*) in a twin: `void`, header: Bool. Command: `python3 -I scripts/probes/rettype_scan.py --top 3`.
- 5. In the 10 first rows the matched file's own declaration is the proof (column used_by_exact), except rows 2 and 7 whose "exact" is a twin that declares the member in a local class: the proof there is weak.
- 6. All A1 prim rows with a draft header that disagrees (rows 1, 3, 4-6, 8, 12) are candidates for the next draft that shows an unexplained `test al,al` / `test eax,eax` or width difference.

## Friction
- Twin drafts redeclare classes (class SimObject { ... }) locally, so one retail function gets a declaration from every twin: ranked, but each such row needs a human look at which file is the matched one.
- "Swapped" is a file level fact: a header in the include closure of a swapped file is only "seen", not proven (class A2).
- Nested type names (Entry / Database::Entry) need scope and base-class lookup to not report false conflicts; template bases are not resolved (flag `same-last-name?`).
