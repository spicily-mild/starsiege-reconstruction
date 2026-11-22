# The three Starsiege projects: plans compared, who owns what, how they exchange (2026-11-19, fourteenth session)

Written by the reconstruction project from the two snapshots of 2026-11-19 (`docs/INBOX_REVIEW_2026-11-19.md`) and each
project's own plan (`docs/NEXT_STEPS.md` of the scripting agent; `docs/PLAN.md`, `docs/HANDOFF.md` of the archive agent).
One purpose is shared: preserve Starsiege and what its developers and community made. The three goals stay separate.
**Since 2026-11-21 there are four projects:** the owner split the game runs off the scripting project into the **lab**
(`/home/olli/claude/starsiege-lab`, `from_lab/`, ids `L-`). Where this page says "verification in the running game: scripting",
read "lab". Who is asked what today, and the four ways work was doubled through the exchange with their fixes (2026-11-22):
`COLLABORATION.md` §1. This page stays the record of the split of 2026-11-19.
The owner decides; where this page proposes something it says so (§8).

## 1. The three plans side by side
| | reconstruction (this repo) | scripting agent | archive agent |
|---|---|---|---|
| product | C++ that compiles to the retail 1.000 exe byte for byte; tables of what the exe contains (functions, classes, commands, formats) | a correct reference for the `.cs` script language, checkers, skills, good example scripts | a verified, hashed mirror of public Starsiege material; catalogues; the community's history |
| measure | bytes identical in the relink (39.267%) | statements confirmed in the exe or the running game | files captured with source and hash; wanted items found |
| own next steps | back-ports, `PlayerManager`, then Starsiege-only code (DatPlugin, ESBasePlugin) | off-machine copy; a test map the owner runs; nine exe traces; checker rules; then "larger reverse-engineering tracks" | Wayback recovery queue; Usenet and Internet Archive search; the owner's collections; large dead sites. On hold: outreach, publishing. Deferred: large files, disc images |
| works on which game version | retail 1.000 only; other builds are evidence | what people run: 1.003/1.004 and the community-patched exes | all versions and relatives (2845, Tribes 1, Earthsiege) |
| needs from the others | command and callback names with script evidence; Tribes builds, symbol files, compilers, developer documents | which commands exist in which version, argument counts, what a command does in the code | what a file is (build, version, compiler); tools that open old installers without running them |
| limit | the shared token limit | the owner's time for in-game runs | what is still online; the owner's decisions on outreach |

