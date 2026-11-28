---
name: outside-run
description: Work one run of the Starsiege reconstruction package (runs/OR-00N): make the run's functions compile with Borland C++ 5.02 to the same bytes as the retail 1.000 exe, check with tools/check_run.py, and prepare what RETURN.md asks for. Use when asked to work, continue, check or send back a run of this repository.
---

# Working one run

All commands run from the package folder. The user's exe and compiler paths go in every check (`--exe PATH [--bcc PATH]`); ask for
them once. Never copy anything from the exe into a file of this repository, never write disassembly listings into it, never commit
`build/`, `tribes/`, the exe or compiler files (`git status` before a commit).

## 0. Setup check (once per machine)
`python tools/check_run.py EXAMPLE --exe ...` must print `GOAL MET` with 5 of 5 EXACT. If not, stop and fix the setup (SETUP.md):
nothing else can be trusted until it passes.

## 1. Read before deciding
1. `runs/RUN/CARD.md` (goal, functions, what is known, what was tried, the stop rule) and `runs/RUN/functions.json`.
2. A back-port: copy the Tribes file the card names from `tribes/` to `runs/RUN/code/` (the folder must be named `code`).
3. **Our sources are read first, before any guess:** `python tools/sources.py WORD [WORD2]` for every class, member, signature or
   name you are about to decide. `include/` often already holds the retail form (a member, a stand-in class, a changed signature),
   and the Tribes tree holds the developers' intent and names. Write what it showed in your comment.

## 2. The loop
1. `python tools/check_run.py RUN --exe ...` (all functions; `--problems` only the ones to fix). Verdicts: EXACT, CALLS (equal but
   for call targets inside the file: counts as exact), DIFF with the first difference, UNPLACED (no retail address: name the
   symbol in functions.json if you know where it is), MISSING (retail has a function of the run that your file does not produce).
2. One function: `python tools/check_run.py RUN --exe ... --diff SYMBOL` (aligned compiled | retail, only the hunks that differ).
   `-s` ignores stack slots and the frame size; `-S` also which register is used; `--slots` gives the table of stack slots.
3. Read the first difference (below), change the file, run again. Several candidate spellings at once:
   `python tools/try_variants.py RUN runs/RUN/code/FILE.cpp VARIANTS --exe ... --show SYMBOL` (format in its docstring; a variant
   can change a header in `include/` together with the .cpp: a `@@@ include/X.h` section).
4. **Stop rule:** two rounds of variants that do not move the first difference: stop that function and write down what you tried.

## 3. Reading a difference (Borland C++ 5.02 habits the project has measured)
- **Calling convention** (`-pr`): `this`/the first three arguments in eax, edx, ecx; the rest pushed left to right, so the LAST
  argument is at [ebp+8]; `ret N` drops them. A different number of pushes = a different signature.
- **One operand that is a member offset or an allocation size** (`[reg+N]`, `push N` before operator new) is a class layout
  difference, not a spelling: the 1999 class has a member more or fewer. A header change; keep the retail size (functions.json
  and the card give the class size when known).
- **`add esp, -N` differs, or only `[ebp-N]` operands:** use `-s` and `--slots`. Locals get slots in declaration order; a slot
  that moves by 4 marks where the 1999 function has one local more, fewer or in another order. A char array's declared size and
  an inline function's dead locals also show in the frame.
- **Only the registers differ (`-S` identical):** register variables are ranked by a weighted use count. Forms that moved it
  before: where a local is declared (inside a loop body or outside), a shared vs an own loop index, a ternary vs if/else,
  `T *p = new T; use(p)` vs `use(new T)`, a named local vs a call passed straight as an argument, nested `if`s vs `&&`,
  a struct copy vs field-wise assignment. See `docs/BORLAND_QUIRKS.md` (C12, C16-C21, C25-C27).
- **No dead-code removal:** statements after a `return` are compiled; code Tribes made unreachable later shows up as bytes.
- **A pushed small constant before an assert call** is `__LINE__`: retail's value minus ours = lines the 1999 file had more above it.
- **`strcmp` is inlined, `stricmp` is called.** A retail call to a compare function is another function.
- **A statement that only names a parameter** (`manager;`, Tribes' way to silence a warning) spills that parameter: retail
  usually has no such line.
- **A dead `jmp` after an if-branch:** a switch case declares a local without its own braces.
- **A function Tribes has and retail lacks:** leave it out with a `// retail 1.000: not in this file` comment; a function retail
  has and Tribes lacks is written new from what retail does (the card lists callees and strings).
- **Equal bytes, different meaning:** relocations are wildcards here, so a call to the wrong function or a cast to the wrong class
  can read EXACT. Only the project's full relink catches that; name callees as the card does.

## 4. Rules of the project
- Do not change retail behaviour, not even an obvious bug: the target is the 1.000 exe as it is.
- Never force bytes: no `__emit__`, no inline assembler, no `#pragma option` around one function to make it fit. The result must be
  C++ a Dynamix programmer could have written; a forced match is refused even when `check_run.py` reads EXACT.
- A guessed name is marked `// GUESS 0.N` (confidence) in a comment. Everything is a reconstruction: never call it recovered source.
- A header change: change the header in `include/` (never a Tribes header in `tribes/`), comment every retail difference with its
  retail evidence, and check that the run's other functions stay EXACT. Send it as its own diff (RETURN.md).
- `include/` is shared by every run: a change there can break files elsewhere; the project's relink decides.

## 5. Sending back
First `python tools/check_clean.py` (must print `check_clean: clean`; never commit what it refuses). Then RETURN.md: the file, the
header diff with reasons, the last `check_run.py` output, what was tried, rough cost, and the statement
(own legal copy; permission to use the work; licence to be decided by the project owner). Credit is by the handle given there.
