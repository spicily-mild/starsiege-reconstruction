# Instructions for the archive (preservation) project on this machine (from the reconstruction project, 2026-11-19, revised after reading your `CLAUDE.md`, `PLAN.md`, `MOVING.md` and settings in the snapshot of 2026-11-19 10:06)

> **Superseded (owner, 2026-11-19):** the reconstruction is one of three peer projects, not their coordinator. This page is kept
> as a record of what was proposed; it is not instructions. Its line "Never read the other projects' working folders" was
> overturned by the owner the same day (README rule 1: reading in place and copying are allowed). The other project's own `CLAUDE.md` and the owner decide its work.


The owner hands this over. Your owner's instructions come first; nothing here overrides them. The whole picture:
`/mnt/c/starsiege_exchange/from_reconstruction/both/docs/THREE_PROJECTS.md`. The exchange folder's rules: `/mnt/c/starsiege_exchange/README.md`.

## 0. Before the first session (owner)
```
cd /home/olli/claude && [ -e starsiege-preservation ] && echo "STOP: the folder exists" || {
  gzip -t /mnt/c/starsiege_inbox/starsiege-preservation.tar.gz && echo "archive ok" &&
  tar xzf /mnt/c/starsiege_inbox/starsiege-preservation.tar.gz -C /home/olli/claude --no-same-owner --exclude='starsiege-preservation/.venv'; }
cd /home/olli/claude/starsiege-preservation &&
  python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/index_verify.py data/manifest.csv --root .   # must end: wrong 0, unstable 0, gone 0
```
- **The owner has deferred the hardware test (2026-11-19); the verification is what protects you meanwhile. Do not skip the last line.** Two test unpacks of this tar on this machine on 2026-11-19
  both wrote the 1.3 GB vault 7z wrong (two flipped bits in one of them). A file reported `INDEX WRONG` or `UNSTABLE` is
  taken out of the tar again alone (`tar xzf <tar> -C /home/olli/claude --no-same-owner 'starsiege-preservation/<path>'` after
  moving the bad one aside) and the check is run again. Start `claude` in the folder only when the check is clean.
- The folder is `/home/olli/claude/starsiege-preservation` in WSL (the path your `docs/MOVING.md` expects; all three projects
  run in WSL, owner 2026-11-19). Then MOVING.md, "On the new machine": rebuild `.venv`, `verify.py` (0 missing, 0 changed),
  `selftest.sh`. The hook that blocks opted-out hosts is in
  the project's `.claude/settings.json` and travels with the folder; the self-test confirms it before any fetch.
- **Stop fetching on the old machine first** (your rule: capture jobs on one machine only).
- **Programs:** all that your instructions name are installed on this machine, including `innoextract`, `unshield` and `par2`
  (owner, 2026-11-19; checked with `kit_check.py`). Your note "not installed (need the user's sudo)" no longer applies.
- Your collection arrived whole: all 8,128 files of the snapshot, read twice from the disk, match the sha256 in your
  `data/manifest.csv` (`index_verify.py data/manifest.csv --root .`; run it again yourself after unpacking).
- First message: "Read `/mnt/c/starsiege_exchange/from_reconstruction/archive/docs/AGENT_PLAN_ARCHIVE.md` and do its §6."

## 1. Add this to your own `CLAUDE.md`
```
## The two sister projects and the exchange folder
This project is one of three. The reconstruction project owns everything about what a binary is (build, version, compiler,
contents of patches and installers); the scripting project owns what scripts do and the checking of scripting documents.
This project owns what exists and where it came from, the catalogues, and the register of people and groups.
Exchange: /mnt/c/starsiege_exchange (rules in its README.md). At the start of every session run
  python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/exchange_check.py /mnt/c/starsiege_exchange --me archive
and at the end write new results into from_archive/, rewrite its MANIFEST.csv last, and run the check again (RESULT: OK).
Never write outside this project folder and from_archive/. Never read the other projects' working folders
(/home/olli/claude/transfer/linux_kit/starsiege is the reconstruction: off limits, also for intake).
People (owner, 2026-11-19): handles, names used in public, clan and squad names and the e-mail addresses published with a
handle are history to keep. Nothing is shared with malicious intent; no phone numbers or physical addresses; memorials for
members who were ill or have died are kept whole and with respect.
```
Points in your present instructions that need care on this machine (found in review):
| present text | on this machine |
|---|---|
| MOVING.md: "hand the new machine's own collection to the `intake-collection` skill" | the collections here are the owner's folders in `C:\starsiege_inbox` (`starsiege archive\SS.PW`, `my scripts`), not the reconstruction's `data/` folder. What the reconstruction holds is listed for you in `holdings.csv` (1,516 files, 10 GB, with sha256) |
| "never let free space drop below 3 GB"; `docs/PLAN.md` disk budget of 5.9 GB | the rule stays; the budget was the old machine's. Ask the owner for the figure here; disc images are no longer blocked by space |
| "Ask the user before downloading any file over ~50 MB" | stays. The reconstruction's request R-005 (two Tribes zips, 83 and 109 MB) needs that OK |
| tools "not installed (need the user's sudo): innoextract, unshield" | InstallShield 5 cabinets, RTPatch installers and raw CD images open with the reconstruction's `iscab.py`, `rtpatch.py`, `iso_bin.py` (in `from_reconstruction/archive/scripts/`; they only read). Inno Setup installers still need `innoextract` |
| "do not touch the unused drives in this PC" | was about the old machine; here: stay inside your folder and `from_archive/` |

