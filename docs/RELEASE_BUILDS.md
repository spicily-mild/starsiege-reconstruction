# Starsiege builds and media available (owner's archive)

Status 2026-11-16 (updated after 7-Zip was installed on the PC). The owner added `C:\claude\other_starsiege_files` (reachable through the device link). The archives are not copied into the project; this records what they contain and how to read them.

## Archive inventory
| item | type | contents / notes |
|---|---|---|
| `STARSIEGE1 - English.zip` | raw CD image (`.bin/.cue`, MODE1/2352 + 6 audio tracks) | **retail 1.000 CD**: InstallShield 5 cabinet `SETUP/DATA1.CAB` (753 files), movies, extras (two recordings, AI TDM missions, skins), AT&T/IE/Netscape bundles |
| `STARSIEGE2 - English.zip` | raw CD image | disc 2 (converted and listed; contents not yet examined) |
| `STARSIEGE - English (Action Pack).zip` | raw CD image | Action Pack re-release. **Examined 2026-11-18** (image in `data/iso`, cabinet and its exes/dlls in `data/extract/actionpack/`; the 763 data files of the cabinet are listed in `work/triage/actionpack_list.txt`, not unpacked). InstallShield `setup\data1.hdr`/`data1.cab` holds **`Starsiege.exe`, build Aug 13 1999, 3,615,232 B: the project's 1.004 exe without its 46 patched bytes** (table below), plus `texTable.exe`, `vt.exe`, `vtList.exe`, `extract.exe`, `RemapArt.exe`, `patchw32.dll` |
| `Players Council Aug 26 1998.zip` | raw CD image, 37 MB | **pre-release test build** (labelled ATR2): WinZip self-extractor holding an InstallShield setup *and* the game files uncompressed (109 entries), design documents, plus `ATR2_SER.ZIP` server pack. **Examined 2026-11-18** (`data/extract/pc_19980826/`): the disc's `STARSIEG.EXE` is the same file as on the ATR 2.1 Promotional disc (sha256 `bd024ef021d4`); its game exe is the Aug 3 1998 build already in `data/builds`; `ATR2_SER.ZIP` holds a second, different Aug 3 1998 exe (server pack) |
| `Players Council Sep 18 / Oct 7 / Oct 28 / Nov 13 / Dec 11 1998.zip` | raw CD images | later Players Council test builds: InstallShield `data1.cab` installers (Oct 28, Nov 13, Dec 11) or loose files (Sep 18, Oct 7). All read; exes in the table below. Oct 28 also has seven campaign cut-scene recordings; Oct 7 has `Daves_Example.rec` (an older recording format with no version string). Examined; the Oct 28, Nov 13, Dec 11 cabinets are unpacked whole in `data/extract/pick_oct28`, `pick_nov13`, `pick_dec11` (2026-11-18) |
| `Beta Disk 1/2 Jan 11 1999.zip` | raw CD images | January 1999 beta. Disk 1: InstallShield `data1.hdr`/`data1.cab` (380 files); exe read. Disk 2: data only (listed). Disk 1 examined, cabinet unpacked whole in `data/extract/pick_beta1` (2026-11-18). Disk 2 not unpacked: its listing (`data/iso/Beta Disk 2 Jan 11 1999.lst.txt`) shows only movies (100 `.smk`) and 20 `.vol` volumes, no program files |
| `ATR 1 (Jan 21 1998).exe` | cabinet self-extractor around an InstallShield setup | **Examined 2026-11-18** (`data/extract/atr1_19980121/`). Game exe is still named **`ES3.exe`**, protocol `V 000.040r`, 1,632,256 B, no build-date string; 804 classes, 235 of them not in retail; `rBdgfx.dll`, `cw3230mt.dll` |
| `ATR 1 (Feb 6 1998).exe` | WinZip self-extractor around an InstallShield setup | **Examined 2026-11-18** (`data/extract/atr1_19980206/`). `es3.exe`, protocol `V 000.064r`, 1,667,072 B; 808 classes, 231 not in retail |
| `ATR 2 (July 31 1998).exe` | WinZip self-extractor, game files loose | **Examined 2026-11-18** (`data/extract/atr2_19980731/`). `Starsiege.exe` build Jul 21 1998, `V 000.147r`, 2,357,248 B; `Skins\RemapSkins.exe`; its 8.7 KB `data1.cab` lists files but holds no data |
| `ATR 2.1 (Update).exe` | 16-bit Windows program (NE), 350 KB | **Read 2026-11-24 with `scripts/rtpatch.py records` (not run):** RTPatch 5 patch "Starsiege ATR2 Patch", 5 MODIFY records (Missions.vol, rBdgfx.dll, scripts.vol, DOCS/Skins.doc, Starsiege.exe). Its `Starsiege.exe` source (2,357,248 B, w1 0x00f93c67, w2 0x2df3ca1a) is build 0147 of Jul 21 1998 and its destination (2,357,760 B, w1 0x59b7a0c1, w2 0x35fadba7) is `Starsiege_atr2_19980803.exe`: both checksums match the files we hold. So "ATR 2.1" is the Aug 3 1998 build, and the update adds no rung to the ladder |
| `ATR 2.1 Promotional.zip` (and the unzipped `.bin`/`.cue` beside it) | raw CD image | **Examined 2026-11-18** (`data/extract/atr21_promo/`): the same `STARSIEG.EXE` installer as the Aug 26 disc (sha256 `bd024ef021d4`), `MENU.EXE`, press kit documents, art, two videos |
| `Starsiege - Demo.exe` | installer | **demo, build Mar 26 1999, protocol `V 001.000r`**: zip around an InstallShield setup. Ships `recordings\war_1.rec`, a **1.000-protocol recording** (see `RECORDING_FORMAT.md`). Examined (exe in `data/builds`) |
| `s1to1002.exe`, `s1000to1003usa.exe`, `s1002to1003usa.exe`, `s1003to1004_usa.exe`, `s1000to1004_usa.exe`, `s1000to1004_uk.exe`, `s1002to1004_oem.exe` | official patches | Dynamix/Sierra patch programs (the install ships `patchw32.dll`, i.e. RTPatch). Applying `s1000to1004_usa.exe` to the retail exe would give an **official, unmodified 1.004** to compare with the community-patched one. **Not opened**: patch programs must run to do their work (owner's decision, WORK_PACKAGES E3). The Action Pack disc now supplies an unpatched Aug 13 1999 exe without running one |
| `Starsiegewin2k_us.exe` | patch | Windows 2000 compatibility patch. **Header only**: MSVC stub with a 3,669,116 B overlay in a format `pe_triage.py` does not identify; not unpacked, not run |
| `STARSIEGE VAULT -2015 Sirus.7z` | 7z (LZMA) | community collection, read with 7-Zip. Holds `SSINSTALL-ALL.exe` (406 MB), `2845setup.exe` (653 MB), `Starsiege_HD_Glow.exe`, `s1000to1004_usa.exe`, `sspatch1002US.exe`, mapping tools (ZEDs, picaNew, VX volume tool) and `1.005test.exe`. That last one is a 77 KB Win32 stub (linked Jul 6 2000) with a 1.7 MB compressed overlay in a format I did not identify; it carries no `V 00x` string |
| `STARSIEGE VAULT -2015 Sirus/` (folder), `DynamixStarsiege/` (folder) | unpacked vault; installed game folder without media | Examined (PROGRESS_LOG, evidence entries of 2026-11-18): tool binaries with assertions, the owner's 1.003 exe |
| `tribesdemo.exe` (the-flet `dynamix/t1/`, from the archive agent's collection) | InstallShield 5 self-extractor | **Examined 2026-11-19.** Holds `Tribes.exe` 2,632,192 B (sha256 `307ca894…`, build strings `Jul 27 1999`/`Aug  9 1999`, Borland with the 1998 runtime banner, relocations, 1,073 RTTI classes, 575 shared with retail Starsiege). Reference only. Copy in `data/inbox_picks/tribes_demo/`; row in `tables/evidence_inbox.csv`. |
| `Tribes 1.40.655.zip`, `trorbs.zip` (the-flet `dynamix/t1/`, picks from the archive project, 2026-11-19) | zip | **Examined 2026-11-19.** Dynamix Borland builds: `missionlighting.exe` (Apr 30 1999, 989 classes, 537 shared with retail Starsiege), Tribes 1.11 `Tribes.exe` (Apr 2000, 1,071 classes, 575 shared) and a variant; a 16-bit patch 1.8 to 1.11; the 2009 community MSVC build 1.40.655. `docs/INBOX_REVIEW_2026-11-19.md` §8, `tables/evidence_tribes.csv`. |
| `Starsiege Tools v3.zip`, `StarsiegeToolsv40.zip` (community tool packs, archive agent's collection) | zip | **Examined 2026-11-19.** Dynamix tools with the Borland 1998 banner (`Vt.exe` 202 classes, `vt.exe`, `VTList`, `Extract`, `BaBuild`, zed tools), MSVC debug builds `Zed.exe` (1999-04-08) and `matilda2.exe` (1999-02-23) with external `.pdb` (not held), and Dynamix source `remapArt.cpp`, `g_bitmap.cpp/.h`. Copies in `data/inbox_picks/`; `docs/INBOX_REVIEW_2026-11-19.md` §2. |
| `github.com/kingtomato/tribes.tools` (community Tribes tool collection; `TribesModels(3DSMax).zip` has a `dbshow/` folder of Dynamix binaries) | git clone, zips | **Examined 2026-11-22.** New: `dBshow.exe` (1998-09-11, 2,141,696 B, 1,165 classes, engine only, optimised build with asserts: release flags plus `-pc -DDEBUG -x -k -r-`), `dMdgfx.dll` (MSVC debug, 1998-03-25, external `.pdb` not held), `dBdgfx.dll` (1998-06-23), `mergerTool.exe`, `picaTool.exe`, `cw3230mt.lib`. No symbols, no source. `dBshow.exe` holds toolPlugin.cpp: a second witness for quirk C10. In `data/github/kingtomato_tribes.tools` and `..._extract/`; PROGRESS_LOG 2026-11-22 "Check this". |
| `Starsiege_1004.exe` (+ `.id2`, `.til`) | the project exe and two IDA side files | Examined; see the table below (differs from the Action Pack exe in 46 bytes) |

## Executables identified so far
The network protocol string (`V 000.xxxr`) moves with every test build, so it dates recordings.

| exe | build string | net protocol | size | sha256 (prefix) | source |
|---|---|---|---|---|---|
| ATR 1 (`ES3.exe`) | none (archive label Jan 21 1998) | `V 000.040r` | 1,632,256 | `860dfda2574f` | `ATR 1 (Jan 21 1998).exe`; `data/builds/Starsiege_0040_19980121.exe` |
| ATR 1 (`es3.exe`) | none (archive label Feb 6 1998) | `V 000.064r` | 1,667,072 | `f163cf3dff7c` | `ATR 1 (Feb 6 1998).exe`; `data/builds/Starsiege_0064_19980206.exe` |
| ATR2 pre-release | Jul 21 1998 | `V 000.147r` | 2,357,248 | `5fa15839d669` | `ATR 2 (July 31 1998).exe`; `data/builds/Starsiege_0147_19980721.exe` |
| ATR2 pre-release | Aug 3 1998 | `V 000.147r` | 2,357,760 | `0ae7f6209d98` | Players Council Aug 26 1998 and ATR 2.1 Promotional discs; `data/builds/Starsiege_atr2_19980803.exe` |
| ATR2 server pack | Aug 3 1998 | `V 000.147r` | 2,357,760 | `395e45b48ce1` | `ATR2_SER.ZIP` on the Aug 26 disc; differs from the game exe of the same date in 1,989,560 bytes; `data/builds/Starsiege_0147_19980803_server.exe` |
| Players Council | Sep 18 1998 | `V 000.183r` | 2,527,232 | `2e24843aad02` | Sep 18 disc, `Starsiege\rbStarsiege.exe` |
| Players Council | Oct 7 1998 | `V 000.198r` | 2,643,456 | `8dd4556257a5` | Oct 7 disc, `Starsiege\starsiege.exe` |
| Players Council | Oct 26 1998 | `V 000.215r` | 2,909,184 | `7543941f6793` | Oct 28 disc, `data1.cab` |
| Players Council | Nov 12 1998 | `V 000.230r` | 2,968,064 | `52b4f2ff97b5` | Nov 13 disc, `data1.cab` |
| Players Council | Dec 10 1998 | `V 000.249r` | 3,100,672 | `de013e37806d` | Dec 11 disc, `data1.cab` |
| beta | Jan 8 1999 | `V 000.263r` | 3,107,840 | `c5de6bce317c` | Beta Disk 1 Jan 11 1999, `data1.cab` |
| **retail 1.000** | **Feb 20 1999** | `V 001.000r` | 3,442,688 | `42569d340884` | STARSIEGE1 CD, `DATA1.CAB\Starsiege.exe` |
| demo | Mar 26 1999 | `V 001.000r` | 3,444,736 | `13fe836be062` | `Starsiege - Demo.exe` |
| community-patched 1.003 | Jun 7 1999 | `V 001.000r` | 3,545,600 | `7dde1c9cfbdd` | owner's install |
| **Action Pack disc** | Aug 13 1999 | `V 001.000r` | 3,615,232 | `a77e83e26d77` | Action Pack CD image, `setup\data1.cab`; `data/builds/Starsiege_1004_19990813_actionpack.exe`. Borland 1996 banner, linker 2.25, relocations, no debug info, 1,322 classes |
| project exe (1.004 with one patch) | Aug 13 1999 | `V 001.000r` | 3,615,232 | `59f6d94e38d3` | project file. **Equal to the Action Pack exe except 46 bytes**: the import name `wglGetDefaultProcAddress` is replaced by `glGetTexLevelParameteriv` (same length) at file offsets 0x32aa5b and 0x32c94b |

The retail exe comes straight from the original CD, so it is the first **unmodified** Dynamix build available to the project.

**Recording protocol.** The four recordings shipped with the game use `V 000.305r`. That falls between the Jan 8 1999 beta (0.263) and retail (1.000), and **no 0.305 exe is in the archive.** This matters less than expected: the demo's `war_1.rec` is a 1.000 recording that matches the retail exe, and the packet layout turned out to be the same in both protocols as far as it has been decoded (`RECORDING_FORMAT.md`).

## Cross-build match: 1.004 ↔ retail 1.000
`crossbuild_match.py out out1000 out/crossbuild_1004_1000.csv` pairs **7,117** functions (vtable 2,466, callee 2,342, gap 1,747, strings 562). That is fewer than the 8,789 pairs against 1.003, because the retail exe has no IDA function list: its 13,376 function starts come from `analyze_binary.py` alone.

## Other useful contents
- The retail cab holds the stock server configurations (`Server_DM_ALL.cs`, `Server_CTF.cs`, `Server_WAR.cs`, …; `Server_DM_ALL.cs` is the file Rock's Turkey Shoot config runs), `scripts.vol`, `Launch.exe`, `InfiniteSpawn.exe` and `RemapArt.exe`.
- The Aug 1998 build includes Dynamix's own documents: "Herc Systems and Tactics", "Vehicles And Weapons", "Shell", "Release" notes, "Known Issues", "Skins", "Input", and readme files for the DM/TDM/CTF/KOTH/SWARM modes. These are game-design sources to check findings against.
- The Aug 1998 server pack has per-mode server scripts (KOTH, SWARM and CTF on ports 28001–28009) and its own `Starsiege.exe` (same Aug 3 build string, different binary).
- **Earlier Dynamix engines (3Space 2 / 2.5, archive R-027, 2026-11-22; rows in `tables/evidence_builds.csv`):** Earthsiege 2 (disc 1996-08-12) `VER95/DBSIM.EXE` (the simulation, 428 RTTI classes) and `VSHELL.EXE` (the shell, 217; "Mar 8 1996"), Borland 1995 runtime, relocations, no debug information; 25 source file names (`damage.cpp`, `pdamage.cpp`, `mechsys.cpp`, `flyersys.cpp`, `gunlist.cpp`, `terrain.cpp`, `vcr.cpp` ...). **Shared with Starsiege retail 1.000: only the stream library** (StreamIO, FileR/W/RWStream, MemRWStream, LZHRStream, RLERStream; the shell's `Herc` 122 B and `Weapon` 10 B are other classes than retail's 3,360 / 608 B). The rest is a different engine generation: TS* shapes, GL* graphics, CTL*/Panel*/HUD*/MFD* gauges, upper-case game types (MECH, FLYER, VEHICLE, PROJECTILE, GUN_BASE, MECH_TYPE_DATA). So it carries no code to compare with retail; its value is design history and naming hints for Starsiege-only HUD and damage classes (guesses only). The Silent Thunder demo on the same disc (`STDEMO.EXE`, 28 shared classes) is in `tables/stdemo_shared_classes.csv` already. Earthsiege 1 files are DOS executables; the CyberStorm patch is not a Borland build.

## Tools written for this (`claude/scripts/`)
- `iso_bin.py`: reads ISO 9660 from raw CD images (2352-byte MODE1/MODE2 sectors or 2048-byte ISOs). Use `list`, `extract <path> <out>`, or `extractall <pattern> <dir>`.
- `iscab.py`: InstallShield cabinet reader (`data1.hdr` + `data1.cab`; stored or deflate-chunked files). Use `list` or `extract <pattern> <dir>`. It extracts the retail cab's 753 files. For the single-file cabinets on the late-1998 discs (header version 0x1000004, no `.hdr`), pass the `.cab` twice; unused table entries are skipped.
- WinZip self-extractors (the Players Council discs) open directly with Python's `zipfile`.

## Getting big files across the device link
The link drops on single transfers near 400 MB, so the work happens on the PC and only the needed files come across. Batch files in `C:\claude` (they read the archives only):
- `convert_isos.bat` + `bin2iso.ps1`: for each disc zip, 7-Zip extracts the `.bin`; a small C# routine (run from PowerShell) copies the first data track's 2048-byte payloads into `C:\claude\iso\<name>.iso`; 7-Zip lists the ISO into `<name>.lst.txt`; the `.bin` is deleted.
- `pick_files.bat`: 7-Zip pulls the chosen exes, cabinets and recordings out of the ISOs (and `1.005test.exe` out of the Vault) into `C:\claude\pick`.
- Older: `extract_cds.bat` / `split_part0.bat` (tar + 100 MB splitting), used before 7-Zip was installed.

Batch files are started through computer use: select the file in the `claude` Explorer window, then click the ribbon's small Open icon. Explorer is granted at the "click" tier, so no typing.

`C:\claude\iso` (about 2 GB) and `C:\claude\cd` can be deleted whenever the owner likes; everything needed has been copied out.

## Python packages (pefile, capstone)
Network installs are off in these sessions; the owner put the wheels in `C:\claude`:
- `pefile-2024.8.26-py3-none-any.whl`: `pip install --break-system-packages --no-index --no-deps <whl>`.
- `capstone-5.0.9-py3-none-musllinux_1_2_x86_64.whl`: a **musl** build that pip refuses on this glibc system. Workaround used:
  1. unzip the wheel;
  2. in `capstone/lib/libcapstone.so`, replace the `DT_NEEDED` string `libc.musl-x86_64.so.1` with `libc.so.6` (NUL-padded);
  3. copy `capstone/` and the `.dist-info` into site-packages.
  
  It then disassembles correctly (it reports internal version 5.0.7). A `manylinux` x86_64 wheel would avoid the patch.

Both have to be reinstalled in each new session (the workspace is not persistent).

## Next
1. Decode the ghost section against the demo recording (`demo_war_1.rec`) using the **retail 1.000** or **demo** exe. That means implementing the per-class `unpackUpdate` readers, starting with the classes the first ghost-always packets create (`RECORDING_FORMAT.md`).
2. Produce an official 1.004 by running `s1000to1004_usa.exe` on a scratch copy of a retail install (Windows only, on the PC). Diffing it against the community-patched 1.004 would isolate the community patches exactly. **Ask the owner first**, because it runs an old installer.
3. Read the Aug 1998 design documents (LibreOffice converts `.doc`) and check the documented systems against the code findings.
4. Optional: the pre-release exe ladder (0.147 → 0.263) can date when individual Starsiege systems first appeared. Cross-build matching against the Jan 1999 beta is the cheapest first step.
