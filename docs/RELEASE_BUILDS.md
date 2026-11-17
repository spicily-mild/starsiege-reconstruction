# Starsiege builds and media available (owner's archive)

Status 2026-11-16 (updated after 7-Zip was installed on the PC). The owner added `C:\claude\other_starsiege_files` (reachable through the device link). The archives are not copied into the project; this records what they contain and how to read them.

## Archive inventory
| item | type | contents / notes |
|---|---|---|
| `STARSIEGE1 - English.zip` | raw CD image (`.bin/.cue`, MODE1/2352 + 6 audio tracks) | **retail 1.000 CD**: InstallShield 5 cabinet `SETUP/DATA1.CAB` (753 files), movies, extras (two recordings, AI TDM missions, skins), AT&T/IE/Netscape bundles |
| `STARSIEGE2 - English.zip` | raw CD image | disc 2 (converted and listed; contents not yet examined) |
| `STARSIEGE - English (Action Pack).zip` | raw CD image | Action Pack re-release (conversion still running at the end of this session) |
| `Players Council Aug 26 1998.zip` | raw CD image, 37 MB | **pre-release test build** (labelled ATR2): WinZip self-extractor holding an InstallShield setup *and* the game files uncompressed (109 entries), design documents, plus `ATR2_SER.ZIP` server pack |
| `Players Council Sep 18 / Oct 7 / Oct 28 / Nov 13 / Dec 11 1998.zip` | raw CD images | later Players Council test builds: InstallShield `data1.cab` installers (Oct 28, Nov 13, Dec 11) or loose files (Sep 18, Oct 7). All read; exes in the table below. Oct 28 also has seven campaign cut-scene recordings; Oct 7 has `Daves_Example.rec` (an older recording format with no version string) |
| `Beta Disk 1/2 Jan 11 1999.zip` | raw CD images | January 1999 beta. Disk 1: InstallShield `data1.hdr`/`data1.cab` (380 files); exe read. Disk 2: data only (listed) |
| `ATR 1 (Jan 21 1998).exe`, `ATR 1 (Feb 6 1998).exe`, `ATR 2 (July 31 1998).exe`, `ATR 2.1 (Update).exe`, `ATR 2.1 Promotional.zip` | installers / CD image | earlier "ATR" test builds. `ATR 2 (July 31 1998).exe` is a zip holding the same Jul 21/Aug 3-era game (`V 000.147r`); `ATR 1 (Feb 6 1998)` is a zip around an InstallShield setup (not yet examined); `ATR 1 (Jan 21 1998)` and `ATR 2.1 (Update)` are other installer types (not opened) |
| `Starsiege - Demo.exe` | installer | **demo, build Mar 26 1999, protocol `V 001.000r`**: zip around an InstallShield setup. Ships `recordings\war_1.rec`, a **1.000-protocol recording** (see `RECORDING_FORMAT.md`) |
| `s1to1002.exe`, `s1000to1003usa.exe`, `s1002to1003usa.exe`, `s1003to1004_usa.exe`, `s1000to1004_usa.exe`, `s1000to1004_uk.exe`, `s1002to1004_oem.exe` | official patches | Dynamix/Sierra patch programs (the install ships `patchw32.dll`, i.e. RTPatch). Applying `s1000to1004_usa.exe` to the retail exe would give an **official, unmodified 1.004** to compare with the community-patched one |
| `Starsiegewin2k_us.exe` | patch | Windows 2000 compatibility patch |
| `STARSIEGE VAULT -2015 Sirus.7z` | 7z (LZMA) | community collection, read with 7-Zip. Holds `SSINSTALL-ALL.exe` (406 MB), `2845setup.exe` (653 MB), `Starsiege_HD_Glow.exe`, `s1000to1004_usa.exe`, `sspatch1002US.exe`, mapping tools (ZEDs, picaNew, VX volume tool) and `1.005test.exe`. That last one is a 77 KB Win32 stub (linked Jul 6 2000) with a 1.7 MB compressed overlay in a format I did not identify; it carries no `V 00x` string |

