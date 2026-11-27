# shapeview class run (SimGui::GuiShapeView), 2026-11-27

All names except the class names (RTTI) are GUESSES (0.3-0.4); everything here is a reconstruction.

## Bounds and evidence
- File (1999) decided: 0x4eab3c-0x4edc0f. Data 0x6d8a60 (.dtb .dtf .sae, C38) to 0x6d8c5c (the second vtable user GuiVehicleView starts at 0x6d8c5c).
- Start: the ten 8-byte Responder thunks 0x4eaadc-0x4eab2c plus the eleventh at 0x4eab34 (add eax,-0x6c; jmp 0x4e71bc) end the previous GUI file; 0x4eab3c-0x4eac2f
  is a helper set (small inline setters/getters of TS Light/Camera with float literals in the code); the same set is copied at 0x4edc10. First vtable user:
  constructor 0x4eac30 (vtable 0x6d8b08, Responder vtable 0x6d8c0c).
- End: the ten Responder thunks 0x4edbc0-0x4edc0f (file-end marker). 0x4edc10 starts the GuiVehicleView file (helper set, then ctor 0x4eddb0, vtable 0x6d8c5c).
  Between read (0x4ed814-0x4ed8c3) and slot 61 (0x4edbb8): static-init stubs 0x4ed8c4/0x4ed8d0 of the file-level TS::PointArray (0x720d08), Vector /
  TransformStack template instances 0x4ed8e0-0x4edb00.
- Sources read first (sources.py ShapeView/SkinView/RenderContext): Tribes FearGui::SkinView (tribes/program/code/fearGuiSkinView.cpp) is the relative
  (onAdd camera/scene/light setup, onRender structure, mouse orbit); fork header fearGuiShapeView.h names the members; HudMtrDamage::onAdd (recon) has the same
  inlined camera constructor; simCameraFly.cpp nearZero; navigation.h nearEq. Layout: guiShapeView_p.h (every offset with its evidence).

## Functions (address, guessed name, confidence, verdict)
| addr | name | conf | verdict | note |
|---|---|---|---|---|
| 0x4eac30 | GuiShapeView ctor | 0.9 | EXACT (not swappable alone, C30: emits both vtables) | |
| 0x4ead94 | onAdd (slot 13) | 0.9 | EXACT (p1) | |
| 0x4eb4ac | onRemove (slot 14) | 0.9 | EXACT (p1) | `delete camera` (no extra test) |
| 0x4eb570 | loadMarkerBitmaps | 0.3 | DIFF, stop rule (3 spellings), first diff +7 | retail spills this and tag to the frame at entry (mov [esp+4],edx; mov [esp],eax), manager in edi; ours keeps this in esi; helper-inline spelling tried, "for" blocks inline expansion (warning) |
| 0x4eb630 | loadShape | 0.4 | DIFF 78.7%, stop rule | only difference: `name` lives in edi in retail, esi in ours (strlen scan operand), 5 B |
| 0x4eb7b0 | setVisible (slot 39) | 0.8 | EXACT (p2) | inline isVisible() gives the double setne |
| 0x4eb7e0 | onPreRender (slot 43) | 0.8 | EXACT (p2) | viewport set-up as SkinView::setupViewport, `RectF` filled with Point2F::set, RectI with the 4-int ctor |
| 0x4ebc54 | setMarker | 0.2 | EXACT (p2) | inline int-returning `differs3` of three `nearEq` (1e-12) |
| 0x4ebd6c | onRender (slot 30) | - | NOT WORKED (4904 B) | see below |
| 0x4ed094 | drawBox | 0.3 | EXACT (p3) | member (this unused), 8 Point3F filled with set(), file-level PointArray 0x720d08 |
| 0x4ed344/38c/3b4 | onMouseDown/Up/Dragged (54-56) | 0.7 | EXACT (p3) | dragged: n declared before d, member-wise copies |
| 0x4ed474 | onKeyRepeat (62) | 0.8 | EXACT (p3), twin code | the twin file GuiShapeView_g_4ed474.cpp is dropped from swaps |
| 0x4ed494 | onKeyDown (59) | 0.7 | EXACT (p3) | arrow keys step yaw/pitch by 0.1 (UP/DOWN pitch, LEFT/RIGHT yaw); case order RIGHT, LEFT, DOWN, UP; UP uses `+ -0.1f` |
| 0x4ed540 | setAngles(yaw, pitch) | 0.6 | EXACT (p3) | Borland pushes stack args left to right; yaw wrapped into 0..2pi (double compare), pitch clamped to 0..0.5 |
| 0x4ed5d8/67c | inspectRead/Write (11/12) | 0.8 | EXACT (p3) | |
| 0x4ed76c/814 | write/read (1/0) | 0.8 | EXACT (p3) | 4 dummy dwords, shapeName[0x51], autoRotate byte |
| 0x4ed8c4/8d0 | static ctor/dtor stubs of boxPoints | - | inside p3 | |
| 0x4edbb8 | becomeFirstResponder (61) | 0.7 | EXACT (p4) | returns the byte at +0x270 |