## 2. Where the same work is being done twice (found in the snapshots), and the decision proposed
| # | overlap | decision |
|---|---|---|
| 1 | The scripting workspace is a copy of this project from an early stage: Ghidra export, listings, builds, the name tables, the matching plan, format documents (about 115 MB). Its `NEXT_STEPS.md` §5 lists this project's tracks as its own later work (recording readers, untraced systems, the 1.004 patch diff, order handlers, movement, build-ladder matching, the byte-matching rebuild) and §4 the master name table | **Reconstruction owns all of it.** The scripting agent takes §5 and the master-table item out of its plan (moved to a "handed over" list, not erased), keeps its exe listing as a lookup aid, and stops maintaining `function_names_master`, `crossbuild_*`, `verified_matches`, the format documents and the plan copies. Nothing is deleted: the files move to a `superseded/` folder |
| 2 | Exe traces for script behaviour (`NEXT_STEPS.md` §2): small readings of one handler each. **Changed by the owner on 2026-11-22 ("Requests answered from retail 1.000 for now"): they are requests to the reconstruction now (README rule 13); what follows is the decision of 2026-11-19** | **Scripting agent does them** (it needs the answer and they are small), after looking the function up in the exported tables. Each result goes back as a row (address, exe version, name, confidence, evidence); the reconstruction imports it. Done once already: 11 names (`tables/code_analysis_names.csv`) |
| 3 | Patch contents: the archive agent holds the installers and lists two readmes as missing; this project has all three readmes and `tables/patch_notes.csv`; the scripting agent has `PATCH_SCRIPT_CHANGES.md` | **Reconstruction** reads patch files and keeps the notes table. **Archive** keeps the catalogue of patch files and where each copy came from. **Scripting** keeps what changed for script writers. Nobody re-extracts |
| 4 | Identifying builds: the archive agent describes binaries "from their text"; this project has `scripts/pe_triage.py` and `tables/evidence_builds.csv` | **Reconstruction identifies**; the archive agent sends hashes (its manifest) and gets identification rows back. It does not analyse binaries |
| 5 | Opening old installers and images: the archive agent's plan waits for `innoextract`/`unshield`; this project has stdlib readers for InstallShield 5, RTPatch and raw CD images | **Reconstruction gives the tools** (`iscab.py`, `rtpatch.py`, `iso_bin.py`); the archive agent uses them instead of writing or installing others |
| 6 | Checking community documents: `COMMUNITY_DOCS_CHECK.md` exists here and, newer, in the scripting workspace; the archive agent holds the documents themselves and wrote notes on one author's scripts (`docs/rock-scripts-notes.md`) | **Archive** collects and catalogues the documents and script packs. **Scripting** checks scripting claims and analyses scripts. **Reconstruction** answers engine questions when asked and keeps no checking document of its own (ours is frozen; theirs is current) |
| 7 | Script and map collections: the scripting workspace's `scripts/` folder (about 100 archives) and the owner's SS.PW `scripts/` folder are the same 249 files; the archive agent catalogues maps too | **Archive holds the one collection** with hashes (it has 73 of the 249 so far; the rest come with the owner's SS.PW folder); the scripting agent reads from it as its corpus and does not keep its own copy |
| 8 | The `starsiege-re-workflow` skill (scripting agent) describes reverse-engineering routine | **Reconstruction's domain.** The owner removes the account copy (2026-11-19); the scripting project moves its copy to `superseded/` (kept, not loaded). Replaced by: this repo's `CLAUDE.md` and skills for the reconstruction; the `starsiege-exchange` skill §2/§5 for the scripting project's small traces |
| 9 | People, squads, handles | **Archive curates the one register** (persons and groups together; it stands as it is). All three may name the community's public figures by handle, credit authors and cite the register; the other two send names they meet (credits in game files, script authors) instead of keeping lists of their own. Phone numbers, physical addresses and anything shared with malicious intent are published by nobody; memorials are preserved whole and with respect (owner's rule, `CLAUDE.md`) |

**Approved by the owner (2026-11-19, "I concur"), all nine.** **Nothing is lost by these decisions (owner, 2026-11-19: go ahead, but lose nothing in case of a mistake).** No project deletes a
file because of this page: superseded files are moved to a `superseded/` folder inside the same project and stay in its git
history; a duplicate collection is given up only after the keeper's manifest shows every file by sha256. Both workspaces as
they were on 2026-11-19 are also kept whole in this repo's `data/inbox_scripting/` and `data/inbox_archive/` and in
`C:\starsiege_inbox`. The decisions are to be reviewed with the owner.

## 3. Who owns what (one source of truth per subject)
| subject | owner | the others |
|---|---|---|
| what the exe contains: functions, names, classes, layouts, command and field tables, addresses in every build | reconstruction | read the exported tables; send corrections and new names as rows |
| file formats read from code (recording, savegame, vehicle file, volumes) | reconstruction | read |
| build identification, patch contents, tools that open installers and images | reconstruction | archive sends hashes, gets rows and tools |
| the script language as a writer meets it: syntax, command behaviour, callbacks, orders, tutorials, example scripts, checkers, skills | scripting | reconstruction takes names and argument evidence; archive links to it |
| verification in the running game (with the owner) | lab (since 2026-11-21; before: scripting) | results come back as evidence for the function behind each statement (`from_lab/engine_facts.csv`, `ingame_results.csv`) |
| what exists and where it came from: files, sites, WARCs, manifest, catalogues of maps, skins, mods, documents | archive | both read the catalogue; reconstruction picks binaries by hash |
| community history: the register of people, groups, squads, handles and public contact addresses | archive (curator) | cite it, credit authors by it, send it names found in game files and scripts |
| Tribes source and the C++ reconstruction (`tribes/`, `recon/`) | reconstruction, private | never read, never exported |

