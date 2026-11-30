# statusdisp class run (2026-11-30): SimGui::GuiStatusDisp, whole file swapped

Gate: `SS_WORK=work/statusdisp SS_SWAPS=work/statusdisp/swaps.txt tools/check_state --full` prints ALL CHECKS PASSED (1057 files, PREP 0 of 1057 fail).

## Bounds and evidence
File 0x4f27cc-0x4f2f58 (0x78c B): 0x4f27cc = ctor (only writer of vtable 0x6d948c and Responder vtable 0x6d959c at +0x6c); ends with the nine Responder
thunks 0x4f2f10-0x4f2f50; 0x4f2f58 = GuiTabCtrl ctor (guiTabCtrl.cpp). The file's head is the swapped helper set
`recon/program/code/helperSet_4f26d8.cpp` (0x4f26d8-0x4f27cc, tools/swaps.txt line 998), so the 1999 file really starts at 0x4f26d8; left as is.
_DATA starts at 0x6d944c: literals ".sae" ".dtb" ".dtf" (retail order; includes simAction.h, grdBlock.h, grdFile.h in that order), then "%d" "%.0f" "%.2f" "none" " / %.0f" " / %.2f"; vtable communals follow.
Function order in the file: read (0x4f2ddc) BEFORE write (0x4f2e6c); the other order made the vtable fixups fail (multi_resolve probe).

## Functions (all names GUESSES unless a vtable override; confidence 0.3-0.4), all EXACT
| addr | name | verdict |
| 0x4f27cc | GuiStatusDisp() | exact |
| 0x4f2838 | onAdd (slot 13; was twin J11B4f2838 "BitmapBox", really calls setLabel) | exact |
| 0x4f285c | onRemove (slot 14: delete[] label; Parent::onRemove) | exact |
| 0x4f2878 | setIntValue(which, int) (0.3) | exact |
| 0x4f289c | setValue(which, float) (0.3; rounds to one decimal) | exact |
| 0x4f2920 | setLabel(tag) (0.4; copies the tag string) | exact |
| 0x4f2994 | formatTenths(buf, v) (0.2; no caller found; this unused) | exact |
| 0x4f29e0 | onRender (slot 30) | exact |
| 0x4f2cb8 / 0x4f2d44 | inspectRead / inspectWrite | exact |
| 0x4f2ddc / 0x4f2e6c | read / write | exact |
Written 12 / exact 12 / functional 0 / DIFF 0 / not written 0 (plus nine Responder thunks, emitted by the ctor).
Note: port_file.py shows `read` and `inspectWrite` as DIFF ("retail 294 B", "retail at 0x4f2f10") because 0x4f2ddc and 0x4f2e6c are not function starts
in its table (new function starts found: 0x4f2ddc, 0x4f2e6c); funcdiff -s says identical and the relink passes.

## Compiler notes
- `over = cond;` then `f = over ? (GFXFont *)hFontHL : font;` with the `GFXFont *f2;` declared BEFORE the bool assignment puts the bool in edx as retail does;
  `bool over = ...` or if/else forms give eax or other shapes.
- `values[which] = value >= 0.0f ? 0.1L * (int)((value + 0.05f) * 10.0f) : (long double)value;` reproduces the long-double constant `fld xword` and the
  `jb`-to-load layout (a `< 0` test with the arms swapped gives `jae`).
- `pos.set(x, y)` with the computed argument reproduces retail's register order for the Point2I temp.
- `if (v != 0) {...} else strcpy(buf, "none")` order matters for the data order of literals and the code.

## Layout (guiStatusDisp_p.h, evidence in its comment)
+0x2e0 normal (bool), +0x2e1 intMode, +0x2e4 mode (1; 2 = limit shown), +0x2e8 shown, +0x2ec label (heap), +0x2f0 labelTag, +0x2f4 valueX, +0x2f8 values[2], +0x300 rightAlign.

## Files written
recon/include/guiStatusDisp_p.h (new), recon/program/code/guiStatusDisp.cpp (new), recon/program/tools_statusdisp/v1.txt, v2.txt (variants).
Callers (vehCustController.cpp, guiServerInfo.cpp) keep their stand-in declarations; names setIntValue/setValue are the same mangled names: UNRESOLVED-AFTER-SWAP none (name_conflicts: 0).
The twin line 335 (`J11B4f2838_4f2838.cpp 4f2838`) is removed in work/statusdisp/swaps.txt; the lead removes it from tools/swaps.txt.

## Swaps lines
```
recon/program/code/guiStatusDisp.cpp 4f27cc 6d944c
```
(and delete `recon/twins/int/code/J11B4f2838_4f2838.cpp 4f2838`)

## Lab proposals
none

```records
class_run:
  file: recon/program/code/guiStatusDisp.cpp
  retail_range: 0x4f27cc-0x4f2f58
  runs: 1
  written: 12
  exact_swapped: 12
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/statusdisp_2026-11-30.md
start:
  addr: 0x4f2ddc
  evidence: GuiStatusDisp::read (slot 0), between inspectWrite 0x4f2d44 and write 0x4f2e6c; port_file table lacked the start
start:
  addr: 0x4f2e6c
  evidence: GuiStatusDisp::write (slot 1), 164 B, calls SimpleText::write 0x5c0f1c
quirk:
  text: Declaring `GFXFont *f2;` before `bool over = cond;` and then `f2 = over ? (GFXFont *)hFontHL : font;` keeps the bool in edx; `0.1L * (int)x` ternary arm order sets the jb/jae layout of a long-double constant select
  files: recon/program/code/guiStatusDisp.cpp
log:
  session: statusdisp 2026-11-30
  text: GuiStatusDisp whole file 0x4f27cc-0x4f2f58 exact (12 functions + thunks) and swapped; twin J11B4f2838 (onAdd) superseded; read must precede write in the file
```