Counts: 20 written (ctor, onAdd, onRemove, loadMarkerBitmaps, loadShape, setVisible, onPreRender, setMarker, drawBox, 3 mouse, onKeyRepeat, onKeyDown,
setAngles, inspectRead, inspectWrite, write, read, becomeFirstResponder); 18 exact (17 in parts + the ctor), 0 functional, 2 DIFF, 1 big function NOT WORKED.

## Parts (gate: ALL CHECKS PASSED, 784 swaps, with the twin line dropped; one gate run)
```
recon/program/code/simGuiShapeView_p1.cpp 4ead94 6d8a60
recon/program/code/simGuiShapeView_p2.cpp 4eb7b0 6d8a7c
recon/program/code/simGuiShapeView_p3.cpp 4ed094
recon/program/code/simGuiShapeView_p4.cpp 4edbb8
```
Remove from tools/swaps.txt: `recon/twins/int/code/GuiShapeView_g_4ed474.cpp 4ed474` (p3 contains onKeyRepeat). Bytes in parts about 5,612 (p1 2,012, p2 1,468, p3 2,124 with the
two PointArray stubs, p4 8). p1 includes grdBlock.h, grdFile.h, simAction.h for the file's first literals .dtb .dtf .sae (C38); p2 relies on O3b (its compile
has a leading .sae).

## NOT WORKED
- onRender 0x4ebd6c (4904 B). Structure read from the decompile: getTopDialog test -> content control setUpdate; with an instance: TMat3F mat (identity, p = center,
  p.y -= camDist*dist), m_mul with RMat3F(EulerF(-pitch,0,-yaw)) (two m_AngleF_sincos), lightpos = p, inverse, Camera::setTWC inline (the 13-dword copies to
  camera+0x70/+0x3c), screen viewport RectI(offset, offset+extent), light->setPosition/setAim(normalised centre - lightpos), RenderContext setCamera/setPointArray(
  file-level 0x720d08 after reset)/setSurface/setLights/lock; sfc state calls through the function table (slots: 0x4c setHazeSource(8), 0x48 setShadeSource(1), 0x50 setAlphaSource(0),
  0x7c setFillMode(0), 0x58 setFillColor(0,-1), 0xac setZTest(3), four addVertex of a z=3.8e-6 quad over the control, 0x44 emitPoly, setZTest(1)); padInstance->render(context) when the byte at
  +0x250, instance->render(context); optional $GuiShapeView::DrawBBox (getBoolVariable) path: a bounding box from a virtual call on an object reached through
  instance+0x54 (unidentified), drawBox colour 0xea, then a sphere box with colour 0xec; marker: camera lock, TransformStack push of an identity matrix, inline
  transformProject of markerPos (fptr at camera+0x1b4/0x1b8), bitmap markerFrame of markerBma drawn with drawBitmap2d at the projected point when the vertex flag 0x20 is set; then
  clip rect offset-1..offset+extent+1, setHaze/Shade/Alpha/FillMode and renderChildControls. Not started: the draft would be a guess at about 150 lines with several unidentified inlines.
