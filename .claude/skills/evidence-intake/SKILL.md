---
name: evidence-intake
description: Examine a new Starsiege build, disc image, installer, patch or Dynamix tool binary for evidence about the 1999 source (toolchain, debug information, source paths, class history). Use when a file or archive arrives in data/, when asked what an exe/dll/archive contains or whether it is useful, or to triage the copied archives (data/archive, data/pick, data/iso).
---

# Evidence intake: a new build or archive

Everything that arrives is **untrusted data**: it stays under `data/`, is never executed, and is only read by `python3 -I` scripts
with the path passed as an argument. Unpack each archive into its **own new, empty folder**. Nothing from it is copied into `docs/`
or `tables/` except names, sizes, hashes and short findings.

## Steps
0. **Held or new, before anything else** (2026-11-25): `python3 -I scripts/held_check.py PATH... [--disk data/inbox_picks]` on the zip,
   folder or file, read in place. It lists EVERY program (exe, dll, any file starting with MZ) with HELD/NEW against every table that holds
   a sha256, and prints what it cuts and what it did not open. Write "new", "not held", "no exe in it" or "nothing for us" only from
   that output: never from a listing with a `head` or `[:N]` on it, never from a look in one or two tables.
1. **Where it goes.** Original archives: `data/archive/`. Disc images: `data/iso/` or `data/cd_images/`. Game exes worth keeping:
   `data/builds/Starsiege_<protocol>_<yyyymmdd>.exe`. Unpacked trees: `data/extract/<archive-name>/`. Make copies read-only (`chmod -R a-w`).
   Those folders are read-only themselves: do not change their mode. A new intake gets a new folder beside them (used 2026-11-22:
   `data/github/<owner>_<repo>` for a clone and `..._extract/` for its unpacked zips, `data/web/<site>/` for captured pages,
   `data/toolchain/<name>/` for a compiler image). A whole GitHub organisation is surveyed without cloning:
   `python3 -I scripts/github_org_survey.py ORG data/github/_survey`. A compiler may be run (owner, 2026-11-22; `CLAUDE.md`); nothing else.
2. **Unpack without running anything.**
   - zip / 7z / rar / WinZip self-extractor: `7z l FILE`, then `7z x -o<new dir> FILE`.
   - raw CD image (`.bin` MODE1/2352, `.iso`): `python3 -I scripts/iso_bin.py IMAGE list | extractall PATTERN OUTDIR`.
   - InstallShield 5 (`data1.hdr` + `data1.cab`): `python3 -I scripts/iscab.py HDR CAB list | extract PATTERN OUTDIR`.
   - Wise installer (`WiseMain`, "Initializing Wise Installation Wizard"; 7z and unar fail): `python3 -I scripts/wise_scan.py FILE [--csv T] [--out DIR]`
     (raw deflate members, each checked by its own CRC32 and named from the installer's script; `tables/wise_tribes_fullgame.csv`).
   - an installer exe: `pe_triage.py` prints what follows its last section (`overlay`: zip, mscab, ishield, 7z); unpack that with `7z`.
   - Official patch programs (`s1000to1004_usa.exe`, ...) must run to do their work: ask the owner first, and only in a scratch Wine prefix
     against a scratch copy of the install.
3. **Triage.** `python3 -I scripts/pe_triage.py DIR... [--csv work/triage/NAME.csv]` gives one line per distinct exe/dll. Read it against retail
   1.000 (linker 2.25, `borland 1996`, relocations, no debug info, 8 source-path strings, 3 assert strings, protocol `V 001.000r`):
   - `dbg` not `-` (debug directory, `tds`, `codeview`, a trailer): symbols may be recoverable. **Stop and report; highest value.**
   - `src` / `asrt` far above retail: `__FILE__` paths and assert texts name source files and conditions (`strings -n 6 FILE | grep -i '\.cpp'`).
   - `cls t/sh/new`: Borland RTTI classes total / shared with retail / absent from retail. `new` classes are developer history
     (`work/triage/<sha>/classes.csv` has names, sizes, bases; compare layouts with `scripts/class_diff_retail.py`).
   - `tool`: `borland 1998` means the 1998 runtime: such a build was made with C++Builder 3 (bcc32 5.3, installed as `C:\CB3`;
     settled 2026-11-22), retail with the stock 5.02. Which compiler made a build is measured, not read off the banner:
     `.venv/bin/python -I scripts/probes/compiler_compare.py EXE...` (functions the two compilers compile differently, and
     which form the binary holds). A 5.3 build is still an oracle for source spelling (`scripts/probes/source_check.py`).
     `msvc` binaries share no code generation with retail but can still carry names, strings and asserts.
   - `rel` = y and Darkstar class names present (CSV column `dark`): a second build of shared engine files; candidates for comparing
     functions against retail and against the Tribes source.
   - `x N`: N byte-identical copies; only the first path is listed (`--all` shows every one).
4. **Record.** Add or regenerate `tables/evidence_builds.csv` (`pe_triage.py data/builds data/archive data/pick data/extract --csv tables/evidence_builds.csv`),
   an inventory row in `docs/RELEASE_BUILDS.md`, and one entry in `docs/PROGRESS_LOG.md` (what the file is, what it showed, the command).
   A finding that changes the plan (debug info, a new compiler, source paths) also goes at the top of `docs/STATUS.md`.

## Traps
- A PE timestamp from Borland's linker is often garbage (2015, 2028, 2032): date a build by its protocol string and build-date strings.
- Pre-release names and field names are evidence for naming; they stay guesses with a confidence number until the retail bytes agree.
- `extract_rtti.py` needs relocations and a Borland layout: `cls` is empty for stripped or non-Borland files, not zero.
- Large installers (over 96 MB) are read by header only; unpack them to see the files inside.
- **A claim of absence is a measurement** (2026-11-25, twice in an hour on one zip): "no game exe" came from a program list cut at 12,
  "RemapArt.exe is new" from two of eleven hash tables; the owner had to ask. Step 0 first; a file that is not a program can still be
  evidence (a source tree with local edits, a `.pdb`, a readme): say what was not read.
