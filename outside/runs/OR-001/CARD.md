# OR-001: back-port `simGuiBulletSimpleText.cpp` (Tribes) to its Starsiege 1.000 form

**Kind:** Tribes back-port. **Retail range:** 0x4be558-0x4be860 (776 B). **Goal:** the five functions below EXACT (or CALLS)
in `tools/check_run.py OR-001`.

## Start from
Your Tribes clone: `tribes/darkstar/SimGui/code/simGuiBulletSimpleText.cpp` (header `tribes/darkstar/SimGui/inc/simGuiBulletSimpleText.h`).
Copy the .cpp to `runs/OR-001/code/simGuiBulletSimpleText.cpp` and work there. As it is, it does not compile against our headers:
`'drawCircle2d_f' is not a member of 'GFXSurface'` in `onRender` (no header of the 1999 engine has that function).

## The retail functions (names are guesses with a confidence 0-100)
| address | size | name (guess) | conf. | evidence |
|---|---|---|---|---|
| 0x4be558 | 40 | `SimGui::BulletSimpleText::BulletSimpleText` | 60 | calls `SimpleText::SimpleText`, clears the dword at +0x2e0; the Tribes file begins with its constructor, so this is probably the file's first function |
| 0x4be580 | 172 | `~BulletSimpleText` | 70 | vtable slot 7 (the destructor slot); calls `ResourceManager::unlock` four times, then `Control::~Control`, then the delete helper |
| 0x4be62c | 104 | `onAdd` | 70 | slot 13; calls `SimpleText::onAdd`, then `SimResource::loadByTag` (a bitmap by its tag), then `ResourceManager::unlock`. **Tribes has no onAdd here** |
| 0x4be694 | 240 | `onRender` | 70 | slot 30; two virtual calls through the surface (vtable offsets 0x14 and 0x24), then `Control::renderChildControls` |
| 0x4be784 | 48 | `resize` (or onResize) | 40 | slot 32; calls `Control::resize` |
| 0x4be7b4 | 108 | type descriptor | 90 | RTTI of the class (data in the code segment): the compiler writes it, `check_run` does not compare it |
| 0x4be820-0x4be858 | 8 x 8 | thunks | - | `add eax,-N; jmp` to a base's virtual: made by the compiler for the second base, not compared |

## What is known
- **Class:** retail RTTI `SimGui::BulletSimpleText`, 740 B (0x2e4), base `SimGui::SimpleText` at 0 (0x2e0 B): ONE dword more than
  its base. The Tribes header has three members (`iBulletSize`, `iBulletSpacing`, `iBulletType`, 0x2ec B): retail 1.000 differs.
  Our headers already declare a stand-in for the class in `include/debriefDelegate_p.h` (one member `bulletSize` at +0x2e0, a
  guess) because the debriefing screen creates these controls: `python tools/sources.py BulletSimpleText`.
- The destructor unlocks four resources: the 1999 class (or its base chain) holds resource handles whose destructors run here;
  read `include/` for `SimpleText` (and `Control`) before adding members: the retail size leaves room for one dword only.
- `onAdd` loads a bitmap by tag: the 1999 bullet is drawn from a bitmap, not with `drawCircle2d_f`.
- Not in retail's range: Tribes' `inspectRead`, `inspectWrite`, `read`, `write` (and the persistence they imply). Leave out what
  retail does not have (comment it `// retail 1.000: ...`); do not add anything retail lacks.
- 0x4be860 (the next function) belongs to another class.

## What was tried here
Only a trial compile with the drawing line removed: then only the 7-byte getters placed. The file has not been worked.

## Stop rule
Two rounds of variants that do not move the first difference of a function: stop that function, report what you tried (RETURN.md).
A function that is exact is worth sending even when others are not.

## Commands
    python tools/check_run.py OR-001 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE]
    python tools/check_run.py OR-001 --exe ... --diff onRender [-s|-S|--slots]
    python tools/sources.py SimpleText
