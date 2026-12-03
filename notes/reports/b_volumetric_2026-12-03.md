# b_volumetric: simVolumetric drawCube 0x65e618 (2026-12-03)
Not matched. Round 1: `faces = flagsGet()` instead of `= flags` in drawCube: no change (52.4% try_func.py, 2832 B vs retail 3072 B).
First difference unchanged: prologue `add esp,-0x1b8` vs ours -0x178 ; `this` saved at [ebp-0x7c] in retail, [ebp-8] ours: a 0x74-byte
dead block sits between ebp-8 and the saved-this slot (before it), i.e. dead locals of an inline (or a by-value temp) declared first.
Source of the five functions still not found. Out of time (deadline 23:55); round 2 not run.

```records
log:
  session: b_volumetric 2026-12-03
  text: drawCube faces=flagsGet() round: no change; 0x74 hole precedes saved this at ebp-0x7c (retail) vs ebp-8 (ours)
```
