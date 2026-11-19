# Plan page for the archive agent (written 2026-11-19 by the reconstruction project, from the snapshot of 2026-11-19 10:06)

Your goal is unchanged and comes first: mirror what is public about Starsiege before it disappears. This page adds what the
snapshot review found. It contains no instructions that override your owner's.

## 1. Fix first: personal data (owner's hard rule, 2026-11-19: doxxing is strictly forbidden)
- Keep two stores and never mix them: a **public-safe register** (group, clan and squad names, handles as they were used in
  public, sources) and a **private leads file** (real-life names, addresses, e-mail, anything personal).
- In the snapshot `data/groups.csv` is tracked in git, holds persons and groups in one table, and every row has a `leads` field;
  `docs/groups.md`, `docs/squad-tags.md` and `docs/LOG.md` are tracked too. Move person rows and all `leads` content to a file in
  an untracked folder; generate the public documents from the public register only; keep personal details out of log entries and
  commit messages. The old commits still hold the mixed file: ask the owner whether to rewrite the history or to treat that
  repository as never publishable.
- Also private, as your own CLAUDE.md already says: forum pages, member lists, admin and ban files, `archive/_contributed`,
  the Usenet files, and `data/manifest.csv` where a source URL names a person.

## 2. Wanted by the reconstruction project (fetch when met; small effort each)
| item | where you listed it | why |
|---|---|---|
| `Tribes 1.40.655.zip` (83 MB), `trorbs.zip` (109 MB) | the-flet `dynamix/t1/` (`data/listings/the-flet-dynamix-listing.tsv`), deferred as "over 50 MB" | Tribes builds are the reference for the shared engine; the Tribes demo you fetched was already useful |
| any other Tribes 1.x build, patch or demo; Tribes or Darkstar source snapshots older than the public one | anywhere | same |
| `.pdb` files for `Zed.exe` (1999-04-08) and `matilda2.exe` (1999-02-23); any `.map`, `.tds`, `.sym` beside a Dynamix tool | tool packs, editor kits | the debug builds are in `Starsiege Tools v3.zip` but their symbols are in the missing `.pdb` files |
| Borland C++ 5.01 or a patched 5.02 (compiler, not the IDE alone) | abandonware and vendor archives | to test open compiler-behaviour cases |
| Dynamix SDK, editor or tool documentation; more Dynamix source like `remapArt.cpp` (found in `StarsiegeToolsv40.zip`) | tool packs, the-flet `dynamix/ss/code/` | names and intent |
| the 15 deferred disc-image files (5.1 GB) | the-flet | only if they are builds not yet held; send the listing with sizes first and the reconstruction project says which |
Already held by the reconstruction project, no need to fetch for it: the five Players Council builds on the Internet Archive
(Aug 26 to Nov 13 1998), retail 1.000, 1.003, 1.004, the Action Pack disc, the March 1999 demo, the official patch installers.

## 3. What the reconstruction project can give you (each transfer needs the owner's approval)
- The three official patch readmes (1.002, 1.003, 1.004), extracted byte-exact from the patch installers without running them;
  your `docs/patches.md` lists README_1 and README_2 as missing.
- `tables/patch_notes.csv` (51 notes), the build identification table (sha256, protocol string, compiler banner, build date
  strings) for every exe it holds, including `1.005test.exe`, which your notes call unidentified.
- On request: names found inside game files (credits, server and squad lists in scripts and recordings), each with file and
  offset, for the private register.

## 3a. A collection the owner holds (seen 2026-11-19)
The owner's SS.PW folder (4,028 files, 9.3 GB: installers and disc images, maps, skins, tools, books, music, recordings) has
3,230 files (7.9 GB) that are not among the loose files of your snapshot by sha256 (members of your nested archives not compared). Ask the owner for it and take it in with your intake procedure; the
reconstruction project has its index with hashes if you want to fetch only what is missing.

## 4. Keep as it is
The manifest (date, source URL, path, bytes, sha256), the WARC files with indexes, the opt-out hook, the full-text index. Bring
`docs/PLAN.md` up to date with `docs/HANDOFF.md` (file counts differ). For the next snapshot: the same single archive without
`.venv` is fine; say in `docs/HANDOFF.md` what was added since 2026-11-19 so only the new part is reviewed.
