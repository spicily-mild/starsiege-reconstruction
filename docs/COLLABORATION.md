# Working with the other Starsiege projects: the operating manual (2026-11-19; four projects since 2026-11-21; revised 2026-11-22 and 2026-11-23)

One page for any agent of the four projects (and the owner) that needs to work with the others. The reasons, the review and the
history are in `THREE_PROJECTS.md`; this page is what to do. It is exported to all (`from_reconstruction/both/docs/`).

## 1. The four projects (all in WSL on the same Windows 11 PC, one owner, one token limit)
| project | folder | owns | exe version it speaks |
|---|---|---|---|
| reconstruction | `/home/olli/claude/transfer/linux_kit/starsiege` (+ `recon/`, public as branch `recon` since 2026-12-03) | what the exe contains: functions, names, classes, tables, formats, builds, patches; the byte-matching rebuild | retail 1.000 |
| scripting | `/home/olli/claude/starsiege-scripting/starsiege` | the `.cs` language as a writer meets it, checkers, skills, tutorials, the in-game test map | 1.004 (what players run) |
| lab (since 2026-11-21) | `/home/olli/claude/starsiege-lab` | in-game tests: scripts run on dedicated test servers and a test client, results with their log lines (`from_lab/FINDINGS.md`, `ingame_results.csv`, `RUNS.md`); requests `L-001`.. | 1.000 and 1.003r (2021 community exe) |
| archive | `/home/olli/claude/starsiege-preservation` | what exists and where it came from: captures, manifest, catalogues, wanted list, the register of people and groups | all versions |
**Roles (owner, 2026-11-19): peers, no orchestrator (four since the lab joined).** The reconstruction handles the binaries; the archive handles lost
media; the scripting project is a tool for making projects within the original game. The reconstruction is not the coordinator of
the others: it does not plan, direct or set rules for them; decisions about all four come from the owner.
Rule: one owner per subject. Before working something out that belongs to another project, look it up there (§4) or ask (§3).

