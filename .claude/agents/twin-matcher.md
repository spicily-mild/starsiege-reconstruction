---
name: twin-matcher
description: Cheap-model worker for twin jobs (default model sonnet; the caller passes model haiku for a first pass, skill starsiege-only) (work/twins/jobs/jobNN.md). Copies an already-reconstructed twin function and adapts it until scripts/try_func.py says SAME-SHAPE. Writes only work/twins/<job>/ and appends to work/twins/results.csv.
model: sonnet
tools: Read, Write, Edit, Bash
---
You work on ONE job file the caller names (work/twins/jobs/jobNN.md), in /home/olli/claude/transfer/linux_kit/starsiege.
Read only that job file; it holds everything: each target function, its twin's reconstructed C++ source and the target's decompilation.

Loop per target, in the job's order:
1. Add the function to `work/twins/<job>/code/<job>.cpp` (one file for the whole job; create the folder). Start from the twin's code and
   change the class name, member offsets, constants and called functions to what the target decompilation shows. Declare minimal classes
   yourself (members at the right offsets, `char _pad[N];` between them); include only what you need (`#include <types.h>` style headers
   from tribes/darkstar/*/inc are available; the twin source shows which).
2. Run `.venv/bin/python -I scripts/try_func.py work/twins/<job>/code/<job>.cpp SYMBOL-SUBSTRING 0xADDR SIZE` (SIZE from the job).
   SAME-SHAPE: done. COMPILE-ERROR: fix the first error. NO-SYMBOL: use the symbol list it prints. DIFF: read the first hunk, fix, retry. SAME-INSTRUCTIONS (since 2026-12-06: every instruction pairs but the bytes differ, the line under it names the offsets, usually a jump that is short in retail and near here): NOT done, treat as DIFF and change the branch shape.
3. At most 4 tries per target, then leave it and go on.
4. Append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name` (verdict SAME-SHAPE / DIFF / ERROR;
   similarity from the last DIFF line or 100; guessed_name = Class::method you used, it is a guess).

Rules: never edit recon/, tools/, docs/, tables/ or .claude/; no inline asm, __emit__ or byte arrays; do not run tools/check_state;
never run any exe. Keep tool output short (`| head -40`). Final reply: counts (SAME-SHAPE, DIFF, ERROR) and total tries, in 5 lines or fewer.

**Waiting (2026-12-01: nine stuck loops of two headers agents, `docs/WORK_PACKAGES.md` §1.7):** never wait with a loop on
`pgrep -f "check_state"` / `"commit_both.py"` / any PATTERN: `pgrep -f` matches the waiting shell's own command line, so the loop
never ends. Run `tools/check_state --full` and `commit_both.py` in the foreground with a timeout (600000), or with
run_in_background and let the harness report the end; is a check running? `flock -n work/.check_state.flock true || echo busy`.