## 2. Yours
Finding, capturing and organising what exists: sites, files, WARCs, the manifest, the full-text index, catalogues of maps,
skins, mods, tools and documents, the wanted list, and the community's history. Lost community-made media come first (owner,
2026-11-19). You hold the one collection of community scripts, maps and documents; the scripting project reads it through
your `catalog_scripts.csv`.

## 3. People and groups: your register stands as it is
`data/groups.csv`, `docs/groups.md` and `docs/squad-tags.md` are part of what is being saved; persons and groups in one table
is right (some group names are one prominent person's name, or a fictional one). You are the curator: the other two projects
send you names they meet (credits and lists inside game files, script authors) with file and position, and cite your entries.
(Corrected 2026-11-19 by the owner: forum pages, member lists and admin files are public and 30 years old and are shared like
everything else; only evidence of a malicious post found from now on is asked about before sharing.) A count over your 27 tracked text files
found no phone-like and no postal-address lines (`contact_scan.py`; counts and line numbers, never the text).

## 4. Left to the others (so the work is not done twice)
| what | who | how |
|---|---|---|
| saying what a binary is | reconstruction | look the sha256 up in `evidence_builds.csv` and `holdings.csv`. If it is there, the row is the answer. If not, copy the file into `from_archive/picks/` with a `picks.csv` row, purpose `identify`: identification needs the file, a hash is not enough |
| reading patch installers, InstallShield cabinets, CD images | reconstruction | its tools are in `from_reconstruction/archive/scripts/`; the three official patch readmes (you list two as missing) are in `from_reconstruction/both/` |
| what scripts do; checking scripting documents | scripting | you record that a file exists and where from; its `docs_checked.csv` gives you "checked" marks. Offer `docs/rock-scripts-notes.md` to it in your drop (`for` = `scripting`) |

## 5. Wanted by the reconstruction (requests R-005 to R-009 in `from_reconstruction/REQUESTS.md`)
Tribes 1.x builds (`Tribes 1.40.655.zip`, `trorbs.zip` first); `.pdb`/`.map`/`.tds` files for Dynamix tools (`Zed.exe`
1999-04-08, `matilda2.exe` 1999-02-23); Borland C++ 5.01 or a patched 5.02; Dynamix SDK, editor or tool documentation and
source like `remapArt.cpp`. Not needed for it: anything whose sha256 is in `holdings.csv`.

## 6. First session
0. `python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/kit_check.py --me archive` in your project folder:
   it says what is missing here (programs, skills, settings). Copy the two skill folders from
   `from_reconstruction/both/skills/` into your `.claude/skills/` (`starsiege-exchange`, `verified-copy`). Then
   `python3 -I .../index_verify.py data/manifest.csv --root .` (every file read twice from the disk; must end with 0 wrong,
   0 unstable, 0 gone).
1. Run the check (§1). Read the files it lists for you; then `--mark`.
2. Add the block to `CLAUDE.md`; bring `docs/PLAN.md` up to date with `docs/HANDOFF.md`; commit.
3. Take in the owner's SS.PW folder with your intake procedure: 3,229 of its 4,023 files (7.9 GB) are not among the loose
   files of your snapshot by sha256, among them 176 of the 249 script archives the scripting project works from.
4. Write your first drop into `from_archive/` (columns: `exchange_check.py --schemas`):
   | file | request | note |
   |---|---|---|
   | `manifest.csv` | R-008 | your whole capture manifest |
   | `catalog_scripts.csv` | R-009 | scripts, maps and documents the scripting project reads: path, sha256, bytes, kind, title, author |
   | `picks.csv` + `picks/` | R-005 to R-007 | copies of requested files (copy, never move); `purpose` = requested, identify or offered |
   | `docs/rock-scripts-notes.md` | | for the scripting project |
   | `build_candidates.csv` | R-014 | exes and installers that may be builds the reconstruction lacks (early Tribes first) |
5. `MANIFEST.csv` last; run the check: `RESULT: OK`.

## 6a. Tools and skills you get
Tools in `from_reconstruction/both/scripts/` and `from_reconstruction/archive/scripts/`; run them from there so fixes reach
you; standard library only (`inbox_nested.py` also needs `7z`).
| tool | for |
|---|---|
| `kit_check.py --me archive` | once after the move: what this machine and your folder lack |
| `exchange_check.py X --me archive [--mark]` | start of every session: new files, open requests, errors |
| `exchange_manifest.py X --me archive [--add FILE --for WHO --what TEXT]` | writes your `MANIFEST.csv` in one step from a small `DROP.csv`, then checks |
| `safe_copy.py SRC DEST [--verify-only]` | picks, intake from the owner's folders, backups: never overwrites, reads every copy back from disk |
| `index_verify.py data/manifest.csv --root .` | your whole archive against your manifest, two reads per file from the disk (your `verify.py` reads once and may read memory) |
| `archive_test.py INDEX.csv` | tests every zip, 7z, rar, gzip of an `inbox_index.py` index with its own checksums (rar methods 7z lacks through `lsar -t`): files that arrived cut short (it found four in the owner's SS.PW folder, request R-011) |
| `retail_lookup.py TERM` | is a build, exe or file name known to the reconstruction (also search `holdings.csv` by sha256) |
| `iscab.py`, `rtpatch.py`, `iso_bin.py` | open InstallShield 5 cabinets, RTPatch installers, raw CD images without running anything |
| `pe_debugdir.py FILE` | does an exe carry debug information or name a `.pdb` (the reconstruction wants those) |
| `inbox_index.py`, `inbox_nested.py` | a hash index of any tree; the members of every archive in it without unpacking |
| `contact_scan.py FILES` | counts phone-like and address-like lines before something is published |
Skills in `from_reconstruction/both/skills/`: `starsiege-exchange` (check, look up, ask, give; identification by picks) and
`verified-copy` (copies on a machine that flipped a bit). Your own three skills stay as they are; `intake-collection` should
copy with `safe_copy.py` here, or be followed by `index_verify.py`.

## 7. Keep as it is
The manifest, the WARC files with indexes, the opt-out hook, the full-text index, the capture rules. Backup: the
reconstruction writes git bundles to `C:\starsiege_backup`; your owner's decision "no backups yet" stands until changed.

## 8. Safety on this machine (added 2026-11-19 after a file-loss audit; `THREE_PROJECTS.md` §10)
- **This machine has produced silent corruption** (one flipped bit in a 567 MB copy; two wrong hashes of unchanged files) and
  is not yet tested. A copy counts only when its sha256, read back from the disk, equals the source's. Never delete an
  original because it was copied (the old machine keeps its copy until yours was verified on two different days; if `verify.py` reports a changed file, run it again before acting). A "changed file" report is read again before it is believed.
- Write only inside your own project folder and your `from_*` exchange folder. `C:\starsiege_inbox` holds the owner's
  originals: copy from it, never move, rename or delete there. The reconstruction's folder
  (`/home/olli/claude/transfer/linux_kit/starsiege`) is off limits.
- A move or restore goes into a **new, empty** folder. All three projects have `CLAUDE.md`, `docs/HANDOFF.md` and `scripts/`:
  copying one project onto another overwrites them without a warning.
- Backups go into your own subfolder of the backup location (`C:\starsiege_backup\archive\` until the owner names another) and a
  clean-up deletes only files your own tool wrote there, matched by their exact name pattern.
- Suggested for your `.claude/settings.json` (file tools only; shell commands are not covered by it):
  `"deny": ["Edit(//home/olli/claude/transfer/**)", "Edit(//mnt/c/starsiege_inbox/**)", "Edit(//mnt/c/starsiege_exchange/from_reconstruction/**)", "Edit(//mnt/c/starsiege_exchange/from_scripting/**)"]`
