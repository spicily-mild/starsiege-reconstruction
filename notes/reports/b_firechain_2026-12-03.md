# b_firechain 2026-12-03: GuiFireChainController::onRender 0x4fc83c

Result: no match; stop rule reached (2 rounds). Best state unchanged: -S 84.7% (try_func.py/permuter), raw 43.0%, 965 B vs 996 B.

Cause (first difference): retail spills `this` to [ebp-4] (frame 0x3c, ecx=updateRect at [ebp-8]), keeps sfc in esi and loop counters/colW in ebx/edi.
Compiled keeps this in esi and sfc in ebx (frame 0x44). So it is a register-allocation (use-count weight) difference of this vs sfc, not an instruction-shape one.

Round 1: literal `0x4b` instead of `int colW` (worse: 39.4% raw, 953 B; retail keeps `mov ebx,0x4b`, so colW is a variable).
Round 2: cpp_permuter.py (3 rounds, 51+151+150 candidates): best ctor_fields+hoist_decl -S 85.0%, raw 53.2%, not exact
(body in recon/notes/permuter/_SimGui_GuiFireChainController_onRender__0x4fc83c/best.cpp.txt). No source edits made.

```records
log:
  session: b_firechain 2026-12-03
  text: onRender 0x4fc83c: 1 variant round + permuter (best -S 85.0% raw 53.2%); retail spills this ([ebp-4]) and keeps sfc in esi, compiled the reverse; register allocation only, stays DIFF at stop rule
```
