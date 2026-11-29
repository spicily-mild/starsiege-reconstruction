# Run inputconfigp (2026-11-27, Opus pilot): retail 0x40d548-0x40f84c

Everything here is a reconstruction; names not marked retail are guesses.

## Result
```
recon/program/code/inputConfigPlugin_p1.cpp 40f14c 6b5840
recon/program/code/inputConfigPlugin_p2.cpp 40e5ac
recon/program/code/inputConfigPlugin_p3.cpp 40eabc
```
Gate (work/inputconfigp, these three lines on top of tools/swaps.txt): `ALL CHECKS PASSED` (stage 3 and M4+, 807 files; 0 bytes
outside .reloc). name_conflicts: 0 UNRESOLVED-AFTER-SWAP; no TWO-NAMES line from these parts.
Counts: written 14 / exact 14 / functional 0 / DIFF 0 / not written 62 (of 76 functions inside the limits). port_file counts 9+2+2:
it does not count the static helper getDatabase 0x40f14c, which is inside p1's WHOLE match.
Bytes in the parts: code 0x4f8 + 0x84 + 0x84 = 1536 B, data 0x104 = 260 B (1796 B).

## The brief's target was already done
InputConfig::Plugin (0x40c8c0-0x40d548) is swapped as recon/program/code/inputConfig.cpp. The limits 0x40d548-0x40f84c hold other
files. Bounds found (retail evidence):

| range | file | evidence |
|---|---|---|
| 0x40d548-0x40e5ac | file A: vehicle systems + an event class (C44 0x40d560 ctor, ToggleB 0x40dacc/0x40dba0, C0af8 0x40dee4/0x40e028/0x40e084; vtable users of SimEvent/SimDamageEvent/Persistent::Base 0x40e204) | _DATA 0x6b580c-0x6b5840: one vtable (tpid 0x40e4dc = its type descriptor, last slot 0x40e534); starts with an uncalled out-of-line copy of an inline float getter 0x40d548 (same bytes as 0x466f1c, vehicle_p.h C44::sub_466f1c) |
| 0x40e5ac-0x40eabc | ProbeA file (Vehicle +0x3e4, "ECM" in code_analysis_names) | ctor, setActive twin, tick 0x40e630, setData 0x40e898, find-or-create 0x40e8e4 (new 0xc4), static pair 0x40e970/0x40e990 (Vector at BSS 0x71d81c, Random 0x71d82c seed 0x8377), communal query-list helpers 0x40e9a0-0x40ea74 (RVectorAlloc), inline getters 0x40ea64/0x40ea78/0x40eaa0. No _DATA (float constants in code). |
| 0x40eabc-0x40eec8 | ToggledSystem file (Vehicle +0x3fc) | byte twin of the ProbeA file; static pair 0x40ee80/0x40eea0 (BSS 0x71dc28, Random 0x71dc38); its tick 0x40eb40 calls the ProbeA file's communal 0x40e9a0, so they are separate objects |
| 0x40eec8-0x40f14c | file C (C0ae4 0x40f000, SimEvent vtable user 0x40eedc) | ends with the static pair 0x40f12c/0x40f13c (BSS 0x71e034) |
| 0x40f14c-0x40f644 | Database / DatabasePlugin | _DATA 0x6b5840 ".dtb .dtf .sae", "" (retrieve), plugin strings, "True", tpid 0x40f5ec, vtable 0x6b58e4-0x6b5944; type descriptor 0x40f5ec-0x40f644 (Database, 0x44c, base SimObject) |
| 0x40f644-... | next file (inline getters, ctor 0x40f6fc, C3ac 0x40f734/0x40f814) | runs past 0x40f84c (ScopeOwner twin there) |

## Functions written
| addr | name (confidence) | verdict |
|---|---|---|
| 0x40f14c | getDatabase(SimManager*) static (guess 0.4) | EXACT (in WHOLE) |
| 0x40f158 | Database::Database (retail name via esMain_p.h) | EXACT |
| 0x40f188 | Database::~Database (vtable) | EXACT; frees only bucket 0 (retail behaviour, a leak: AFTER_RECONSTRUCTION material) |
| 0x40f1e8 | Database::find (0.5) | EXACT (loop with break, `return e`) |
| 0x40f238 | Database::store (0.6) | EXACT (if (e) { if (!strcmp) return; ...} else; base.h strnew without an extra test; index local after the deleteNotify block) |
| 0x40f3a4 | Database::release (0.6) | EXACT (int index local; e before prev) |
| 0x40f450 | Database::onDeleteNotify (vtable) | EXACT (prev before index) |
| 0x40f4b4 | Database::retrieve (0.6) | EXACT |
| 0x40f4c8 | DatabasePlugin::init (retail) | EXACT |
| 0x40f51c | DatabasePlugin::consoleCallback (retail) | EXACT (`if (argc != N) printf; else action`) |
| 0x40e5ac | ProbeA::ProbeA (0.3) | EXACT |
| 0x40e5d0 | ProbeA::sub_40e5d0 (vehicle_p.h name; meaning setActive 0.5) | EXACT |
| 0x40eabc | ToggledSystem::ToggledSystem (0.45) | EXACT |
| 0x40eae0 | ToggledSystem::setActive (tables 0.45) | EXACT |