## 4. What flows between them
| from | to | what | form |
|---|---|---|---|
| scripting | reconstruction | command reference with argument evidence (wanted: script file and line per command); every callback the stock scripts define; trace results; in-game test results | CSV rows |
| archive | reconstruction | manifest (sha256, source, date); on request the files themselves: Tribes builds first (`Tribes 1.40.655.zip`, `trorbs.zip`), symbol files, Borland C++ 5.0x, developer documents and source | CSV, files picked by hash |
| reconstruction | scripting | retail tables for commands, handlers, definition fields, callbacks, names; `name_in_1000`; format documents; patch notes | `scripts/export_for_agents.py` |
| reconstruction | archive | build identification rows; the three patch readmes; patch notes; the installer and image readers; the hash-index tools | the same |
| archive | scripting | the script, map and document collections with their catalogue; community tutorials | read in place |
| scripting | archive | which community documents were checked and what was wrong in them (so the catalogue can say "checked") | CSV rows |

## 5. How to exchange on one machine (set up 2026-11-19: `C:\starsiege_exchange`, from WSL `/mnt/c/starsiege_exchange`; approved by the owner)
- Each project writes only in its own folder (and its own `from_*` folder); reading the others' folders in place, read-only, and
  copying from them is allowed (owner, 2026-11-19, A-002). The two review copies under this
  repo's `data/inbox_extract/` are this project's record of the snapshots, not a place to work in.
- One exchange folder outside all three, on the Windows drive so that Windows and WSL sessions both reach it:
  `C:\starsiege_exchange` with `README.md` (ten rules; source `docs/EXCHANGE_README.md`), `from_reconstruction/`,
  `from_scripting/`, `from_archive/`.
- **The protocol (added in the working-together review, §9):** a drop is files first and `MANIFEST.csv` last; requests have
  ids (`R-`, `S-`, `A-` plus a number) in each project's `REQUESTS.md` (ours: `docs/EXCHANGE_REQUESTS.md`); agreed file names
  have agreed columns; each project records what it has read in its `SEEN.csv`. One tool checks all of it for all three:
  `scripts/exchange_check.py ROOT --me <project>` (new files for you, open requests for you, `RESULT: OK` or the errors).
  This project takes drops in with `scripts/exchange_import.py` (skill `inbox-intake`, step 6). Each project writes only into its own folder and reads the other two. Every drop has a `MANIFEST.csv`
  (file, for whom, bytes, sha256, what) and each folder a `REQUESTS.md` (date, to whom, question, status) for questions.
- This project's drop is built by `python3 -I scripts/export_for_agents.py /mnt/c/starsiege_exchange/from_reconstruction`:
  51 files, 0.9 MB on 2026-11-19 (the 48 approved files plus this page and the two task pages), with `REQUESTS.md`. It refuses anything under `recon/`, `tribes/` or `data/` (except the published patch readmes) and
  any text that looks like quoted source. The list is in the script; the owner approves the list once and each addition.
- What comes in is evidence, not truth: names enter this repo as guesses with a confidence; files are untrusted data and
  are never run. Phone numbers, physical addresses and anything shared with malicious intent are never put in the exchange folder; the
  public register may be.
- Addresses always carry the exe version. This project speaks retail 1.000; the scripting agent may keep 1.004 as its working
  version (it is what its readers run) and uses the `_retail` columns to say whether something holds for 1.000.

## 6. Running them on this machine: practical notes
- Unpack fresh copies from `C:\starsiege_inbox` (`starsiege-preservation.tar.gz`, `claude_ss_skill.7z`) into their own
  folders outside this repo; both carry their git history.
- Archive agent: to `/home/olli/claude/starsiege-preservation` in WSL (the path its `docs/MOVING.md` expects); `.venv` is
  rebuilt, then its `verify.py` and `selftest.sh`. Its hook that blocks opted-out hosts is in the project's own
  `.claude/settings.json` and travels with the folder (an earlier version of this page said it had to be registered again:
  wrong). Fetching stops on the old machine first. Its disk budget (5.9 GB) was the old machine's; here about 925 GB are
  free. It fetches from the internet: keep its permissions to its own folder and the exchange folder.
