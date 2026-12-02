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
- **2026-12-02 (owner: "Its time to put our work on github.com"; answer "All" to four points):** GitHub means this package only, private,
  pushed by the owner, no licence written yet. The package was rebuilt fresh that day before its first push (commit ebf3a10, 257 files):
  the two back-ports OR-001 and OR-002 were finished in the project on 2026-12-01 and are withdrawn (`done_here`); it holds the three
  stuck functions OR-003 to OR-005 and the example. The build of 2026-11-28 is kept beside it as `starsiege_outside_old_20261128`.

## The package
- Built by `python3 -I scripts/outside_package.py [--out DIR] [--runs ...]` into `../starsiege_outside` (beside the repo; it must not
  exist). Inputs: `outside/MANIFEST` (template files), `tables/outside_runs.csv` (one row per run), `outside/runs/<id>/CARD.md`
  (by hand) and `hints.json` (goal, range, names of functions without a recon file). Per run it writes `CARD.md`, `functions.json`
  (made from our compile and `tu_report.py`, or from the retail tables for a back-port) and, for a stuck function or the example,
  `code/<file>.cpp` = the current recon file. A back-port gets no source: the card names the Tribes file to copy.
- Refusals (printed): sources under `data/`, `work/`, `tribes/` or outside the repo; `.exe .dll .obj .lib .pdb .ilk .res .bin`; a NUL
  byte; a disassembly-listing line (ONE rule for both directions, `outside/tools/check_clean.py`: the bare form, objdump, Ghidra,
  IDA, behind a comment mark; an address with prose after it passes); a hex dump; the owner's identity. Identity = the git e-mail and
  name, the part of an e-mail before the @, the home path, and every value of the LOCAL git config key `outside.forbid` (set
  2026-11-28 to the account e-mail, which is not the git one; `git config --local --add outside.forbid STRING` for another; it lives
  in `.git/config`, never committed or packaged). The finished folder is scanned again (symbolic links refused), every copy is read
  back and compared by sha256, and the commit's identity and UTC time zone are checked. `--selftest`: 16 of 16 refused.
- The README's table of runs is generated from `tables/outside_runs.csv` and each card's title line: change a state in the table,
  run `--update`, and the README follows. `outside/github/` holds the claim-issue and pull-request forms (`.github/` in the package).
