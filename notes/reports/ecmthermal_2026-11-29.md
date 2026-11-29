# ecmthermal run, 2026-11-29 (sonnet, ~60 requests)

Gate: `tools/check_state --full` with SS_WORK=work/ecmthermal, SS_SWAPS=work/ecmthermal/swaps.txt: ALL CHECKS PASSED (1021 files; 0 bytes outside .reloc).
name_conflicts: 0 UNRESOLVED-AFTER-SWAP (9 TWO-NAMES, none mine).

## Swaps lines
```
recon/program/code/ecm_p2.cpp 40e630
recon/program/code/thermalDiffuser_p2.cpp 40eb40
```
(port_file prints 40e630 for thermalDiffuser_p2 because the code is a byte twin; the line was written by hand with 40eb40. The twin differs in one byte: the tick tests ProjDef +0x10a, not +0x109.)

## Functions (all EXACT, whole-part _TEXT matches)
| addr | name (GUESS) | verdict |
|---|---|---|
| 0x40e630 | ecmTick(ProbeA*, Point3F*, SimContainer*, float dt, Obj9c8*) free function, 0.3 | EXACT (-S 100%) |
| 0x40e898 | ProbeA::sub_40e898 (setData; name from vehicle_p.h) | EXACT |
| 0x40e8e4 | findEcmRecord (new 0xc4, GUESS 0.3) | EXACT |
| 0x40e970/0x40e990 | static pair: VectorPtr<EcmRecord*> ecmRecords, Random ecmRandom | in part, exact |
| 0x40e9a0-0x40ea3c | communal RVector<SimContainer*> ctor/dtor/setSize/setArray | instantiated by the tick (delinked communals) |
| 0x40eb40 / 0x40eda8 / 0x40edf4 / 0x40ee80 / 0x40eea0 | toggledTick, ToggledSystem::sub_40eda8, findToggledRecord, statics | EXACT (twin) |

Written 6 / exact 6 / functional 0 / DIFF 0 / not worked 0.

## Evidence and compiler notes
- Tick object is a Projectile (container mask 0x20000000; +0x20c ProjDef, +0x47d flag, +0x3f0 shooter compared with `team` +0xc; kill(0,2) = 0x44998c). ECM: ProjDef+0x109 flag; thermal diffuser: +0x10a. Meaning: jams projectiles of the owner's team inside radius, chance = strength*(1-d^2/r^2) against a product of two randoms (guess 0.3).
- Stack arguments: retail pushes dt first, reactor last (`(self,pos,root,float dt,Obj9c8*)`).
- `if (on && !ready) { sub_40e5d0(false, reactor); return; }` early return gives retail's inline else-branch.
- Box: `query.box.fMin = query.box.fMax = *pos;` (chained assignment gives the eax-pointer copy), then per-component `-= r` / `+= r2` with two radius loads.
- Random: `if (rnd.getFloat(0,1) * rnd.getFloat(0,1) < chance)` as ONE expression reproduces the two temps; named locals a/b shift the frame.
- `1.0f - m_dot(d,d)/(r*r)` then `chance = strength*chance` separately. `if (after != before)` (operands swapped vs before != after).
- The record list is `VectorPtr<T*>` (as shieldState_p11's shieldDefinitions), not Vector<T*>: Vector strength-reduced the loop.
- cpp_permuter wants the definition's `{` right after `)` (no trailing comment) and ran >10 min without output on the tick; not needed after the manual fixes.
- `r14` is a pointer to an unnamed struct: set through `*(int *)&r14 = b`.

## Header requests (not made)
1. vehicle_p.h: `ProbeA::tick(Point3F*, SimContainer*, float, Obj9c8*)` and ToggledSystem likewise (callers 0x469c72/0x469cc5 unswapped; free functions toggledTick/ecmTick carry the self as first argument, same register convention); r14 a named struct.
2. vehicle_p.h ProbeData should derive from the MountableDefinition layout (shieldState.h cannot be included next to vehicle_p.h: IntRef/ShieldUpdate/ShieldState clash). New private header recon/include/ecmthermal_p.h repeats the layout as EcmRecord (+ ProjDef109/ProjDef10a overlays; projectile_p.h ProjDef declares pad109 only).
3. `team` (+0xc) is a pointer (the owning vehicle), declared int.

## Files written
recon/program/code/ecm_p2.cpp, recon/program/code/thermalDiffuser_p2.cpp, recon/include/ecmthermal_p.h (new private header). No shared header edited. Static VectorPtr/Random pairs live at BSS 0x71d81c/0x71d82c and 0x71dc28/0x71dc38 inside the parts.

## Lab proposals
none

```records
class_run
  file: ecm_p2.cpp + thermalDiffuser_p2.cpp (ECM and ToggledSystem files, rest)
  retail_range: 0x40e630-0x40eeb0
  runs: 1
  written: 6
  exact_swapped: 6
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/ecmthermal_2026-11-29.md
quirk
  text: Chained assignment fMin = fMax = *p reproduces a struct copy through an eax pointer; one-expression getFloat()*getFloat() keeps both inline temps; VectorPtr<T*> (not Vector<T*>) avoids loop strength reduction of v[i]
  files: recon/program/code/ecm_p2.cpp
log
  session: ecmthermal 2026-11-29
  text: ecm_p2 + thermalDiffuser_p2 exact and swapped (tick, setData, find-or-create, static pair); twin differs only in ProjDef byte +0x10a
```