- **All three run in WSL (owner, 2026-11-19).** Scripting agent: the 7z is unpacked to `/home/olli/claude/starsiege-scripting`
  and the project is its `starsiege/` folder; it was built for Claude Code on Windows (`python -I`, a lint hook that calls
  `python`), so the hook and its commands change to `python3`. The loose files beside `starsiege/` are stale by its own
  README. The unpack commands, with a stop if the folder exists and a test of the archive first, are on each instruction page §0.
- All three share one token limit. Suggested order when it matters: the archive agent when something online is at risk,
  otherwise the reconstruction (primary line); the scripting agent's most valuable next step (the test map) costs the owner's
  time, few tokens.

## 7. Taken into this project's record on 2026-11-19
- `tables/cs_command_reference_retail.csv` (scripting agent's command reference, joined to retail).
- 11 function names from the scripting agent's traces, appended to `tables/code_analysis_names.csv` as guesses (1.004 addresses;
  `_retail` copy regenerated: 6 of the 11 map to a retail function start).
- `tables/build_provenance.csv`: 24 rows joining our identified builds to the archive agent's manifest (host and date only;
  the full source address stays in its manifest).
- `tables/evidence_inbox.csv`, `data/inbox_picks/` (Tribes demo exe, Dynamix tool builds, `remapArt.cpp`).
- Both snapshots whole under `data/inbox_scripting/`, `data/inbox_archive/` (git-ignored), indexes `data/inbox*_index.csv`.
- Not copied, read where they are when needed: `STARSIEGE_SCRIPTING.md`, the newer `COMMUNITY_DOCS_CHECK.md`, the archive agent's
  listings (`data/listings/`: the-flet index, Internet Archive items) and its patch catalogue.

## 8. For the owner to decide
1. (Decided 2026-11-19: `C:\starsiege_exchange`; the first export is there.)
   Owner, later the same day: the `starsiege-re-workflow` account skill is to be removed (owner's action in the claude.ai
   settings); the two Tribes zips are approved (R-005); the archive project moves to this machine (done: all three projects share this PC, owner 2026-11-19) and the owner will name a
   backup location; which project runs when is the owner's to delegate; file-loss risks come before token cost (§10).
   Memory test (§10a): deferred by the owner the same day; the verification rules of §10a stay in force.
2. Overlap decisions 1-9 in §2, as far as they change the other agents' plans (the task pages assume them).
3. (Withdrawn 2026-11-19: the question about the archive agent's git history rested on a misreading of the personal-data rule;
   its register stands as it is. See `docs/INBOX_REVIEW_2026-11-19.md` §4.)
4. Which project gets the tokens when two want to run.
5. (Decided 2026-11-19, A-002, owner's words: "That rule 8 is incorrect. Fix it. The scripting project needs scripts, just as the
   reconstruction project needs binaries, they need to be available. All files MUST be available to the reconstruction project,
   *especially vanilla files." README rule 8 and COLLABORATION §6 changed: every archive file, vanilla first, is available;
   the archive collection may be read in place, read-only (README rule 1 exception).) Corrected the same day, owner: "All of that has been public and out of date for 30 years. If you find evidence of malicious forum posts *in the future* then you should ask before sharing";
   "Read in place should have always been allowed"; requests for files are always served; copying is allowed. README rules 1 and 8
   now say so; only Tribes source and the reconstruction's C++ stay out.
5. The `starsiege-re-workflow` skill in the claude.ai account: remove it? (§9, 3)
6. The archive project's request for the owner's OK on the two Tribes zips (83 and 109 MB), and the free-space figure for this machine.
7. Backups of the two other projects (§9, 11).