Not written (62): all of file A 0x40d548-0x40e5ac (39 functions), the ProbeA tick/setData/find-or-create/static pair/communals,
ToggledSystem 0x40eb40-0x40eea0, file C 0x40eec8-0x40f13c, and 0x40f644-0x40f84c. NOT WORKED (budget), not at a stop rule.
Notes for the next agent: the ticks 0x40e630/0x40eb40 (616 B each, byte twins) and setData/find-or-create use the file's static Vector
and Random (BSS); 0x40d548 must not get the name C44::sub_466f1c (same bytes exist at 0x466f1c; two copies survive, so not one communal).

## Compiler notes
- Borland register convention pushes stack arguments LEFT to right: `add(&drain, &ready, 1e11f, rate)` pushes 1e11 first.
- `if (!strcmp(..)) return;` keeps the unthreaded `je next-jcc` of the inline strcmp that `if (strcmp(..)) {..}` threads (4 B).
- A loop over a hash bucket that writes the bucket head keeps `lea reg,[this+idx*4+0x4c]` only with an `int index` local; the
  declaration order of index/prev/e sets the instruction order.

## Requests
1. vehicle_p.h `Obj9c8` (Vehicle +0x9c8) is the registry recon/include/shieldState.h calls ShieldEffectList (0x54ce24 add,
   0x54cea4 remove, same 0x54cxxx methods); p2/p3 cast `(ShieldEffectList *)reactor`. One type would remove the cast.
2. vehicle_p.h ProbeA/ToggledSystem: full layout (+1 ready bool, +4 float, +8 float, +0xc int, +0x10 record*, +0x14 int) and the
   constructors 0x40e5ac / 0x40eabc, as in p2/p3 (the parts re-declare the structs; the Vehicle ctor 0x4670f8 calls both ctors).
3. Weapon_c.cpp / Weapon_p2x declare 0x54ce24/0x54cea4 as reactorAttach/reactorDetach (unswapped): the same functions as
   ShieldEffectList::add/remove; third argument is `bool *`.
4. esMain_p.h `class Database` could use the layout in p1 (table[256] at +0x4c).
5. AFTER_RECONSTRUCTION: Database::~Database 0x40f188 frees only table[0]'s chain.
6. The private header inputConfigPlugin_p.h was not written (recon/include locked by check_state); the classes are in the parts.

## Lab proposals
1. 0x40f188 ~Database: only bucket 0 is freed. Predict: no visible effect in game (the Database object lives for the whole run);
   decides nothing for the code, only whether the leak matters for the after-reconstruction list. Low value.
none other.

## Files written
recon/program/code/inputConfigPlugin_p1.cpp, _p2.cpp, _p3.cpp; recon/program/tools_inputconfigp/ (Ghidra/disassembly dumps,
p1 variants p1_base.txt, p1_v1.txt, p1_v2.txt); work/inputconfigp/swaps.txt (the three lines above, gate passed).

```records
start:
  addr: 0x40f14c
  evidence: mov edx,0x280; findObject via vtable+0x68 after the static pair 0x40f12c/0x40f13c; getDatabase (guess 0.4)
start:
  addr: 0x40e5ac
  evidence: clears a 0x18-byte system after type descriptor 0x40e4dc/dtor 0x40e534; ProbeA ctor (guess 0.3)
start:
  addr: 0x40eabc
  evidence: byte twin of 0x40e5ac after the ProbeA file's getters; ToggledSystem ctor (guess 0.45)
class_run:
  file: recon/program/code/inputConfigPlugin_p1.cpp
  retail_range: 0x40d548-0x40f84c
  runs: inputconfigp 2026-11-27 (Opus pilot)
  written: 14
  exact_swapped: 14
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 62
  report: recon/notes/reports/inputconfigp_2026-11-27.md
log:
  session: 78
  text: inputconfigp (Opus pilot): the brief's InputConfig::Plugin was already swapped; 0x40d548-0x40f84c is five files. Database/DatabasePlugin 0x40f14c-0x40f644 whole (10 functions, data 0x6b5840) and the ProbeA/ToggledSystem ctor+setActive pairs 0x40e5ac/0x40eabc as parts, all exact, gate passed; names Database::find/store/release/retrieve, getDatabase, field names are GUESSES.
```

## Correction (2026-11-28, 105th session): file bounds from the lone helper A copies
A lone copy of header helper A (24 B, `*this ? (*this)->+0x154 : 0`, scripts/helper_sets.py --min 1) opens a file: five of the eight unstarted
ones follow directly after the previous file's static exit function (tables/startup_anchors.csv EXIT 0x40da74, 0x40e194, 0x40eea0, 0x40faa0;
INIT 0x44f9a4), and 0x462268 is the proven head of the Damage file (its _DATA starts there). In this range that means:
- "file A" 0x40d548-0x40e5ac is at least four files: 0x40d548-0x40da84 (ends INIT 0x40da64 / EXIT 0x40da74), 0x40da84-0x40dec0,
  0x40dec0-0x40e1a4 (ends INIT 0x40e184 / EXIT 0x40e194), 0x40e1a4-0x40e550 (then the ECM file's A D E head 0x40e550).
  0x40dec0 follows a plain function end (0x40debd), no startup anchor: the weakest of the four.
- the ToggledSystem file ends at 0x40eeb0 (after its EXIT 0x40eea0), not 0x40eec8; file C starts at 0x40eeb0 with its A copy.
- a file starts at 0x40fab0 (after EXIT 0x40faa0).
All 8 copies swapped as helperSet_<addr>.cpp (HELPERSET_A): check_state --full ALL CHECKS PASSED, 1016 files.