- Contributor tools (`outside/tools/`, our code adapted from port_file/tu_report/funcdiff/calibrate/try_variants/sources):
  `check_run.py` (exe hash check, compile with `calibrate.BASE` and the pipeline's include order and `code\NAME.cpp` path, place
  by functions.json symbol / guessed name / bytes in range / contiguity / order, EXACT/CALLS/DIFF with the first difference
  disassembled from the contributor's exe; `--diff SYM [-s|-S|--slots]`), `try_variants.py`, `sources.py`, `sslib.py`, and
  `check_clean.py` (the refusal rules on the contributor's side, before a commit or pull request; RETURN.md asks for its last line).
- Gate of check_run (2026-11-28; `scripts/probes/outside_gate.py PKG_CLONE`): the score is in check_run.py's docstring.
  Known limits: the type descriptor and the this-adjusting thunks of a class are not compared (communals); a relocation is a
  wildcard, so a wrong callee or cast can read EXACT (`funcdiff.py`'s XT check and the relink catch it here); `order` placement
  is a guess.

## Owner's steps (plain words, exact commands)
The package folder is `/home/olli/claude/transfer/linux_kit/starsiege_outside` (beside this repo). It is a finished git repository with
one commit; nothing in its files names you, and its commits are by `Starsiege reconstruction <noreply@invalid>`. Only you push it.

**A. Put it on GitHub (once).**
1. On github.com: the `+` at the top right, *New repository*. Name it (for example `starsiege-outside`), choose **Private**, and add
   **nothing** (no README, no .gitignore, no licence: the folder has the first two, and the licence is not decided yet). *Create*.
2. In a WSL terminal:

       cd /home/olli/claude/transfer/linux_kit/starsiege_outside
       git log --format='%an <%ae>'            # must show only: Starsiege reconstruction <noreply@invalid>
       python3 -I tools/check_clean.py         # must end with: check_clean: clean
       git remote add origin https://github.com/YOUR-ACCOUNT/starsiege-outside.git
       git push -u origin main

   GitHub asks you to log in (a personal access token, or `gh auth login` if you use the GitHub CLI: your choice; we never run it).
   GitHub will show your account as the repository's owner and as the one who pushed; the files and commits stay neutral.
3. *Settings*, *General*, *Features*: keep **Issues** on (claims arrive there).

**B. Invite people.** *Settings*, *Collaborators*, *Add people*, their GitHub handle; they accept the invitation. On a personal
account every collaborator can also push; the README asks them to work on a branch `OR-00N-<handle>` and open a pull request.
(Branch protection for a private repository may need a paid plan or an organization on GitHub; not needed for a pilot: nothing on
GitHub is trusted until we confirm it here.)

**C. A claim arrives** as an issue named like `OR-003: claim`. Answer it (for example "ok, it is yours") and tell us
"OR-003 claimed by HANDLE": we set the row of `tables/outside_runs.csv` to `claimed`.

**D. Returned work arrives** as a pull request (number N), or as a patch file attached to an issue. Do not merge it yet. Hand it to us:
- a pull request:

       cd /home/olli/claude/transfer/linux_kit/starsiege_outside
       git fetch origin pull/N/head:return-N
       git clone -q --branch return-N . /home/olli/claude/transfer/linux_kit/starsiege/data/outside_returns/OR-003/HANDLE

- a patch file (save it anywhere, e.g. your Downloads folder):

       git clone -q /home/olli/claude/transfer/linux_kit/starsiege_outside /home/olli/claude/transfer/linux_kit/starsiege/data/outside_returns/OR-003/HANDLE
       git -C /home/olli/claude/transfer/linux_kit/starsiege/data/outside_returns/OR-003/HANDLE apply /path/to/the.patch

Then tell us: "OR-003 is back from HANDLE (pull request N), in data/outside_returns/OR-003/HANDLE". We take it in as untrusted
data (nothing of theirs is run), check it, put it into recon/, and run the full relink.

**E. Our answer.** We tell you **confirmed** (the full relink passed: you merge the pull request on GitHub, or close it with a
thank-you, and the contributor is credited by handle) or **not yet** with what failed in plain words (you paste it into the pull
request; the run stays open).

**F. A change to the package after you pushed** (a new run, a corrected card, a run's state in the README table) is ONE more commit
on top, made by us with `python3 -I scripts/outside_package.py --update` (neutral identity, time zone UTC), for you to push:

       git -C /home/olli/claude/transfer/linux_kit/starsiege_outside pull          # first: bring merged returns down from GitHub
       # tell us "update the package"; we run the builder with --update and tell you what it wrote and what it kept
       git -C /home/olli/claude/transfer/linux_kit/starsiege_outside push

   A file that a contributor's commit changed (a merged return) is never overwritten by the update: it is listed as KEPT. Never
   rebuild the folder from nothing after the first push: a fresh build has a new first commit and GitHub would refuse it.

**G. Before every push**, in the package folder: `python3 -I tools/check_clean.py` must end with `check_clean: clean`, and
`git log --format='%an <%ae> %ad' | sort -u` must show only the neutral identity with `+0000` (and the contributors' own commits
that you merged).

## When a run comes back
1. **Take it in as data:** the return (a checkout of the contributor's branch, a folder, or the one .cpp) goes under
   `data/outside_returns/<id>/<handle>/` (untrusted data; no build tool or script from the contributor is run). Check that the
   statement is there (RETURN.md: own legal copy, permission, handle) and that nothing of the game came with it.
   `python3 -I scripts/outside_intake.py <id> --from DIR [--handle NAME]` (written 2026-11-28 beside this package; read its
   docstring) compares the return with the package we built, sorts each changed file (the run's file; a header diff for the
   `headers` owner; notes; what is never taken), refuses what may not come in (the package's own rules; symbolic links are never
   followed) and FLAGs forced bytes in the run file (`__emit__`, inline assembler, a `#pragma option`, an #include outside the
   include path): a function matched that way is a copy of the exe, not a reconstruction, and is not accepted.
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
- Bytes forced with `__emit__`, inline assembler or a per-function `#pragma` (README rule 5; `check_run.py` names them, intake flags them).
- A change that alters retail behaviour (a fix, an optimisation, a removed bug): `docs/AFTER_RECONSTRUCTION.md` collects those for later.
- Any game file, bytes or data copied from the exe, disassembly listings, a compiler or its files, or anything from a build we do not
  target. A result made against another exe (hash) is not looked at.
- Work without the permission statement.

## Open questions for the owner
1. The licence of the project (and so of returned work): to be decided before anything is published.
2. Going public later (a public repository, as f3decomp is): what then may be in it (our headers derive from Tribes headers).
3. Where contributors are found and who invites them (the owner pushes and invites; we prepare packages).