## 9. Review: can the three work together? (2026-11-19, after reading both projects' own instruction files)
Found by reading `CLAUDE.md`, the plan and the settings of each snapshot, and by testing the exchange tools against a made-up
folder with faults in it (a missing column, an unlisted file, a wrong sha256: all reported; nothing imported while a drop has
errors). Each finding has its fix in the instruction pages (`AGENT_PLAN_SCRIPTING.md`, `AGENT_PLAN_ARCHIVE.md`).
| # | finding | fix |
|---|---|---|
| 1 | The scripting project's `CLAUDE.md` still says "Starsiege reverse-engineering project", sends a new session to the matching README, calls patched 1.004 "the project target" and ends "ask the owner which track". A restarted session would not know it is the scripting project | a block for the top of its `CLAUDE.md` (its page §1) |
| 2 | It is told to clone the Tribes source and rebuild Tribes-derived indexes, while its documents are meant for readers | not needed after the split; engine questions come here as requests. Only this project handles Tribes source |
| 3 | Its `starsiege-re-workflow` skill is in the owner's claude.ai account and is offered in this project's sessions too, with the old routine and 1.004 addresses | not used here (`CLAUDE.md`); the owner removes it from the account or the scripting project replaces it |
| 4 | The archive project's `MOVING.md` ends with "hand the new machine's own collection to intake". On this machine that could be read as this repo's `data/` | its page §1: the collections are the owner's inbox folders; what we hold is given as `tables/holdings.csv` (1,516 files, 10 GB, sha256) |
| 5 | "Send the sha256, get the identification" only works for files we already hold | its page §4: look up the sha256 first; otherwise the file comes in `picks/` with purpose `identify` |
| 6 | Requests could not be matched to answers; a half-written drop looked like a whole one; nobody could see whether a drop had been read | ids, manifest written last, `SEEN.csv`, one checker for all three (§5) |
| 7 | File names and columns were described in prose only, so each import would have needed a new one-off script | agreed names and columns in `exchange_check.py --schemas`; this project's `exchange_import.py` reads exactly those |
| 8 | Two requests of ours are over the archive project's 50 MB rule (the Tribes zips) | stated in R-005: it needs the owner's OK there |
| 9 | Windows `python` and Linux `python3`, CRLF and LF, `\` and `/` in paths | the tools are standard library only, read both line endings and both separators; manifests use `/` |
| 10 | The three share one token limit and nothing tells a session that another is running | not solved by tooling: the owner starts them; each project's handoff file says in one line what it dropped and what it waits for |
| 11 | Backups differ: this project writes bundles to `C:\starsiege_backup`; the scripting project plans an off-machine copy; the archive project has none by the owner's decision; everything is on one physical disk | owner's decision (§8) |
| 12 | Inno Setup installers: no project can open them without `innoextract` (ours reads InstallShield 5, RTPatch and CD images only) | stated on the archive page; the owner installs `innoextract` if wanted |

## 10. File-loss audit (2026-11-19; owner: fix any risk of file loss with our tools and several agents at once)
### 10a. The machine itself: silent corruption was measured. Most urgent item on this page
| what was seen | evidence |
|---|---|
| A copy of `data/archive/Players Council Nov 13 1998.zip` (567 MB) differs from its source in **one bit** (offset 559,219,517: 0x0F became 0x4F). The source passes the zip's own CRC test, the copy fails it. The copy had passed its sha256 check when it was read back from memory right after writing | `cmp -l`, `7z t`; the bad copy is kept in `work/bitflip_evidence/` |
| Two unchanged files gave a wrong sha256 once and the right one afterwards: `data/cd_images/STARSIEGE2 - English.zip` when the holdings index was written, `data/archive/DynamixStarsiege/shell.vol` during a copy | `scripts/index_verify.py`: both stable on later double reads |
| A fourth, found by the last pass: one file on the Windows drive (`C:\starsiege_inbox`, a picture dated 2017) had a wrong sha256 in the morning's index and reads the same twice now | `scripts/index_verify.py data/inbox2_index.csv`: 4,236 files, 1 index entry wrong (fixed), 0 unstable. It lies on another disk and another file system than the first three, which speaks for memory rather than one disk |
| **Fifth and sixth, the clearest (evening):** two test unpacks of the archive project's tar (4.5 GB each) into a scratch folder. Both times the largest file, the 1.3 GB vault 7z, did not match the manifest. In the second unpack it has **two flipped bits on disk** (offset 272,991,677: 0xFC became 0xDC; offset 500,616,061: 0x62 became 0x22), the same in three comparisons with the verified morning copy; and one of three reads of it gave yet another hash | `index_verify.py data/manifest.csv --root .` after each unpack; `cmp -l` against the morning copy, which hashes the same three times and equals the manifest. Bad file kept in `work/bitflip_evidence/` |
| **Seventh (the owner's real unpack of the scripting project, 623 MB):** `verify_extracted.py` caught one wrong file, `scripts/SS_Radio.zip` (7.3 MB): two flipped bits (offset 2,786,093: 0xDA became 0xFA; offset 2,813,037: 0xCA became 0x8A). Unpacked again alone, it passes; the rename ran only after the full check passed; `git fsck --full` is clean | bad copy in `work/bitflip_evidence/` |
| **Eighth, in the owner's real unpack of the archive project (4.5 GB):** two small files (63 KB each) of `archive/web.archive.org/redarmageddon.com/` came out wrong on disk (2 bytes and 1 byte against the verified copy), and reading each three times gave two or three different hashes. Taken out of the tar again, both are identical to the verified copy; the whole folder then checked clean (8,128 files) | bad copies in `work/bitflip_evidence/` |
| Ninth: unpacking `Tribes 1.40.655.zip` (87 MB) wrote one file (`HillKingLT.ted`) wrong; `verify_extracted.py` caught it; re-extracted, clean | bad copy in `work/bitflip_evidence/` |
| **Pattern:** every flipped bit measured is bit 5 (xor 0x20) or bit 6 (xor 0x40) of a byte: 0x0F->0x4F, 0xFC->0xDC, 0x62->0x22, 0xDA->0xFA, 0xCA->0x8A. A pattern this narrow points at one faulty memory location or line, not at random noise | the five bytes above |
| Four events in roughly 65 GB of reading and writing during the day, then two more in two unpacks of 4.5 GB: about one flipped bit per few GB written in the evening; the three later verification passes (20, 10 and 48 GB read) found no file that read differently twice | so it is intermittent |
Not the network (owner's question, 2026-11-19: the collection travelled over unreliable wifi and KDE Connect): all four events are
local copies and local reads with no transfer in between, and a file damaged in transit reads wrong the same way every time.
What a broken transfer leaves behind, files cut short, was tested separately (`docs/INBOX_REVIEW_2026-11-19.md` §7: four old
incomplete downloads, none from this week).
A single flipped bit is the signature of faulty or unstable memory (or of the path through the host's memory to the virtual
disk), not of a program. **Until the owner has tested the hardware (Windows Memory Diagnostic or MemTest86 overnight; memory
profile/overclock settings in the BIOS; the disk's SMART status), every copy made on this machine can be wrong without any
error message.** Checked and found whole on 2026-11-19: both git repositories (`git fsck --full`), the newest backup bundles,
the target exe's sha256, this morning's two large inbox copies against their originals, all 1,516 holdings files (two reads).
Rules that follow for all three projects:
1. A copy counts only after its sha256 was read back **from the disk** and equals the source's (`scripts/backup_data.py` and
   `scripts/index_verify.py` drop the page cache before reading; a check right after writing reads memory, not the disk).
2. No original is deleted because "it was copied": the old machines, `C:\starsiege_inbox`, the phone. Keep them until the
   copy has been verified on two different days.
3. A tool that reports a changed or different file reads it again before anyone believes it or acts on it.
3a. **Unpacking is a copy too.** After unpacking: a zip, 7z or rar with `scripts/verify_extracted.py ARCHIVE DIR` (each file's CRC from the
   disk against the archive's), a tar against a sha256 list from the source (`index_verify.py`). A wrong file is unpacked again
   alone and checked again. The owner deferred the hardware test (2026-11-19), so unpacking is verified every time instead.
4. The exchange folder is covered: `exchange_check.py` re-hashes every listed file against its manifest on every run.

### 10b. Our tools and several agents on one machine: found and fixed
| risk | fix |
|---|---|
| `tools/backup_repos.sh` pruned old bundles with the pattern `starsiege_*.bundle` in the shared `C:\starsiege_backup`: it would have deleted another project's bundles with a similar name | writes and prunes only in `C:\starsiege_backup\reconstruction\`, only files named `<repo>_YYYYMMDD_HHMM.bundle`; the 20 existing bundles were moved there. Each bundle now has a `.sha256` beside it and the previous one is re-checked at every run |
| `scripts/export_for_agents.py` pointed at the wrong folder would overwrite another project's `MANIFEST.csv` and `REQUESTS.md` | refuses every folder of the exchange except `from_reconstruction`; the manifest is written in one step |
| `scripts/exchange_import.py` copied picks over existing files of the same name in git-ignored `data/` | never overwrites: same content is skipped, other content gets the sha256 in its name; picks are made read-only. It also refuses to run while `tables/` has uncommitted changes |
| `scripts/inbox_index.py` / `inbox_nested.py` overwrote whatever their first argument named (a file called `--help` was once created) | refuse an option as output, a folder, and any existing file that is not their own earlier output |
| `scripts/backup_data.py` (new) accepted the repo itself as destination in its first version and copied 9.7 GB into it | fixed (refuses the repo and anything inside it); the stray copy was removed |
| Nothing stopped this project's session from writing into another project's folder, the owner's inbox, or the others' exchange folders | a guard hook (`.claude/hooks/guard_other_projects.sh`, paths in `other_projects.txt`, test `scripts/hook_test_projects.py`: 22 cases) blocks shell and file-tool writes there; `permissions.deny` rules for the file tools. Limit: a path built from a shell variable or inside a called program is not seen, hence the guards in the tools themselves |
| The irreplaceable inputs under git-ignored `data/` (10 GB: builds, archives, disc images) had no backup at all and some were writable | `data/builds` and `data/cd_images` are now read-only like `data/archive`, `data/iso`, `data/pick`, `data/extract`; `scripts/backup_data.py DEST` copies them (copy only, never deletes or overwrites, every copy read back from disk) as soon as the owner names a location |
| The other two projects' own scripts (read in the snapshots) | no destructive step outside their own folders: the archive project's intake copies and never overwrites (`.dupN` names), its `move-to.sh` is `rsync -a` without `--delete`. One trap: aimed at an existing folder it merges into it and overwrites files of the same name (`CLAUDE.md`, `docs/HANDOFF.md`, `scripts/` exist in all three). The destination of a move must be a new, empty folder |
What is still open: the three sessions run under one user account, so the operating system does not keep them apart; the
separation rests on each project's instructions, this project's guard hook, and the same kind of rule in the other two
(proposed on their instruction pages). All three keep everything on one physical disk until the owner's backup location exists.

## 11. Tools and skills given to the other two projects (2026-11-19; owner: make sure they have what they need)
All in `C:\starsiege_exchange\from_reconstruction\` (60 files), built by `scripts/export_for_agents.py`; they run the tools
from there, so a fix here reaches them with the next export. Standard library only.
| need | what they get |
|---|---|
| know what is missing after the move | `kit_check.py --me <project>`: programs, the exchange folder, the shared tools, skills, settings, and whether the folder is inside another project |
| use the exchange without writing their own tooling | `exchange_check.py` (read side), `exchange_manifest.py` (write side: `DROP.csv` in, `MANIFEST.csv` out in one step), skill `starsiege-exchange` |
| not redo work that exists | `retail_lookup.py` over every exported table; `holdings.csv` and `evidence_builds.csv` by sha256; the "look here first" table in the skill |
| copy and back up safely on this machine | `safe_copy.py`, `index_verify.py` (also reads the archive project's own manifest format), skill `verified-copy` |
| open old installers and images (archive) | `iscab.py`, `rtpatch.py`, `iso_bin.py`, `pe_debugdir.py`, `inbox_index.py`, `inbox_nested.py` |
| publish without phone numbers or addresses | `contact_scan.py` |
Checked on this machine by running `kit_check.py` as each project in its snapshot folder against a scratch exchange folder:
- **Archive project:** `unar`, `cabextract`, `catdoc`, `jq`, `isoinfo`, `innoextract`, `unshield`, `par2` were missing; **the
  owner installed them the same day** (`kit_check.py --me archive`: every program ok). Its collection arrived whole: 8,128 files match its manifest, each read twice from the disk.
- **Scripting project:** there is no Windows Python on this machine (the `python.exe` on the path is the Store placeholder), and
  WSL has no `python` command, only `python3`. Its lint hook calls `python`. Decided by the owner: it runs in WSL like the other two; the hook changes
  to `python3`. The shared tools were run on Linux, which is now the only place they need to run.
What they do not get, on purpose: `pe_triage.py` and the name pipeline (identification and exe analysis stay here, §3), anything
under `recon/` or `tribes/`, and this project's own skills (`backport`, `handoff`, `parallel-run`, `inbox-intake`).
