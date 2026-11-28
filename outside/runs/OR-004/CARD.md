# OR-004: `SimGui::GuiHeadAnimate::onRender` (an inline call in the wrong registers)

**Kind:** stuck function, an inline. **File:** `runs/OR-004/code/simGuiHeadAnimate.cpp` (18 functions, retail 0x501e34-0x502c54;
17 are exact). **Goal:** 0x502418 `GuiHeadAnimate::onRender` (524 B) EXACT, every other function still EXACT/CALLS.

## The function
| address | size | name (guess) | conf. |
|---|---|---|---|
| 0x502418 | 524 | `SimGui::GuiHeadAnimate::onRender(GFXSurface *, Point2I, const Box2I &)` | 80 (vtable slot 30) |

What it does: calls the base's `onRender` (`SmackerCtrl::onRender`); while a clip plays and has reached its end frame it pauses,
picks a pause time `headRandom.getFloat(1.5f, 6.0f)` and the next clip `headRandom.getInt(4)` (0..3); without a clip it draws the
still or the picture bitmap; then the frame (`drawFrame`, 0x50262c). Callees: `SmackerCtrl::onRender`, the random generator
(0x645938, twice: in the getFloat and the getInt inline), `m_muludiv32`, two surface virtuals, `drawFrame`.
`headRandom` is the Tribes `Random` class of `m_random.h` (the project matched that file today; it is `runs/EXAMPLE`).

## What differs
The first difference is at +0xbd, in the inline `Random::getInt(max)`: retail keeps `max` in a **stack slot** ([ebp-0xc]) and the
random value in **edi**; ours puts the value in the slot and `max` in edi (`mov edi, esi` before the call here; retail moves the
call result `eax` to edi after it). The rest of the function is the same shape. The same pattern was seen in another function of
the game (a vehicle's mount-position code), not solved there either.

## What was tried here (three rounds)
Retail loads the constant 4 into esi before the call and stores it to [ebp-0xc] after it. Tried: four spellings of the inline's
body in the header, five as free inline functions, locals instead of the inline, a `const unsigned &` parameter, the `unsigned n = 4`
argument (the current text: the only one that gives retail's frame of 0x34), and an automatic permuter (no better candidate). The
class was a stand-in (`RandomGen`) then; with the Tribes `Random` class of today the first difference is the same.

## Ideas not yet tried
- The 1999 call may not be the inline at all: a call of `getInt(max)` with `max` coming from a member or a computed value, or
  `getInt(0, 3)` (the two-argument form) if the header has one: read `m_random.h` in your Tribes clone and in `include/`.
- The order of `pauseTime` and `nextClip`, or `nextClip` assigned through a local that is range-checked first.

## Stop rule
Two rounds of variants that do not move the first difference: stop and report what you tried (RETURN.md).

## Commands
    python tools/check_run.py OR-004 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE] --problems
    python tools/check_run.py OR-004 --exe ... --diff GuiHeadAnimate@onRender
    python tools/sources.py getInt Random