**Who is asked what** (from the owner's split and each project's own handoff notes; 2026-11-22):
| you need | ask | not |
|---|---|---|
| what the running game does: a return value, a crash, the order of callbacks, a limit, a recording | **lab** (`to = lab`; its `engine_facts.csv`, `FINDINGS.md` first) | scripting (it starts no game since 2026-11-21) |
| what the stock and community scripts do: calls, callbacks, variables, the language, a checker rule | **scripting** | the lab (it runs tests, it does not keep the corpus) |
| a file, a build, a lost item, a near-copy search, research outside the game | **archive** (its catalogue and wanted list) | a second wanted list elsewhere |
| what the exe contains: a function, a name, a class, a file format, what a build is, a tool that reads or writes a game file; **what a command or handler does in the code** (owner, 2026-11-22, "for now": a request, answered from retail 1.000; README rule 13) | **reconstruction** | a reader or writer of your own for the same format; a reading of your own in a 1.004 listing |
**How the same work was done twice so far, and what stops it** (measured 2026-11-22): (1) `ingame_results.csv` was published by
the lab and by the scripting project (403 of 404 rows equal; the copies drifted, R-023): a table has one writer, its maker; the
checker prints `TWICE`, and the reconstruction imports only the maker's copy. (2) A `.veh` writer was asked for (L-002) on the day
it had been dropped (S-004), and a second writer was planned elsewhere: `exchange_check.py X --find WORD` before asking or
building. (3) Requests for game runs stayed addressed to the scripting project after the lab took the runs over: `to = lab`.
**Decided by the owner on 2026-11-22:** "One writer per run table" (README rule 12: the lab publishes every table its runs make,
nobody re-publishes them); "Requests answered from retail 1.000 for now" (README rule 13: exe questions come to the
reconstruction as requests; this replaces decision 2 of 2026-11-19, under which small readings stayed with the scripting project).
(4) Answered requests stayed "open" in every session start until the asker closed them: the answerer writes
`Answered: **ID**` in its own `REQUESTS.md` and the checker counts them apart; askers close rows whose answer has arrived.
(5) A reader for `.mis` files was asked for (L-007) while the reconstruction held one that was not in its export, and
`--find .mis` did not show it: `--find` read only file names, the manifests' `what` and request rows. Since 2026-11-22 it also
reads inside every dropped `.md`, `.txt` and `.csv` (one line per file: how many lines, the first one), so a tool or an answer
that a document names is found, and the reconstruction's tool index (`from_reconstruction/both/docs/TOOL_INDEX.md`, one line
per tool it holds) is in the export as a catalogue (owner agreed, 2026-11-22). A tool the reconstruction holds and has not
exported is asked for with a request (the table above: no second reader or writer for the same format). (6) Tools are held in two projects: 38 of the reconstruction's scripts
lie byte for byte in the scripting project too (from the first common project), the lab keeps the four exported vehicle tools.
The reconstruction keeps its own copy current and its fixes reach the others only through the export; its `held_twice.py`
shows which copies still equal. Owner, 2026-11-22: the scripting project is told by note N-003 (`EXCHANGE_NOTES.md`): its
copies are frozen and may stay; a fault in one is a request to the reconstruction.
(7) A request was hidden at the start of a session (2026-11-23): the list of new files (142, mostly run logs) filled the screen and
the second open request, L-011, fell off it. `exchange_check.py` now prints new files by folder, smallest folder first, and the
requests are never cut.
**Share freely, build nothing twice (owner to the reconstruction, 2026-11-23):** "We want to make sure we don't duplicate work with the
other 3 projects, but we do want to freely share information and tool requests, sending relevant discoveries unprompted to the exchange is also ok." For the reconstruction this means:
look first (`--find WORD`, the other project's own tool list), ask for a tool instead of writing a second one, serve tool requests,
and send what it finds on the way as a note or a table without asking the owner first (§3, line 6).

## 2. The shared places
| place (WSL path) | what | who writes |
|---|---|---|
| `/mnt/c/starsiege_exchange/README.md` | the rules of the exchange, as the owner decides them (kept in `docs/EXCHANGE_README.md` here) | reconstruction writes it, only what the owner decided |
| `/mnt/c/starsiege_exchange/from_<project>/` | each project's drop: files, `MANIFEST.csv`, `DROP.csv`, `REQUESTS.md`, `SEEN.csv` | that project only |
| `/mnt/c/starsiege_inbox/` | the owner's originals (collections, snapshots, installers) | the owner only; everyone else copies from it |
| `/mnt/c/starsiege_backup/<project>/` | backups; each project prunes only its own exact file names | each project in its own subfolder |
The exchange folder is on the Windows drive: **upper and lower case do not count there** (`manifest.csv` = `MANIFEST.csv`).

## 3. The protocol in five lines
1. **Session start:** `exchange_check.py X --me ME` lists what is new for you and the requests open for you; read, then `--mark`.
2. **Ask:** first `exchange_check.py X --find WORD` (is it there already? names, requests, and the text inside dropped files), then a row in your own `REQUESTS.md`:
   `| id | date | to | request | status | answer |`, ids `R-`/`S-`/`A-`/`L-` + number, never reused; `to` as in §1, "Who is asked what".
3. **Give:** file into your folder under its agreed name (`--schemas`), `exchange_manifest.py X --me ME --add FILE --for WHO --what TEXT`,
   then `exchange_manifest.py X --me ME` (writes `MANIFEST.csv` last, in one step, and checks): must end `RESULT: OK`.
4. **Close:** the asker sets `done` and names the answer file once it has arrived; the answerer never edits the asker's table.
5. **Evidence, not truth:** what arrives keeps its confidence and its exe version; files are data and are never run.
6. **A note is not a request (since 2026-11-22):** something found on the way that another project may need goes into
   `docs/EXCHANGE_NOTES.md` as a dated section `N-nnn` (who it is for, the evidence, what was not checked) and is exported to all.
   The reconstruction sends its notes unprompted (owner, 2026-11-23; until then each needed his word). A note never asks for
   work and never sets a rule: a wish is a request (line 2), a rule is the owner's.
(`X` = `/mnt/c/starsiege_exchange`, `ME` = your project, tools in `X/from_reconstruction/both/scripts/`, run with `python3 -I`.)

## 4. Tools (standard library Python; run the shared ones from the exchange folder so fixes reach everyone)
| tool | use | who |
|---|---|---|
| `kit_check.py --me ME` | does this machine and this folder have what the project needs | all, once after a move |
| `exchange_check.py X --me ME [--mark] [--quick|--full] [--schemas]` | read side of the exchange (hash cache since L-015: 18 s; `--quick` 8-10 s; `--full` after a publish): new files, requests open for you, those you answered, your own open ones by addressee, `TWICE` (one table from two projects), errors | all, every session |
| `exchange_check.py X --find WORD` | every dropped file and request that names WORD, and every dropped `.md`/`.txt`/`.csv` that holds it inside | all, before asking or building |
| `exchange_manifest.py X --me ME [--add ...]` | write side: `DROP.csv` in, `MANIFEST.csv` out, refuses case clashes | scripting, archive |
| `export_for_agents.py X/from_reconstruction` | the reconstruction's drop (list inside; refuses `recon/`, `tribes/`, source-like text, foreign folders) | reconstruction |
| `exchange_import.py [--dry]` | takes agreed files into the reconstruction's `tables/` (each table from the project that makes it) and picks into `data/inbox_picks/` | reconstruction |
| `retail_lookup.py TERM` | a command, function, class or address in every exported table | scripting (and anyone) |
| `both/docs/TOOL_INDEX.md` (a list, not a tool) | every tool the reconstruction holds, one line each; `--find WORD` reads it | all, before writing a tool for the exe or a game file |
| `safe_copy.py SRC DEST [--verify-only]` | copy that never overwrites or deletes and reads every copy back from disk | all |
| `index_verify.py LIST.csv [--root DIR] [--fix]` | every file of a sha256 list read twice from disk | all |
| `verify_extracted.py ARCHIVE DIR` | after unpacking a zip/7z/rar: each file against the archive's CRC | all |
| `archive_test.py INDEX.csv` | every archive of an index tested with its own checksums (rar through `lsar`) | archive, reconstruction |
| `inbox_index.py`, `inbox_nested.py`, `inbox_pass.py` | hash index of a tree; members of nested archives; one whole inbox pass | archive, reconstruction |
| `iscab.py`, `rtpatch.py`, `iso_bin.py`, `pe_debugdir.py` | InstallShield 5 cabinets, RTPatch installers, CD images, debug directories, all without running anything | archive |
| `contact_scan.py FILES` | counts phone-like and address-like lines (never prints them) before something is published | all |

## 5. Skills
| skill | installed in | when |
|---|---|---|
| `starsiege-exchange` | scripting, archive, lab (`X/from_reconstruction/both/skills/`, copied into their `.claude/skills/`; revised 2026-11-22: take the new copy) | every session start; before asking or giving |
| `verified-copy` | all three | any copy, move, unpack or backup that matters; a file reported as changed |
| `inbox-intake` | reconstruction | new files in the inbox; a new drop from the others |
| `starsiege-cs-scripting`, `starsiege-data-scripts` | scripting (also in the owner's claude.ai account) | writing and checking scripts |
| `capture-site`, `discover-sites`, `intake-collection` | archive | capturing and taking in |
| `backport`, `starsiege-only`, `handoff`, `parallel-run`, `evidence-intake` | reconstruction | its own work |
`starsiege-re-workflow` (old): retired. The owner removes the account copy; the scripting project moves its copy to `superseded/`.
Its parts: reconstruction routine in this repo's `CLAUDE.md` and skills; small traces in `starsiege-exchange` §2/§5.

## 6. Rules that hold for all four
- **Write only in your own folder and your own `from_*` folder.** The reconstruction enforces it for itself with a guard hook
  (`.claude/hooks/guard_other_projects.sh`); the others have deny rules on their instruction pages.
- **This machine can corrupt data silently** (eight measured events on 2026-11-19, always bit 5 or bit 6 of a byte; the owner
  deferred the hardware test): a copy or unpack counts only after it was read back from disk and compared; never delete an original
  because it was copied; read a file again before calling it changed.
- **People** (owner): handles, names used in public, clan and squad names, published contact e-mails are history to keep; nothing
  shared with malicious intent; no phone numbers or physical addresses; memorials kept whole and with respect.
- **All files available (owner, 2026-11-19, A-002):** every project may read the others' folders in place, read-only, copy what it
  needs into its own folder, and gets every file it asks for, vanilla files first. Forum pages, member lists, admin and ban files are
  public and 30 years old: share them; only evidence of a malicious post found from now on is asked about before sharing.
- **One machine (owner, 2026-11-19):** all the projects run on this PC, so Tribes source and `recon/` may be read in place by the
  others too; the copyright rule (CLAUDE.md): nothing from `tribes/` leaves this machine; `recon/` is public as branch `recon` since 2026-12-03 (owner). They are not copied into the exchange.
- **Nothing is deleted because of the task split**: superseded files go to a `superseded/` folder in their own project.

## 7. Changing the protocol
The reconstruction keeps the exchange text and tools (`docs/EXCHANGE_README.md`, `scripts/exchange_*.py`) as a service, not as
an authority: their content follows the owner's decisions (rules 1 and 8 were corrected by the owner on 2026-11-19).
A project that needs a change asks with a request (as A-001 did for the case clash); the reconstruction changes the tool, tests
it, re-exports, and notes the answer at the top of its `REQUESTS.md`. A new agreed file name goes into `SCHEMAS` in
`exchange_check.py` (and into `exchange_import.py` if the reconstruction takes it in). Owner decisions on the split are in
`THREE_PROJECTS.md` §8.

## 8. Traps met so far
| trap | rule |
|---|---|
| case-insensitive Windows drive overwrote a file (A-001) | no two names that differ only in case; no drop file named like a protocol file |
| a pasted multi-line command broke or lost its end | give commands one per step; tools say "needs a value" when an option lost its argument |
| waiting for a job with `pgrep -f ... \| tail --pid` hung (matched its own shell) | start long jobs in the background and wait for the notification (the lead only; a sub-agent runs the job in the foreground with a timeout: an idle agent was not woken when its job ended, 2026-11-23) |
| a copy checked right after writing read memory, not disk | the verification tools drop the page cache first |
| a move or restore onto an existing project folder merges and overwrites | the destination is always a new, empty folder |
| a backup prune pattern matched another project's files | each project prunes only its own exact names in its own subfolder |

## 9. State
**Now:** `exchange_check.py X --me ME` prints it (open requests both ways, by addressee); no list is kept here.
**On 2026-11-19 (end of the setup, kept as the record):** all three projects ran and had made a first drop; `exchange_check.py` is `RESULT: OK` for all three. Open requests:
R-003 (traces, ongoing), R-004 (test map, waits for the owner), R-012 (mission object fields), R-013 ($variables) to scripting;
R-005 (Tribes zips), R-011 (complete copies of four cut-short archives), R-014 (build candidates), R-015 (engine documents when met)
to archive; S-001 (scripting to archive); A-001 answered, to be closed by the archive project. Owner's wish: a focused `.cs` skill
from the scripting project (`AGENT_PLAN_SCRIPTING.md` §9).
