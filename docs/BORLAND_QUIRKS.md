# Borland C++ 5.02 / ILINK32: behaviour observed in this project

The project's own reference for how the 1999 toolchain turns source into bytes. There is little public documentation of BC++ 5.0x
code generation, so every entry here was observed on the retail 1.000 exe or on objects built with `tools/bcc32`. Add an entry when
a construct is solved (plan §6a.8); give the evidence (file or address) so it can be re-checked. Started 2026-11-18 from
`HANDOFF_MATCHING.md` §8, the backport skill and `PROGRESS_LOG.md`; the log keeps the dated history.

## 1. Code generation (bcc32)
| # | Behaviour | Evidence |
|---|---|---|
| C1 | Functions are laid out in source order inside an object. | every swapped file; `tu_report.py` places by contiguity |
| C2 | A reference or pointer local is reloaded before every use. A temporary that is stored, while its target is then written through `this`, appears only for the spelling `T &r = (T &)member; (T &)member = v;`. | `ts_camera` getTOS (PROGRESS_LOG) |
| C3 | No dead-code removal: statements after a `return` are compiled. Code that Tribes later made unreachable shows up as extra bytes. | PROGRESS_LOG |
| C4 | `__FILE__` strings are part of `_DATA`, with the path as given on the command line: compile from the library folder as `code\<file>.cpp`. | trap 10; `calibrate.compile_at` |
| C5 | An empty function is 1 byte (`ret`); a short function can sit directly after another function's float constants. Function tables that merge these make them look absent. | trap 15; `ts_camera` (6 functions), `ts_CelAnimMesh::validateFace` |
| C6 | Equivalent C++ compiles differently (cast, temporary, statement order). Try spellings mechanically with `scripts/try_variants.py` instead of by hand. | `ts_camera`, `itrinstance` (getTOW spelling) |
| C7 | Calling convention is part of the 1999 source: `m_qsort` and `convertClassName` are not `__cdecl` in retail. | PROGRESS_LOG "1999 differences" |
| C8 | 1999 source difference, not a compiler effect: retail names an object's class with `typeid(*obj).name()` (push of the type descriptor, RTL 0x6a91a0 typeid lookup, 0x6a918f `type_info::name`) where the Tribes text calls the virtual `getClassName()`. When a DIFF shows these two calls, change the spelling and include `<typeinfo.h>`. | simTreeView, simBase 0x580a85, simGuiEditCtrl 0x5bb200 (PROGRESS_LOG B2) |
| C9 | A difference of one operand that is a member offset or an allocation size (`[reg+N]`, `add reg,N`, `push N` before `operator new`) is a class-layout difference, not a spelling: compare `scripts/sizeof_probe.py` with retail's size in `work/out1000/classes.csv` instead of trying variants. | B2: ts_partInstance, SimPlaceContainer, simdebris, simGuiComboBox, tedwindow |
| C10 | **Phantom stack space after a `char x[] = "..."` local.** The frame of a function with such a local can be larger than its locals (the array is placed as if it were hundreds of bytes long), and whether it happens depends on the code *before* the function in the same file, chaotically: deterministic for one input, unchanged by comment padding, file name or string-literal concatenation, but changed by removing unrelated `case` lines from the preceding function (toolPlugin: 6 cases no, 7 yes, 8-10 no/yes...). Probably stale compiler state. Retail shows it too (`ToolPlugin::FlistToolButtons` 0x5a17ac: frame 0x54, locals need 0x14). Our build shows it where retail does not (`tbarCallback` 0x5a0f18: ours 0x104, retail 0xc; the same function alone compiles to 0xc). Not reproducible from the source so far: park the file. | toolPlugin (seventh session), `scripts/try_variants.py` |
| C11 | **Dead `jmp` after an if-branch whose switch declares locals at switch scope.** `if (a) { switch { case X: T v; ...; return; } } else { ... }`: when a case declares a local without its own braces, Borland emits an unreachable `jmp` past the `else` after the branch, even when every case returns; the same branch without such declarations gets none. Braces around the case body (`case X: { T v; ... return; }`) remove it. Seen 2026-11-18 in simGuiTextEdit `onKeyDown` (retail 0x5bf26a: no dead jmp; the 1999 Ctrl-V case has its own block). Not the `return` or `default` spelling: `default: break/return`, an extra `return` and `break` all leave it. |
| C12 | **Where a local is declared changes register allocation.** Two pointers declared inside a doubly nested loop body (`const char *fn = ..., *result = ...;`) took registers ahead of the outer loop index; with the same two declared at function scope, the index went to a stack slot and the pointer got `ebp`, as retail (`PlayerManager::updateScores` 0x41c5e4: 56.7% -> 99.7%, same size). The order of function-scope declarations made no difference there. When a loop index is on the stack in retail but in a register in ours, try hoisting the inner block's locals. | E1 pilot, tenth session |
| C13 | **`strcmp` is inlined, `stricmp` is called.** With the calibrated flags `strcmp` compiles to an inline byte loop; a retail `call` to a compare function means another function (in retail 0x671af8, a case-insensitive compare in game code, between simTelnetPlugin and simTrigger: `stricmp` written in the source, guess 0.6). | E1 pilot |
| C14 | **Stack arguments of a register-convention function are pushed left to right.** this = eax, then edx, ecx; the remaining arguments are pushed in source order, so the LAST one is at `[ebp+8]` and `ret N` drops them. A constructor whose two stack arguments look swapped has its parameters in the other order (`PlayerSelectVehicleEvent(int, int, const void *data, int size)`: size at `[ebp+8]`). | E1 pilot, retail 0x4212c8 |
| C15 | **A statement that only names a parameter (`manager; ps;`, Tribes' way to silence "unused parameter") makes Borland spill that parameter to the stack.** Retail 1.000 pack/unpack functions have no such spill: the 1999 code did not have these statements (or left the parameters unnamed). Remove them when the frame is larger than retail's and the only difference is the spill. | PlayerAddEvent::pack 0x421928 |
| C16 | **`T *p = new T(args); use(p);` and `use(new T(args))` differ.** With the named local the constructor result goes through `eax` then the local's register (`jmp; mov eax, ebx; mov edx, eax`); passed directly it is moved once. Retail's event `post` functions have the named local. | PlayerSelectVehicleEvent::post 0x421370 |

## 2. What an object contains
| # | Behaviour | Evidence |
|---|---|---|
| O1 | Inline functions, template members, vtables and type descriptors are **communals** (Borland virtual segments, `COMDEF 0xB0`), one per name, in the object's own order. | `scripts/obj_externs.py`, `scripts/omf_communal.py` |
| O2 | A vtable communal is `[type descriptor][0][0][slot...]`: outside its fixups it is all zero. It cannot be located in retail by its bytes alone. | 2026-11-18: `@TS@RenderItem@3` (20 B) matched zero bytes after `terrainPlugin`'s data and the start of `SimCollideable`'s 192 B vtable |
| O3 | **An object whose `_DATA` nothing references has no `_DATA` in retail.** A string literal in a default argument of an inline function in a header (`ResourceTypeSimActionMap(const char *ext = ".sae")`, also `.dtb`, `.dtf`, `.bay`) goes into the `_DATA` of every object that includes the header, used or not (retail: 217 `.sae`, 160 `.dtf`, 148 `.dtb`, 8 `.bay` copies, all in objects with other data). Our objects whose whole `_DATA` has no fixup from their code or communals and no public (`scripts/obj_data.py --literal-only`): every one checked has no `_DATA` in retail (its vtables follow the previous file's data directly), and no swapped-in file is such an object. Every literal-only block retail keeps is referenced (simGuiTextList 0x6f98f0: `""` at +5, read via 0x6f98f5; Starsiege GUI 0x6ce6f0) or holds a public (simGuiDelegate 0x6f670c). Our bcc32 5.02 + ILINK32 keep such a segment, so swapping such a file shifts all data after it by that length: a compiler-release or linker difference (T1). Ruled out: precompiled headers, one bcc32 call for many files, `-d`/`-d-`, a different include path. **Modelled since 2026-11-18 (owner's decision):** the delinker links such a swapped object from a copy without that segment (`omf_communal.strip_unreferenced_data`, copy in `work/m4/o3/`, one `O3:` line per file in `work/m4/prep.log`); 15 files came in that way. | `PROGRESS_LOG.md`, eighth-session entries; `scripts/obj_data.py --literal-only` |

## 3. Linking (ILINK32, linker version 2.25 in the PE header)
| # | Behaviour | Evidence |
|---|---|---|
| L1 | Objects are laid out in link order in every segment class; a file's code position fixes its data and BSS position. | the relink; `tools/swaps.txt` |
| L2 | A communal is laid out with the **first** object in link order that defines it, right after that object's code (functions) or data (vtables), dword-aligned. | trap 18; `simGuiConsolePlugin` +52 B |
| L3 | An object that nothing references is **left out silently** (no message), and everything after it moves. How the 1999 link kept such code is open. | trap 17; `shellOpenPlugin`, -1,884 B |
| L4 | Fixups are processed in object order, which sets the order of `.reloc` entries: real objects reproduce retail's order, delinked blocks do not. | `scripts/reloc_pages.py`, `DELINK.md` |
| L5 | The output has uninitialised bytes (541-byte mask): compare with the mask, never by raw hash. | `TOOLCHAIN.md` |
| L6 | Objects after `c0w32.obj+` on the command line are dropped: always use a response file. Long object names past a total limit misorder objects: keep names short. The export name must equal the output file name. | traps 1, 9 |
| L7 | An `EXTDEF` between `COMDEF` records crashes ILINK32: a dropped communal stays as a zero-length placeholder. | `scripts/omf_communal.py` |
| L8 | A record of 32,768 bytes or more makes ILINK32 stop with `Error processing module X.OBJ` and no other message. The delinker writes EXTDEF and PUBDEF records of at most about 1,000 bytes. | eighth session: `g00.obj`'s single EXTDEF reached 32,903 B when simGuiArrayCtrl added 15 names; `scripts/delink.py` |

## 4. Toolchain history seen in the builds
| # | Observation | Evidence |
|---|---|---|
| T1 | Retail 1.000, the demo, the Aug 1998 and Oct 26 1998 builds carry the runtime banner `Borland C++ - Copyright 1996 Borland Intl.`; the Sep 18, Oct 7, Nov 12, Dec 10 1998 and Jan 8 1999 builds carry `Copyright 1998`. Code in the 1998-runtime builds may come from a different compiler release, so byte comparisons with them are weaker evidence than with retail. Not yet investigated further. | `python3 -I scripts/pe_triage.py data/builds` (2026-11-18) |

## 5. Open questions
- L3: what kept unreferenced code in the 1999 link (library extraction order, a different linker option, or references we do not model).
- O3: which 1999 tool left an unreferenced `_DATA` out (compiler release or linker); the relink models the result.
- The `.reloc` order rule for the delinked remainder (L4): solved in practice for pages fully inside recon files.
- x87 stack order, register choice and `switch` jump-table layout for code with no Tribes source: no cases solved yet (plan §6).
