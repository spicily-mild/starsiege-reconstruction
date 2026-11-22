# Notes from the reconstruction for the other projects

Things found while doing other work that another project may need. One dated section per note; each says who it is for, what the
evidence is and what was not checked. A note is information, not a request: nothing here asks for work. Sent on the owner's word.

## N-001 (2026-11-22) For scripting and lab: the community Go tool `vol` writes volumes the game would misread
**What:** `github.com/StarsiegePlayers/vol` (a fork of `iambob314/vol`, Go, nine commits of 2022-07-31 to 2022-08-07, Apache-2.0),
"All-in-one VOL file manipulator Starsiege and Starsiege: Tribes".
**Evidence:** its source was read on 2026-11-22; the tool was not built or run, and no volume it packed was tried in the game.
1. **Packing gives every file the first file's name.** Each entry of a volume's index holds the offset of that file's name in the
   name block. The tool calls this field unknown and writes 0 in it for every entry (`revol.go`). The engine finds a file's name
   through that offset (retail 1.000, the volume reader at 0x562568, a file that is byte-exact in our rebuild). So in a volume
   this tool packed, every entry would point at the first name, and only one file could be found by name.
2. **Re-packing marks compressed files as stored.** On reading, the tool drops each entry's compression type (`vol.go`) and writes
   "none" for all. A volume that held LZH-compressed files would come out with compressed bytes marked as plain.
3. **It cannot read compressed files** (LZH or RLE); its own README says so. Its LZH decoder is unfinished.
**What works instead:** the original Dynamix volume tools (held by the archive). From us, for reading only: `scripts/extract_vol.py`
(stored and LZH items; not in the export, say if it is wanted).
**Not checked:** whether the game really shows one name for all files of such a volume; a game run would settle it.

## N-002 (2026-11-22) For the archive: the history of the community exes, from the public `ss-rerelease` repository
**What:** `github.com/StarsiegePlayers/ss-rerelease` (29 commits; the 2021 community distribution) holds three successive versions
of `Starsiege.exe`. We hold all three by content; this gives each a date and, for one, an author.
**Evidence:** the repository's commit list and file hashes, read through the GitHub API on 2026-11-22; the two older versions were
downloaded once, compared by sha1 with our holdings and deleted again.
| commit | date | commit message | `Starsiege.exe` sha1 | what it is |
|---|---|---|---|---|
| faaa928b | 2020-01-30 | "1.004 Initial Commit" | 175af085fbb022c48fbe2b1a09eed19e84b1c48a | the unpatched 1.004 (the Action Pack build of Aug 13 1999) |
| 0d1b6055 | 2020-02-09 | "OpenGL Hooking Fix (Authored by surprising_steve)" | 55ba354806c644ef6f8c682688808464170f66d3 | the exe known as 1.004r |
| 78341f7e | 2021-07-01 | "Commit 7-1-2021" | 41488b4de4804175b2f5168ea445b94fdb3eabe2 | the exe known as 1.003r; the same commit adds `Starsiege_1004.exe` = 55ba3548... |
- 1.004r differs from 1.004 by a 46-byte change of one import (`wglGetDefaultProcAddress` renamed `glGetTexLevelParameteriv`):
  found here earlier by comparing the two files; the commit above names who made it and when.
- `mem.dll` entered that repository on 2020-03-12 (commit 8313932a, "Add Mem.dll (DDoS and Vista Mouse FIx by NoFiX, TGA Texture
  enhancement by floodyberry)") and was replaced on 2021-07-01. The 2021 `mem.dll` (361,984 B) and the `dinput.dll` there
  (58,368 B) are versions we do not hold; neither was fetched.
- `github.com/StarsiegePlayers/archive-ss-release` (archived) is a retail 1.000 install: its `Starsiege.exe` is our retail 1.000
  by content, and its six other exe and DLL files are files we hold.
- The organisation has 26 repositories. A list with sizes, kinds and the binaries in each was made without cloning
  (`scripts/github_org_survey.py`; not in the export, say if the list or the tool is wanted).
**Not checked:** the content of the two `-vol` repositories (unpacked volume contents) against any extract.
