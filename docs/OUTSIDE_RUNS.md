# Outside runs (our side)

Runs that outside contributors attempt on their own and send back for our confirmation, on the model of f3decomp.com (the Fallout 3
decompilation: contributors bring their own game copy and compiler; the repository holds source, headers, a unit list, a function
index and a checker that requires every function byte-identical at its original address; work is claimed from a to-do list; a pull
request is reviewed; no game files and no disassembly are ever published).

## Owner decisions (2026-11-28, also in CLAUDE.md under the recon/ rule)
- A **private, invite-only GitHub repository**. We only prepare it as a local folder; **the owner pushes it himself**. We never push,
  create a repository, or run `gh` for it.
- It may hold: `recon/include` (our headers, the Tribes header copies with retail changes included), the recon files each run needs,
  our own tools (adapted), task cards, docs that explain the method.
- It never holds: the exe or any bytes copied from it, a compiler, disassembly listings or dumps (`work/*.asm`, Ghidra exports,
  `retdis.py` output; a one-instruction evidence comment inside a recon file is fine), anything from `data/`, `work/` or `tribes/`
  (contributors clone TribesRebirth themselves at 1105fd0890c19c13f816b91e51b9cf0658ffc63c), anything of the three other projects or
  the exchange, or personal data of the owner (no name, no e-mail: the package's commits use `Starsiege reconstruction <noreply@invalid>`).
- Returned work: the contributor gives permission to use it in this project; **the licence is to be decided by the owner** before
  anything is published (no licence is written into the package).
- First package (2026-11-28): a pilot of five runs, two Tribes back-ports and three stuck single functions, plus a solved example.

## The package
- Built by `python3 -I scripts/outside_package.py [--out DIR] [--runs ...]` into `../starsiege_outside` (beside the repo; it must not
  exist). Inputs: `outside/MANIFEST` (template files), `tables/outside_runs.csv` (one row per run), `outside/runs/<id>/CARD.md`
  (by hand) and `hints.json` (goal, range, names of functions without a recon file). Per run it writes `CARD.md`, `functions.json`
  (made from our compile and `tu_report.py`, or from the retail tables for a back-port) and, for a stuck function or the example,
  `code/<file>.cpp` = the current recon file. A back-port gets no source: the card names the Tribes file to copy.
- Refusals (printed): sources under `data/`, `work/`, `tribes/` or outside the repo; `.exe .dll .obj .lib .pdb .ilk .res .bin`; a NUL
  byte; a disassembly-listing line; a hex dump; the owner's git e-mail, git name or home path (read at run time, written nowhere).
  The finished folder is scanned again, every copy is read back and compared by sha256, and the one commit's identity is checked.
  `--selftest` plants one file per rule (11 of 11 refused, a clean header accepted).
- Contributor tools (`outside/tools/`, our code adapted from port_file/tu_report/funcdiff/calibrate/try_variants/sources):
  `check_run.py` (exe hash check, compile with `calibrate.BASE` and the pipeline's include order and `code\NAME.cpp` path, place
  by functions.json symbol / guessed name / bytes in range / contiguity / order, EXACT/CALLS/DIFF with the first difference
  disassembled from the contributor's exe; `--diff SYM [-s|-S|--slots]`), `try_variants.py`, `sources.py`, `sslib.py`.
- Gate of check_run (2026-11-28; `scripts/probes/outside_gate.py PKG_CLONE`): the score is in check_run.py's docstring.
  Known limits: the type descriptor and the this-adjusting thunks of a class are not compared (communals); a relocation is a
  wildcard, so a wrong callee or cast can read EXACT (`funcdiff.py`'s XT check and the relink catch it here); `order` placement
  is a guess.

## When a run comes back
1. **Take it in as data:** the return (a checkout of the contributor's branch, a folder, or the one .cpp) goes under
   `data/outside_returns/<id>/<handle>/` (untrusted data; no build tool or script from the contributor is run). Check that the
   statement is there (RETURN.md: own legal copy, permission, handle) and that nothing of the game came with it.
   `python3 -I scripts/outside_intake.py <id> --from DIR [--handle NAME]` (written 2026-11-28 beside this package; read its
   docstring) compares the return with the package we built, sorts each changed file (the run's file; a header diff for the
   `headers` owner; notes; what is never taken) and refuses what may not come in.
2. **Copy into recon/** with a read-back check (`outside_intake.py ... --apply`, or by hand with the `verified-copy` skill): a stuck
   function replaces `recon/<lib>/code/<file>.cpp`; a back-port is new at the `recon_file` path of its row. Header changes go to the
   `headers` owner as a change request with the contributor's reasons; never applied unread.
3. `.venv/bin/python -I scripts/port_file.py NAME` (must agree with the contributor's check_run output), then `--apply`, then
   `tools/check_state --full`: **only ALL CHECKS PASSED confirms a run**. A function that is exact but breaks the relink stays open;
   answer the contributor with what failed (relink_triage.py's verdict in words, no disassembly).
4. **Record:** `tables/outside_runs.csv` (state `confirmed` or `rejected`, contributor handle, returned_date, confirmed_commit),
   `docs/PROGRESS_LOG.md` (credit by handle), `tables/class_runs.csv` / `tables/blockers.csv` rows as for our own runs,
   `tables/placeholder_names.csv` and `tables/differences_1999.csv` as usual (guessed names marked as guesses), `docs/STATUS.md`.
   Commit both repos (main repo; recon/ private as always).
5. **Update the package** for the next contributor: the run's state in the package README table, a new package build for new runs.

## What we never accept
- A change that alters retail behaviour (a fix, an optimisation, a removed bug): `docs/AFTER_RECONSTRUCTION.md` collects those for later.
- Any game file, bytes or data copied from the exe, disassembly listings, a compiler or its files, or anything from a build we do not
  target. A result made against another exe (hash) is not looked at.
- Work without the permission statement.

## Open questions for the owner
1. The licence of the project (and so of returned work): to be decided before anything is published.
2. Going public later (a public repository, as f3decomp is): what then may be in it (our headers derive from Tribes headers).
3. Where contributors are found and who invites them (the owner pushes and invites; we prepare packages).
