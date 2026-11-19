# Task page for the archive agent (reconstruction project, 2026-11-19; from your snapshot of 2026-11-19 10:06)

For the owner to hand over. It proposes how your work and the two other projects fit together (`THREE_PROJECTS.md` in the
reconstruction repo has the whole picture). Your owner's instructions come first; nothing here overrides them.

## 1. Yours
Finding, capturing and organising what exists: sites, files, WARCs, the manifest (date, source, path, bytes, sha256), the
full-text index, catalogues of maps, skins, mods, tools and documents, the wanted list, and the community's history (groups,
squads, public handles). Lost community-made media come first (owner, 2026-11-19). You hold the one collection of community
scripts, maps and documents; the scripting agent reads it there (of its 249 script archives you have 73 so far; see §5).

## 2. People and groups: your register stands as it is (owner, 2026-11-19)
- The register (`data/groups.csv`, `docs/groups.md`, `docs/squad-tags.md`) is part of what is being saved: handles, clan and squad
  names (some are one prominent person's name, or a fictional one), notable figures and their role, and the e-mail address a
  person published with their handle for feedback and outreach, so that a solicited message can still reach a creator.
  Persons and groups in one table is right. An earlier version of this page asked you to split it; that was the
  reconstruction project's misreading and is withdrawn.
- Doxxing stays strictly forbidden, and the owner's test is intent: nothing is shared with malicious intent. Memorials for
  members who were ill or have died hold personal details shared out of respect: preserve them whole and with respect, in
  their own context. Phone numbers and physical addresses are not published, nor is anything that was shared to harm
  someone (the owner knows of none; if you meet one, do not repeat it and tell the owner). Your own rule that forum pages,
  member lists and admin files stay private stays as it is. A count over your 27 tracked text files found no phone-like and no
  postal-address lines (`contact_scan.py`, in the tools you get; it prints counts and line numbers, never the text).
- You are the curator of the register; the other two projects send you names they meet (credits and lists inside game files,
  script authors) with file and position, and may cite your entries.

## 3. Not yours (so the work is not done twice)
| leave to | what |
|---|---|
| reconstruction | saying what a binary is (build, version, compiler, date): send the sha256, get a row back. `docs/patches.md` calls `BaBuild.exe`/`VTList.exe` Borland "from their text only": confirmed (1998 runtime banner). `1.005test.exe` is identified there too |
| reconstruction | reading patch installers, InstallShield cabinets and CD images: it gives you `rtpatch.py`, `iscab.py`, `iso_bin.py` (standard library only, nothing is run), so `innoextract`/`unshield` are not needed for those. The three official patch readmes (you list two as missing) come with them |
| scripting agent | analysing what scripts do and checking scripting documents (your `docs/rock-scripts-notes.md` is that kind of work): you record that the files exist and where from; it records what they do and gives you "checked" marks for the catalogue |

## 4. Wanted by the reconstruction (fetch when met)
| item | where you listed it | why |
|---|---|---|
| `Tribes 1.40.655.zip` (83 MB), `trorbs.zip` (109 MB) | the-flet `dynamix/t1/`, deferred as over 50 MB | Tribes builds are the reference for the shared engine; the Tribes demo you fetched was already useful |
| other Tribes 1.x builds, patches, demos; Tribes or Darkstar source older than the public one | anywhere | same |
| `.pdb` files for `Zed.exe` (1999-04-08) and `matilda2.exe` (1999-02-23); any `.map`, `.tds`, `.sym` beside a Dynamix tool | tool packs, editor kits | the debug builds are held, their symbols are not |
| Borland C++ 5.01 or a patched 5.02 (the compiler) | vendor and abandonware archives | open compiler-behaviour cases |
| Dynamix SDK, editor or tool documentation; more Dynamix source like `remapArt.cpp` | tool packs, the-flet `dynamix/ss/code/` | names and intent |
Not needed for it (already held): the Players Council builds, the ATR builds, the retail discs, 1.003, 1.004, the Action Pack
disc, the March 1999 demo, the official patch installers, the 15 deferred disc images unless one is a build not in that list.

## 5. A collection the owner holds (seen 2026-11-19)
The owner's SS.PW folder (4,023 files, 9.3 GB: installers and disc images, maps, skins, tools, books, music, recordings) has
3,230 files (7.9 GB) that are not among the loose files of your snapshot by sha256 (members of your nested archives not
compared). Ask the owner for it and take it in with your intake procedure; the reconstruction has its hash index.

## 6. What you give and get (exchange folder `C:\starsiege_exchange`, from WSL `/mnt/c/starsiege_exchange`; rules in its `README.md`; you write only into `from_archive/`)
- You give: the manifest; the catalogue; files picked by hash on request.
- You get: identification rows for binaries (`evidence_builds.csv`), `patch_notes.csv`, the readmes, the reader tools, the
  hash-index tools (`inbox_index.py`, `inbox_nested.py`), `contact_scan.py`, and on request names found inside game files (credits, server and
  squad lists in scripts and recordings) with file and offset, for the register.

## 7. Keep as it is
The manifest, the WARC files with indexes, the opt-out hook (register it again after the move, before any fetch), the
full-text index. Bring `docs/PLAN.md` up to date with `docs/HANDOFF.md`. The 5.9 GB disk rule came from the old machine;
ask the owner for the new figure.
