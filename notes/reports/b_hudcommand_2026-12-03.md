# b_hudcommand: simGuiHudCommand onRender 0x527250 (2026-12-03)
Result: no match; stop rule reached after 2 rounds. Nothing integrated, no .new.cpp.
Baseline 47.1% (try_func). Round 1: `font` declared before the RectI (40.4%, worse). Round 2: RectI built field by field
(50.7%, compiled 1297 B vs retail 1271 B). First difference unchanged in kind: retail spills both offset.x (edx, [ebp-4]) and
offset.y (ecx, [ebp-8]) before the base call and reloads edx/ecx from the spill; ours keeps edx in esi. Frame is 4 B smaller in retail
(0xfffffe88 vs 0xfffffe8c field-wise variant / 0xfffffe7c ctor form). Retail builds the RectI in registers (esi/edi) and stores it at
[ebp-0x78..-0x6c]; likely a different live-range (another live register across the call, e.g. an extra local) rather than a statement-form matter.
Best state: original ctor form (47.1%) is the closest in frame; field form is 50.7% by try_func but still differs at 0x3 and 0xf.
```records
blocker
  file: simGuiHudCommand.cpp
  rounds: 4
  note: 2026-12-03 b_hudcommand: font-before-RectI 40.4%, field-wise RectI 50.7%, original 47.1% (try_func); retail spills offset.x/y at entry and frame is 4 B smaller; stop rule
```
