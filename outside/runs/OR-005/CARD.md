# OR-005: `SimGui::GuiCellList::onRender` (a stack slot too many)

**Kind:** stuck function, stack frame. **File:** `runs/OR-005/code/guiCellList.cpp` (14 functions, retail 0x4e7134-0x4e78d0;
13 are exact). **Goal:** 0x4e75b4 `GuiCellList::onRender` (236 B with padding) EXACT, every other function still EXACT/CALLS.
The file has a second open item that is NOT part of this run: `GuiCellList::write`/`read` (0x4e7718, 140 B) are exact but wait on
a stand-in name on the project's side (a twin class's name must change); the project fixes that itself. So onRender is the one
code difference, but its exactness alone does not put the whole file into the relink.

## The function
| address | size | name (guess) | conf. |
|---|---|---|---|
| 0x4e75b4 | 236 | `SimGui::GuiCellList::onRender(GFXSurface *, Point2I, const Box2I &)` | 20 (vtable slot 30, the onRender slot of every control) |

What it does: when there are cells, computes the first and last visible cell from the update rectangle (horizontal or vertical,
divided by the cell size), clamps them, and calls the virtual `onRenderCell(sfc, index, at)` (slot 67, 0x4e76a0) for each.

## What differs
Ours is 246 B, retail 235 B; the frame is 0x14 here and 0x10 in retail. Retail keeps the `updateRect` pointer in **ecx** for the
whole first block, and only `this` and `first` in registers (`last` lives in [ebp-8]); retail also divides by the member directly
(`idiv dword ptr [ebx+0x2e0]`). Ours caches `cellSize.x` in edi and spills ecx (`updateRect`) to the stack, which costs the extra
slot. `--diff onRender --slots` shows every slot shifted by 4 from the second one on. Start with `--diff ... -s` (stack slots ignored).

## What was tried here (two rounds and an automatic permuter)
Six spellings: `+1` inside the branches, `last++`, `1 + ...`, locals set to zero first, x0/x1 temporaries, `at.x +=`; three
rounds of an automatic permuter (random source rewrites). None moved the first difference.

## Ideas not yet tried
- `const Box2I &r = updateRect;` or reading `updateRect.fMin`/`fMax` into Point2I locals: what keeps ecx live is the reference.
- The 1999 code may compute `last` from `first` (`last = first + extent / cellSize`), or test `horizontal` once into a local.
- A different type for `first`/`last` (`Int32` vs `int` is the same; `unsigned` is not).

## Stop rule
Two rounds of variants that do not move the first difference: stop and report what you tried (RETURN.md).

## Commands
    python tools/check_run.py OR-005 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE] --problems
    python tools/check_run.py OR-005 --exe ... --diff GuiCellList@onRender -s
    python tools/check_run.py OR-005 --exe ... --diff GuiCellList@onRender --slots
