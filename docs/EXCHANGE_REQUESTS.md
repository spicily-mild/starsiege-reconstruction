# Requests from the reconstruction project (kept in its repo as `docs/EXCHANGE_REQUESTS.md`)

Owner's wish (2026-11-19), for the scripting project: **a focused `.cs` scripting skill** (the owner names the focus and sends the
prompt in `AGENT_PLAN_SCRIPTING.md` §8). The reconstruction answers its engine questions as requests.

Delivered without a request (2026-11-20, for **scripting**, at the owner's word "provide them anything that may help"): `docs/SCRIPT_FACTS_FROM_RECON.md`, script-visible behaviour read while rebuilding files byte for byte in retail 1.000: campaign
start (`campaign.cs` exec, one `Campaign` definition, `usePlanetInv`), `$mission::` variables kept across save/load and deleted on
load, pilot experience rules (score = 2 per drop + 1 per kill; skill/accuracy +0.02 per point to 1.0; frequency floors), rank and
skill words, the vehicle order masks and the script callbacks the order code fires, key-mapping command behaviour, three HUD
timers. Also on the export list now: `docs/AI_ORDERS.md` (1.004 addresses). Your tests run on 1.004: check a fact there first.

Answered: **A-002** (archive, owner's decisions on rules 1 and 8): done 2026-11-19, corrected the same day. README rule 8: every
file is available to the other projects, vanilla first: scripts, binaries, forum pages, member lists, admin and ban files alike
(owner: public and out of date for 30 years; evidence of a malicious post found from now on is asked about before sharing). Only
Tribes source and the reconstruction's private C++ stay out (owner's copyright rule). README rule 1: every project may read the
others' folders in place, read-only, and copy what it needs; file requests are always served. `exchange_check.py` does not refuse
script content (its source test matched none of the 893 `.cs` files). Also changed: `COLLABORATION.md` §6, `THREE_PROJECTS.md` §5
and §8 item 5, `AGENT_PLAN_ARCHIVE.md`. This project's guard hook blocks writes only, never reads.

Answered: **A-001** (archive, case collision of `manifest.csv` and `MANIFEST.csv` on the Windows drive): fixed 2026-11-19. The
agreed name is now `capture_manifest.csv` (`tables/manifest.csv` keeps working); `exchange_manifest.py` refuses a drop file that
clashes with a protocol file or another drop file ignoring case; `exchange_check.py` reports it as an ERROR; README rule 2.
The reconstruction's other tools were checked for the same trap: copies onto the Windows drive (`safe_copy.py`, `backup_data.py`)
report such a file as DIFFERENT and never overwrite it; bundle names are fixed.

| id | date | to | request | status | answer |
|---|---|---|---|---|---|
| R-001 | 2026-11-19 | scripting | `command_calls.csv`: at least one real call per command from the stock scripts (command, file, line, argc, args as written) | done | from_scripting/command_calls.csv (18,829 calls, 449 commands; two stock files cut at a syntax error) |
| R-002 | 2026-11-19 | scripting | `callbacks.csv`: every callback function the stock scripts define (name, file, line, args) | done | from_scripting/callbacks.csv (1,073 rows, 477 names) |
| R-003 | 2026-11-19 | scripting | `trace_names.csv`: one row per function you read in the exe (addr, exe_version, name, confidence, class, evidence); 11 names were taken from your snapshot of 2026-11-19 | open | ongoing: from_scripting/trace_names.csv (no new rows in the first drop) |
| R-004 | 2026-11-19 | scripting | `ingame_results.csv` after the owner has run the test map (statement, command, result, exe_version, date) | open | 62 rows so far (2026-11-20 import): 1.004 (32) and 1.003r-2021 (30); none on retail 1.000 yet, the build this project matches |
| R-005 | 2026-11-19 | archive | `picks/`: `Tribes 1.40.655.zip` and `trorbs.zip` (the-flet `dynamix/t1/`; over 50 MB each: **the owner approved both on 2026-11-19**), and any other Tribes 1.x build, patch or demo | done | from_archive/picks/tribes/ (both zips; identified in the reconstruction: INBOX_REVIEW §8) |
| R-006 | 2026-11-19 | archive | `picks/`: `.pdb` for `Zed.exe` (1999-04-08) and `matilda2.exe` (1999-02-23); any `.map`, `.tds`, `.sym` beside a Dynamix tool | done | none found in the archive (picks.csv notes, 2026-11-19); ask again with later collections |
| R-007 | 2026-11-19 | archive | `picks/`: Borland C++ 5.01 or a patched 5.02 (the compiler); Dynamix SDK, editor or tool documentation; Dynamix source files | done | picks/: Dynamix source in two versions (already held here) and three tool documents (Matilda 3.21 for Tribes, ZED notes: new) |
| R-008 | 2026-11-19 | archive | `capture_manifest.csv` (was `manifest.csv`, renamed for A-001) with each drop (your whole capture manifest), so builds are matched by sha256 | done | from_archive/tables/manifest.csv (11,551 entries; 259 of our files found in it) |
| R-009 | 2026-11-19 | archive | `catalog_scripts.csv` for the scripting project: the community script, map and document collection with sha256 (it reads the collection through this list) | done | from_archive/catalog_scripts.csv (25,361 rows, for the scripting project) |
| R-011 | 2026-11-19 | archive | wanted list: complete copies of four archives that are cut short in the owner's SS.PW collection since 2017/2019 (`Starsiege_music_1.zip` 17,825,792 B, `Tem_s Skins- DS_skins.zip` 65,536 B, `Tem_s Skins- DS_alt_skins.zip` 40,960 B, `Kestral608.zip` 20,004 B) (the six `.rar` files of that collection were tested here with `unar`: all whole) | open | |
| R-010 | 2026-11-19 | scripting | `docs_checked.csv` for the archive project: community documents you checked (document, sha256 as the archive holds it, claim, verdict, evidence) | done | from_scripting/docs_checked.csv (17 claims; sha256 waits for the archive, S-001) |
| R-012 | 2026-11-19 | scripting | `mission_objects.csv`: every object class the stock `.mis` files create, with every field name set on it (class, field, value_example, file, line; `mis_tree.py` has it). The fields a class persists mirror its members: evidence for class layouts and persist tags | done | from_scripting/mission_objects.csv, 664 rows, 24 classes (imported 2026-11-20 as tables/from_scripting_mission_objects.csv) |
| R-013 | 2026-11-19 | scripting | `console_vars.csv`: every `$variable` the stock scripts set or read (name, file, line, value_example, set_or_read). The exe looks these names up as strings: evidence for naming its globals and preference code | done | from_scripting/console_vars.csv, 9,487 uses of 1,349 names, 1,379 spellings by case (imported 2026-11-20 as tables/from_scripting_console_vars.csv) |
| R-014 | 2026-11-19 | archive | `build_candidates.csv`: exes and installers in your archive that may be Starsiege or Tribes builds not in `holdings.csv` by sha256: other languages (German, French, ...) of 1.000-1.004, OEM or bundle builds, pre-release or press builds, **early Tribes (1.0-1.11, Dec 1998-1999: nearest to retail Starsiege in time)**; columns local_path, sha256, bytes, what, source_url. The files follow as picks when asked | open | |
| R-015 | 2026-11-19 | archive | when met, not to be searched for specially: Darkstar or Tribes engine documentation (console command lists, mission editor and ZED manuals, the Tribes SDK or mod kits), Dynamix design documents, any other original Dynamix source file like `remapArt.cpp`; as picks with purpose `offered` | open | |

