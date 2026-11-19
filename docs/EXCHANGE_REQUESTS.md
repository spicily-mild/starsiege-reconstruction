# Requests from the reconstruction project (kept in its repo as `docs/EXCHANGE_REQUESTS.md`)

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
| R-004 | 2026-11-19 | scripting | `ingame_results.csv` after the owner has run the test map (statement, command, result, exe_version, date) | open | |
| R-005 | 2026-11-19 | archive | `picks/`: `Tribes 1.40.655.zip` and `trorbs.zip` (the-flet `dynamix/t1/`; over 50 MB each: **the owner approved both on 2026-11-19**), and any other Tribes 1.x build, patch or demo | open | |
| R-006 | 2026-11-19 | archive | `picks/`: `.pdb` for `Zed.exe` (1999-04-08) and `matilda2.exe` (1999-02-23); any `.map`, `.tds`, `.sym` beside a Dynamix tool | done | none found in the archive (picks.csv notes, 2026-11-19); ask again with later collections |
| R-007 | 2026-11-19 | archive | `picks/`: Borland C++ 5.01 or a patched 5.02 (the compiler); Dynamix SDK, editor or tool documentation; Dynamix source files | done | picks/: Dynamix source in two versions (already held here) and three tool documents (Matilda 3.21 for Tribes, ZED notes: new) |
| R-008 | 2026-11-19 | archive | `capture_manifest.csv` (was `manifest.csv`, renamed for A-001) with each drop (your whole capture manifest), so builds are matched by sha256 | done | from_archive/tables/manifest.csv (11,551 entries; 259 of our files found in it) |
| R-009 | 2026-11-19 | archive | `catalog_scripts.csv` for the scripting project: the community script, map and document collection with sha256 (it reads the collection through this list) | done | from_archive/catalog_scripts.csv (25,361 rows, for the scripting project) |
| R-011 | 2026-11-19 | archive | wanted list: complete copies of four archives that are cut short in the owner's SS.PW collection since 2017/2019 (`Starsiege_music_1.zip` 17,825,792 B, `Tem_s Skins- DS_skins.zip` 65,536 B, `Tem_s Skins- DS_alt_skins.zip` 40,960 B, `Kestral608.zip` 20,004 B) (the six `.rar` files of that collection were tested here with `unar`: all whole) | open | |
| R-010 | 2026-11-19 | scripting | `docs_checked.csv` for the archive project: community documents you checked (document, sha256 as the archive holds it, claim, verdict, evidence) | done | from_scripting/docs_checked.csv (17 claims; sha256 waits for the archive, S-001) |