## Executables identified so far
The network protocol string (`V 000.xxxr`) moves with every test build, so it dates recordings.

| exe | build string | net protocol | size | sha256 (prefix) | source |
|---|---|---|---|---|---|
| ATR2 pre-release | Jul 21 / Aug 3 1998 | `V 000.147r` | 2,357,248–2,357,760 | `0ae7f6209d98` (Aug 3 game) | `ATR 2 (July 31 1998).exe`, Players Council Aug 26 1998 |
| Players Council | Sep 18 1998 | `V 000.183r` | 2,527,232 | `2e24843aad02` | Sep 18 disc, `Starsiege\rbStarsiege.exe` |
| Players Council | Oct 7 1998 | `V 000.198r` | 2,643,456 | `8dd4556257a5` | Oct 7 disc, `Starsiege\starsiege.exe` |
| Players Council | Oct 26 1998 | `V 000.215r` | 2,909,184 | `7543941f6793` | Oct 28 disc, `data1.cab` |
| Players Council | Nov 12 1998 | `V 000.230r` | 2,968,064 | `52b4f2ff97b5` | Nov 13 disc, `data1.cab` |
| Players Council | Dec 10 1998 | `V 000.249r` | 3,100,672 | `de013e37806d` | Dec 11 disc, `data1.cab` |
| beta | Jan 8 1999 | `V 000.263r` | 3,107,840 | `c5de6bce317c` | Beta Disk 1 Jan 11 1999, `data1.cab` |
| **retail 1.000** | **Feb 20 1999** | `V 001.000r` | 3,442,688 | `42569d340884` | STARSIEGE1 CD, `DATA1.CAB\Starsiege.exe` |
| demo | Mar 26 1999 | `V 001.000r` | 3,444,736 | `13fe836be062` | `Starsiege - Demo.exe` |
| community-patched 1.003 | Jun 7 1999 | `V 001.000r` | 3,545,600 | `7dde1c9cfbdd` | owner's install |
| community-patched 1.004 (project exe) | Aug 13 1999 | `V 001.000r` | 3,615,232 | `59f6d94e38d3` | project file |

The retail exe comes straight from the original CD, so it is the first **unmodified** Dynamix build available to the project.

**Recording protocol.** The four recordings shipped with the game use `V 000.305r`. That falls between the Jan 8 1999 beta (0.263) and retail (1.000), and **no 0.305 exe is in the archive.** This matters less than expected: the demo's `war_1.rec` is a 1.000 recording that matches the retail exe, and the packet layout turned out to be the same in both protocols as far as it has been decoded (`RECORDING_FORMAT.md`).

## Cross-build match: 1.004 ↔ retail 1.000
`crossbuild_match.py out out1000 out/crossbuild_1004_1000.csv` pairs **7,117** functions (vtable 2,466, callee 2,342, gap 1,747, strings 562). That is fewer than the 8,789 pairs against 1.003, because the retail exe has no IDA function list: its 13,376 function starts come from `analyze_binary.py` alone.

## Other useful contents
- The retail cab holds the stock server configurations (`Server_DM_ALL.cs`, `Server_CTF.cs`, `Server_WAR.cs`, …; `Server_DM_ALL.cs` is the file Rock's Turkey Shoot config runs), `scripts.vol`, `Launch.exe`, `InfiniteSpawn.exe` and `RemapArt.exe`.
- The Aug 1998 build includes Dynamix's own documents: "Herc Systems and Tactics", "Vehicles And Weapons", "Shell", "Release" notes, "Known Issues", "Skins", "Input", and readme files for the DM/TDM/CTF/KOTH/SWARM modes. These are game-design sources to check findings against.
- The Aug 1998 server pack has per-mode server scripts (KOTH, SWARM and CTF on ports 28001–28009) and its own `Starsiege.exe` (same Aug 3 build string, different binary).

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
