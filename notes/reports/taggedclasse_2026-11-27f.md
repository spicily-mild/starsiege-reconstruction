# taggedclasse run, 2026-11-27f (reconstruction; every name is a guess)

## Bounds and evidence
The brief's class Persistent::TaggedClass<ESDestroyEvent> (0x48398c-0x484464) is NOT a file of its own. 0x48398c (initPersistFields forwarder), 0x483994 and 0x4839bc
(deleting destructors, calls ~AbstractTaggedClass 0x564cd0) are slot 2 of the TaggedClass vtable 0x6c6948 and belong to the end block of the previous
file (vehicleRenderImage, ends 0x4839e4). The file written here is the input-axis file, retail 0x4839e4-0x484464 (15 functions, 2,688 B): it starts with the inline helpers
(clear 0x4839e4, get 0x4839ec = refresh + load) and the CamAxis constructor 0x4839fc, and ends where Navigation's first function begins (0x484464; navigation.cpp
bounds of 2026-11-23 already say 0x484010-0x484464 are shared helpers). Data: one float 0.002f at 0x6c6954 (4 B, dword-aligned; `static float keyRate`, used by 0x483fa4),
followed by ".dtb" of the next file. This is the DEFINING file of CamAxis (camera/vehicle files hold copies of the small helpers).

## Functions (all EXACT, whole _TEXT and _DATA, `port_file.py --apply` line written)
| addr | guessed name | conf | verdict |
|---|---|---|---|
| 0x4839e4 | CamAxis::clear | 0.4 | EXACT |
| 0x4839ec | CamAxis::get (refresh + load) | 0.5 | EXACT |
| 0x4839fc | CamAxis::CamAxis | 0.7 | EXACT |
| 0x483a8c | CamAxis::sub_483a8c (set scale/limit, enable the three records) | 0.3 | EXACT |
| 0x483b04, 0x483bd0, 0x483c9c | CamAxis::sub_483b04/bd0/c9c (set one AxisRec: three floats + flag bits) | 0.4 | EXACT |
| 0x483d68 | axisSet (device bits: 2 analog, 4 key, 8 no-count) | 0.4 | EXACT |
| 0x483e08 | CamAxis::sub_483e08 (analog input, state machine entry) | 0.3 | EXACT |
| 0x483efc | CamAxis::sub_483efc (second input, with hold time) | 0.3 | EXACT |
| 0x483fa4 | CamAxis::sub_483fa4 (key step: value += v*keyRate, clamped) | 0.3 | EXACT |
| 0x484010 | CamAxis::refresh (per-frame update: modes 1/2/4/8) | 0.4 | EXACT |
| 0x4843b0, 0x4843e0, 0x484428 | CamAxis::sub_4843b0/e0/sub_484428 (reset / goto value with hold / clear) | 0.3 | EXACT |

## Compiler notes (for BORLAND_QUIRKS through the lead)
- Fastcall stack floats are pushed LEFT TO RIGHT: the first float parameter is the highest stack slot ([ebp+0xc] for two floats); names given in the old header were reversed.
- Inline bool bit-test accessors: `unsigned int f() { return (flags & M) != 0; }` used as `if (r.f())` gives `setne/and 1/test reg,reg` (retail 0x483e08), but in the byte-test case
  (0x483efc, `test byte [ebx+0x1a],1`) only `if (r.f() != 0)` reproduces the setne triple. A `bool` or `int` return gives `test dl,dl` / no setne.
- Float clamp shapes: `v >= hi ? hi : (v <= lo ? lo : v)` reproduces retail's jb/ja layout; the symmetric one is `v >= m ? m : (-m >= v ? -m : v)`.
- The pointer-to-kept-value clamp of 0x483d68 (two locals, one register) is written with explicit pointer and `if (!(*p > m)) p = &m`; reference-returning min/max templates cost an extra register.
- `fabs(a) < fabs(b)` with the call order retail shows (right operand first): write the operands as retail evaluates them.

## Header
recon/include/taggedClassESDestroyEvent_p.h (new, nothing else includes it): CamAxis with float members and AxisRec with bit accessors. It re-declares CamAxis (same mangled names) instead of using
simCameraOrbit.h, whose CamAxis has int w38.. members (retail stores floats; the field names there should become target/limit/velocity/hold/holdTime/saved).
Request for the headers owner (not required for the gate): simCameraOrbit.h CamAxis: w38 -> float target, w3c -> float limit, w40 -> float velocity, w64 -> int count, c68 -> char hold, w6c/w70 -> float holdTime/saved; sub_483a8c args are (b, scale, limit); sub_4843b0 is (value, holdTime).

## Lab proposals
none

## Files
recon/include/taggedClassESDestroyEvent_p.h, recon/program/code/taggedClassESDestroyEvent.cpp, recon/program/tools_taggedclasse/ (v0/v1/v2 saved variants).
