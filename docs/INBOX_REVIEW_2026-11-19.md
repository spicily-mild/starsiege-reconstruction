# Inbox review, 2026-11-19 (fourteenth session; PRESERVATION_PLAN §3)

The owner confirmed the copy to `C:\starsiege_inbox` finished and whole. Four files arrived (not two folders):
`claude_ss_skill.7z` (523 MB, scripting agent), `starsiege-preservation.tar.gz` (4.06 GB, archive agent), `patches.md` (a copy of the
archive agent's `docs/patches.md`), `rtptool-main.zip` (the public Rust RTPatch tool that `scripts/rtpatch.py` was ported from).
Everything is untrusted data and was only read by script; nothing from it was run. The originals stay in the inbox.

## 1. Where it is and how it was indexed
| what | where (all git-ignored) |
|---|---|
| the four files as delivered | `data/inbox_scripting/`, `data/inbox_archive/` |
| unpacked (the archive agent's `.venv` left out) | `data/inbox_extract/{scripting,archive,rtptool,nested,tribesdemo}/` (`data/extract` is read-only, hence the new folder) |
| full index: path, size, sha1, sha256, kind (14,568 files, 5.32 GB; `.git` folders counted only) | `data/inbox_index.csv` (`scripts/inbox_index.py`) |
| members of the 523 nested archives, not unpacked | `data/inbox_nested.csv` (`scripts/inbox_nested.py`) |
| the files picked for this project | `data/inbox_picks/` |

The full index stays under `data/` because mirrored paths can come from forum and member-list dumps (CLAUDE.md, personal data). Committed:
`tables/inbox_summary.csv` (folder, kind, files, bytes), `tables/evidence_inbox.csv` (triage rows of the picks, columns as
`evidence_builds.csv`), `tables/cs_command_reference_retail.csv`. Triage of the exes/dlls (59 distinct loose, 56 distinct inside nested archives): `work/triage/inbox*.csv`.
1,297 files (321 MB) are copies of another indexed file; 2 nested archives could not be listed (a tripod map pack, one Sierra patch preview).

## 2. What helps the reconstruction (checked here, not taken from the agents' own claims)
| find | evidence | use |
|---|---|---|
| **`Tribes.exe` of the Tribes demo** (`data/inbox_picks/tribes_demo/`, 2,632,192 B, sha256 `307ca894…`) | from `archive/www.the-flet.com/dynamix/t1/tribesdemo.exe` (InstallShield 5, read with `scripts/iscab.py`); build strings `Jul 27 1999`, `Aug  9 1999`; Borland, 1998 runtime banner, relocations, 1,073 RTTI classes, 575 shared with retail Starsiege | the first Tribes build here (owner reminder (a)). Reference only: a Dynamix build of the shared engine five months after retail; class sizes for `class_history.py`, and a second binary to test the Tribes source against |
| **`remapArt.cpp`**, the Dynamix source of the Starsiege artwork remapper (`data/inbox_picks/dynamix_source/`; also on the-flet mirror, identical) | its window strings (`Starsiege Artwork Remapper`, `SSRemapper`) are in two shipped `RemapArt.exe` builds we hold (Action Pack 125,952 B and beta1 193,536 B, both with the 1996 banner; not in the dec11 build of 76,288 B, which was not looked at further) | the only original Starsiege-team source file with a shipped Borland binary: a direct test of the calibrated flags on non-Tribes code (new cheap item, WORK_PACKAGES §4a) |
| `g_bitmap.cpp`, `g_bitmap.h` beside it | equal to the Tribes files except one revision-comment line in the `.cpp`; g_bitmap is already swapped in | confirms that the file the Starsiege tool was built from is the Tribes file |
| Dynamix tool builds in `Starsiege Tools v3.zip` (`data/inbox_picks/starsiege_tools_v3/`) | Borland 1998 banner: `Vt.exe` 259,072 B (202 classes, 154 not in retail), `vt.exe` 158,720 B, `VTList.exe`, `Extract.exe`, `BaBuild.exe`, `zedBuild/zedlight/zedShape` (other versions than the ones in `evidence_builds.csv`). MSVC debug builds: `Zed.exe` (1999-04-08, 121 source paths, pdb path `D:\darkstar\Tools\zed\Debug\Zed.pdb`), `matilda2.exe` (1999-02-23, `D:\darkstar\Tools\Matilda\Exe\matilda2.pdb`) | class names and source paths; the debug information itself is in external `.pdb` files that are not in the collection (`scripts/pe_debugdir.py`), so no symbols |
| the scripting agent's `cs_command_reference.csv` (763 commands: plugin, usage text, stock-script call counts, argument counts seen) | joined to retail addresses in `tables/cs_command_reference_retail.csv` (`scripts/cs_reference_join.py`): argument-count evidence for 492 commands, 112 of DatPlugin's 117 and 128 of ESBasePlugin's 171 | names and argument counts for the two largest unmatched blocks (DatPlugin 0x41092c, ESBasePlugin 0x4afd38). Its other tables (`console_commands`, `command_handlers`, `definition_fields`, `definition_reads`, `definition_ctors`, `ted_commands`, `script_callbacks`) are this project's own, unchanged except line endings |

Not found anywhere in the two collections: Starsiege or Tribes engine source beyond the three files above, a Borland C++ compiler,
a `.pdb`/`.tds`/`.map` file, SDK documentation. The five Players Council builds listed on the Internet Archive (Aug 26 to Nov 13 1998)
are already in `data/` (`pc_19980826`, `pick/sep18`, `oct07`, `oct28`, `nov13`). Listed by the archive agent but not fetched:
`Tribes 1.40.655.zip` (83 MB) and `trorbs.zip` (109 MB) on the-flet `dynamix/t1/`.

Two things this project's tables lack, seen in the cross-match: 15 console built-ins (`echo`, `exec`, `eval`, `cls`, `debug`,
`export`, ...) are in the 1.000 exe but not in `console_commands_retail.csv`; and 154 of the 763 reference names are not in the
1.000 exe as whole strings (84 `Ted::`, 29 `ME::`, 17 `LS::`, 14 mission-editor list/popup names, 10 others). For `Ted::` the
short name is there in 75 cases (the prefix is added at registration); the rest need a per-command check before anyone treats
them as 1.000 commands (column `name_in_1000`).

## 3. Scripting agent (snapshot of 2026-11-19 06:40 -0800, 6 commits, 623 MB)
- **Finished:** `STARSIEGE_SCRIPTING.md` (691 lines), `AI_ORDERS.md`, `AI_BAYES_NETS.md`, `COMPONENTS.md`, `DEFINITION_USAGE.md`,
  `PATCH_SCRIPT_CHANGES.md`, `COMMUNITY_DOCS_CHECK.md`, `DESIGN_DOCS_CHECK.md`; the linters `cs_lint.py` (with tests) and
  `dat_lint.py`, the lookup tool `ss.py`, `mis_tree.py`; three packaged skills (cs-scripting, data-scripts, re-workflow).
- **In progress (its `docs/NEXT_STEPS.md`):** nothing has been run in the game; about 70 statements rest on community documents
  only; a test map with 10 checks is planned for the owner to run; nine open traces in the exe (setChannel arguments, isSafe's
  fourth argument, the `<S#>` tag, ...); argument ranges for 150 of 763 commands.
- **Overlap:** its workspace started from an early copy of this project (old plan, old README, Ghidra export, listings,
  builds): about 115 MB of it is stale copies. All its addresses are 1.004; this project works in retail 1.000 addresses.
- **Helps this project:** the command reference above. **Would help more:** script file and line per command and callback
  (it records counts only), and the full list of callback names the stock scripts define.

## 4. Archive agent (snapshot of 2026-11-19 10:06, about 30 commits, 4.5 GB)
- **Finished:** 8,128 fetched files (7,621 distinct) with `data/manifest.csv` (date, source URL, path, bytes, sha256), 17 WARC
  files with indexes, 7 mirrored sites, Wayback recoveries for about 30 dead sites, a full-text index
  (`index/archive-index.sqlite`: 69,006 files including nested archive members, 39,545 documents), 34 scripts, three skills, and
  a hook that blocks hosts that opted out of AI access.
- **In progress / deferred:** large files (SSP installer and server, 15 disc-image files of 5.1 GB on the-flet), starsiege2845.com
  (9,490 Wayback addresses), the Junkyard forums, Google Drive files, 26 StarsiegePlayers GitHub repositories, 13 "wanted" items
  still lost. Its `docs/PLAN.md` is out of date against `docs/HANDOFF.md`.
- **Overlap:** it holds the patch installers but not their contents; it lists README_1 and README_2 as missing. This project has
  all three readmes byte-exact (`scripts/rtpatch.py`, `data/patches/readmes/`) and `tables/patch_notes.csv`. Its "Borland, from
  text only" for BaBuild/VTList is confirmed by `pe_triage.py` (1998 runtime banner, RTTI classes).
- **Personal data: no change needed (corrected 2026-11-19 after the owner's clarification).** An earlier version of this
  paragraph called it a fault that `data/groups.csv` (68 rows) holds persons and groups in one tracked table. That was a
  misreading of the owner's rule: handles, group names (some are one person's name, or fictional), public figures and the
  e-mail addresses published with a handle are the history being saved. What must stay out is phone numbers, physical
  addresses and anything shared with malicious intent. Measured with `scripts/contact_scan.py` over its 27 tracked text files: 0
  phone-like lines, 0 postal-address lines, 1 street-like line that is a false hit (a sentence in `data/sites.csv`), 8 e-mail
  addresses (kept). The forum, member-list and admin-file material it marks private in its own rules is untracked.

## 5. Plan pages for the owner to hand over
`docs/AGENT_PLAN_ARCHIVE.md` and `docs/AGENT_PLAN_SCRIPTING.md` (one page each; neither quotes `recon/` or Tribes source).

## 6. Second look, same day: the owner added files (indexed in place, nothing copied except five small source files)
New in `C:\starsiege_inbox`: the folder `starsiege archive` (the owner's SS.PW collection, 4,028 files, 9.3 GB, and the same again
as five zip files, 8.1 GB), `my scripts` (36 files, 2.6 GB: the owner's own maps and scripts, two SSP development packs of 1.3 GB
each, a Nova beta), the SSP 7-1-2021 installer (555 MB) and server (folder and zip), `arrayFunctions.cs`, `duels.rar`.
Index: `data/inbox2_index.csv` (4,236 files, 25.9 GB, hashed in place), nested members `data/inbox2_nested.csv` (768 archives,
45,943 members; the five duplicate zips not listed), triage `work/triage/inbox2.csv`, summary `tables/inbox2_summary.csv`.
Of the 4,232 new files, 1,053 (1.8 GB) are already in the first snapshot or the builds table by hash.

| checked | result |
|---|---|
| `installers_and_iso/starsiegedisk1.iso` (a retail disc 1 image from another source than ours) | its `Starsiege.exe` has sha256 `42569d34…`, the same as `data/builds/Starsiege_1000_retail.exe`: **the target exe is confirmed by a second disc image** |
| `installers_and_iso/starsiegeandstarsiegetribes.iso` | a Starsiege disc only (no Tribes on it); its `Starsiege.exe` equals the Action Pack 1.004 exe we hold |
| the other installers and disc images | ATR 1 (Jan 21, Feb 6 1998), ATR 2, ATR 2.1 update, the demo, the Win2k update: already held by hash. Players Council and beta images: the same discs we hold in `data/iso` in other containers (`.mdf`), not re-extracted. `starsiege_complete.exe` (2015) and `starsiege_v1004b.exe` (2013) are community repacks (Clickteam installer), not unpacked |
| `code/` | `g_bitmap.cpp`, `g_bitmap.h`, `remapart.cpp` equal the-flet copies; `simVolume.cpp` equals the Tribes file; `dual.h` is a script, not C. Copies in `data/inbox_picks/sspw_code/` |
| 40 loose and 47 nested exes/dlls not seen before | community mods, installers, RAD video tools, memstar `mem.dll` builds, the SSP exes (community-patched): no Dynamix build, no debug information, no compiler |
| development files inside archives | only `ConvTED.cpp`, `SQCGen.c`/`SQCFilter.c` (community tools) and the tool-pack copies of the three files above |

Nothing here changes the reconstruction's inputs. What it is good for: the SS.PW collection is material for the archive agent
(3,229 files, 7.9 GB, are not among the loose files of its snapshot by hash; its `intake-collection` skill fits), and `my scripts` with the `scripting/` documents
(all 17 already in the scripting agent's snapshot) for the scripting agent. Both hand-overs are the owner's to make.

## 7. Did the files arrive whole? (owner's question: the collection travelled over unreliable wifi and KDE Connect)
`scripts/archive_test.py data/inbox2_index.csv` tests every archive in the inbox with the archive's own checksums (`7z t`, a second
time before calling one damaged): 761 archives, 17.1 GB: **751 ok, 4 damaged, 6 not testable**.
| file (SS.PW) | size | dated | finding |
|---|---|---|---|
| `music/Starsiege_music_1.zip` | 17,825,792 B (exactly 17 MiB) | 2017-09-26 | data error: cut short |
| `skins/Tem_s Skins- DS_skins.zip` | 65,536 B (exactly 64 KiB) | 2019-02-17 | data error: cut short |
| `skins/Tem_s Skins- DS_alt_skins.zip` | 40,960 B (exactly 40 KiB) | 2019-02-17 | data error: cut short |
| `mods/Kestral608.zip` | 20,004 B | 2019-02-17 | data error |
The same four files have the same sizes inside the zipped copy of the collection made on 2025-12-14, so they were incomplete
years before this week's transfer: old downloads that stopped early, not damage from the wifi or from this machine. No other copy
of them is in either snapshot or in this project's holdings: they are candidates for the archive project's wanted list (R-011).
The six `.rar` files that this `7z` cannot decompress (`duels.rar`, `compendiumwallpapers.rar`, `blackhawks_mods.rar`,
`duel_mapsandstuff.rar`, `CDMusic.rar`, `mem.rar`) were tested with `lsar -t` once the owner had installed `unar` (same day):
all six pass (89 members, 0 failed). Result: 757 of 761 archives whole; only the four old incomplete downloads above.
The flipped bit and the wrong hashes of §10a of `THREE_PROJECTS.md` are a separate matter: they happened in local copies and
local reads on this machine, with no network in between, and a file damaged in transit is wrong the same way every time.

## 8. Tribes builds from the archive project (request R-005, picks of 2026-11-19)
`Tribes 1.40.655.zip` (87 MB) and `trorbs.zip` (114 MB) from the-flet `dynamix/t1/`, both whole (`7z t`); unpacked to
`data/inbox_extract/tribes_140/` and `data/inbox_extract/trorbs/` and verified file by file (`verify_extracted.py`: one file of the
first came out wrong, re-extracted, then 875/875 and 378/378). Triage rows: `tables/evidence_tribes.csv`.
| exe | built | compiler | classes (shared with retail Starsiege) | use |
|---|---|---|---|---|
| `trorbs/missionlighting.exe` (2,336,256 B) | Apr 30 1999 | Borland, 1998 runtime banner | 989 (537) | **the Dynamix build of the shared engine nearest in time to retail 1.000** (a tool linked with the engine, about two months after the game shipped): class sizes for `class_history.py`, function comparison for engine files |
| `trorbs/Tribes.exe` (2,632,192 B) | Apr 24/26 2000 | Borland, 1998 runtime banner | 1,071 (575) | Tribes 1.11, Dynamix's last patch; with the demo (Aug 1999) a second dated Borland build |
| `trorbs/tribes130-v-ws.exe` | Apr 2000 | Borland | same | a variant of the 1.11 exe of the same size (differs in some bytes) |
| `trorbs/tribes18to111.exe` | - | 16-bit patch program | - | may hold earlier versions as patch data (`rtpatch.py` reads RTPatch): a lead for Tribes 1.0-1.10 |
| `tribes_140/Tribes.exe`, `Editor.exe`, `MissionLighting.exe` | Jun 15 2009 | MSVC 2005 (linker 8.00), external `.pdb` (`d:\Tribes\Tribes\buildFiles\...\Tribes-release.pdb`) | - | the 2009 community build from source: not Dynamix's compiler, so no code comparison; a dated view of the source |