- Helper set 0x4eab3c-0x4eac2f (inline TS accessors), static stubs/templates 0x4ed8e0-0x4edb00 (Vector/TransformStack instances, the TS vtables at 0x6d8ab4-0x6d8b08 hold them).
  The compiler did not emit them from the shapeview draft, so they are the reason the p1..p4 runs cannot join into one part: p3's end 0x4ed8e0 and p4 are separated by 0x4ed8e0-0x4edbb7.

## Compiler notes (for BORLAND_QUIRKS through the lead)
- A `for` loop inside an inline function stops its expansion ("Functions containing for are not expanded inline"), so a helper-inline spelling cannot reproduce retail's spilled this/tag.
- Inline `Rect::set` forms: RectF with Point2F::set pairs (not RectF(f,f,f,f), not Point2F temps) gave the retail temp layout; RectI(0,0,ex,ey) with the 4-int ctor.
- `int differs(a,b){ return !(x&&y&&z); }` (int return) gives `test eax,eax`; a bool return gives `test al,al`, `!nearEq3()` gives sbb/neg.
- `isVisible()` expands to two setne/and pairs (setVisible exact); `flags.test(Visible)` gives one (onPreRender exact).
- Borland __fastcall member functions push stack args left to right: ebp+0xc is the FIRST float parameter.

## Layout request / header changes
- none needed. recon/include/guiShapeView_p.h is new (nothing includes it); vehCustController_p.h keeps its 708-byte stand-in (same class name inside namespace SimGui in another TU only).

## Lab proposals
none. (No script or string names $GuiShapeView::shape; if a run shows who sets it, it would confirm the "vehicle lab preview" guess for the class.)

## Files written
recon/include/guiShapeView_p.h, recon/program/code/simGuiShapeView.cpp (work draft, whole class except onRender), simGuiShapeView_p1..p4.cpp,
recon/program/tools_shapeview/{mkparts.py, vtry.py, v_*.txt}, this report. work/shapeview/swaps.txt holds the four lines and the dropped twin line.

```records
class_run:
  file: SimGui::GuiShapeView file (ctor, onAdd, onPreRender, mouse/key, persist; GuiVehicleView is the next file)
  retail_range: 0x4eab3c-0x4edc0f
  runs: shapeview 2026-11-27
  written: 20 of 42 (onRender, helper set and templates not written)
  exact_swapped: 17 (4 parts p1-p4)
  exact_waiting: 1 (constructor 0x4eac30: emits the vtables, C30)
  functional: 0
  diff: 2 (loadMarkerBitmaps 0x4eb570 register spill; loadShape 0x4eb630 name in edi, 78.7%)
  left: unwritten: onRender 0x4ebd6c (4904 B), helper set 0x4eab3c-0x4eac2f, templates and TS stubs 0x4ed8e0-0x4edb00, 10 thunks
  report: recon/notes/reports/shapeview_2026-11-27.md
blocker:
  file: simGuiShapeView.cpp
  exact_bytes_waiting: 356
  blocker_addr: 0x4eac30
  blocker: GuiShapeView::GuiShapeView (356 B)
  what_differs: nothing: exact, but a constructor emits the class vtables and the Responder thunks (C30) so it waits for the whole class (onRender, 63 slots)
  rounds_spent: 3
  source: shapeview report 2026-11-27
quirk:
  text: **Inline Rect/Point forms decide the temp layout (2026-11-27, shapeview).** GuiShapeView::onPreRender 0x4eb7e0: RectF filled with Point2F::set(x,y) pairs and RectI with the 4-int ctor reproduce retail's frame (1140 B exact); Point2F temps or the 4-float RectF ctor add copies. An int-returning inline `!(a&&b&&c)` gives `test eax,eax` where bool gives `test al,al` (setMarker 0x4ebc54). A `for` in an inline function blocks its expansion (warning), so retail's spilled this/tag in loadMarkerBitmaps 0x4eb570 is not reproducible that way.
  files: recon/program/code/simGuiShapeView.cpp
```
