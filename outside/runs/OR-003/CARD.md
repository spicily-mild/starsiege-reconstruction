# OR-003: `SaveGame::loadSlotFile` (one function keeps a 7.6 KB file out)

**Kind:** stuck function, register allocation. **File:** `runs/OR-003/code/SaveGame.cpp` (60 functions, retail 0x553650-0x5572ec;
59 are exact). **Goal:** 0x556b4c `SaveGame::loadSlotFile` (327 B) EXACT, every other function still EXACT/CALLS. Parts of the file are
already in the project's relink; 7,591 B more wait for this one function.

## The function
| address | size | name (guess) | conf. |
|---|---|---|---|
| 0x556b4c | 327 (328 with padding) | `SaveGame::loadSlotFile(SimManager *, int, const char *)` | 55 |

What it does (retail): checks the slot (0..3), clears two members of the slot's 8-byte entry at +0x170/+0x174 of the object,
finds an object (`findFvhObject`), opens a `FileRStream` on `vehicles\%s`, then if that fails on `training\%s`, reads the size,
allocates, reads the file into the entry, closes, and sets a flag byte of the object to 1. Callees by name: `findFvhObject`,
`FileRStream::FileRStream`, `open`, `getSize`, `read`, `close`, `~FileRStream`, and three runtime-library calls (probably `sprintf`
for the two paths and the allocation helpers).

## What differs
Register choice only. With `--diff loadSlotFile -S` (registers ignored) the function is identical. Retail keeps `this` in **ebx**
and the slot index in **esi**; ours gives `this` esi and the slot ebx, so every `[this + slot*8 + 0x174]` operand is mirrored
(`[ebx + esi*8 + 0x174]` in retail). The first difference is at +0xc (`mov ebx, ecx` here, `mov esi, ecx` in retail).
Borland ranks register variables by a weighted use count; which source form changes the weights is the open question.

## What was tried here (four rounds)
A reference to the slot's blob (`Blob &`), an early return, nested ifs, hoisted locals (two rounds); later eight more hand variants
and three rounds of an automatic permuter (random source rewrites); none moved the first difference. A second compiler
(C++Builder 3, bcc32 5.3) as an oracle: its form of this function is not in any 5.3 build either. So the source probably differs
in something other than spelling (a different statement, an extra or missing use of `this` or of the slot), or the function
changed after the first builds. Read the other 59 exact functions of the file for the class's habits.

## Ideas not yet tried
- An extra or a missing use of `slot` or `this` (a use count changes the ranking): e.g. an early `if` that re-reads the slot,
  the flag store through a member function, the slot index copied to a local of another type.
- The order of the two clears and of the `sprintf` paths; a `const char *` local for the format.

## Stop rule
Two rounds of variants that do not move the first difference: stop and report what you tried (RETURN.md).

## Commands
    python tools/check_run.py OR-003 --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE] --problems
    python tools/check_run.py OR-003 --exe ... --diff loadSlotFile          (and -S: identical)
    python tools/try_variants.py OR-003 runs/OR-003/code/SaveGame.cpp my_variants.txt --exe ... --show loadSlotFile
