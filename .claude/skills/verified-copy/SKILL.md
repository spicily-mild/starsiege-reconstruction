---
name: verified-copy
description: Copy, move, unpack, back up or restore files on this machine without losing or silently damaging them. Use before any copy or move of files that matter (collections, builds, archives, a whole project folder, backups), when a tool reports a file as changed, different or new, and before deleting anything because "it was copied".
---

# Copies that can be trusted

**Why this exists.** On 2026-11-19 this machine (the Windows PC with WSL2 that all three Starsiege projects run on) wrote a
567 MB copy that differed from its source by one flipped bit, and hashed three unchanged files wrong once each. The copy had
passed its check because the check read the data back from memory, not from the disk. Faulty memory is the likely cause; the
owner tests the hardware. Until the owner says it is fixed, treat every copy and every single hash as possibly wrong. The
rules stay good practice afterwards.

The tools are standard-library Python. In the reconstruction repo they are `scripts/safe_copy.py`, `scripts/index_verify.py`,
`scripts/backup_data.py`; for the other two projects they are in `<exchange folder>/from_reconstruction/both/scripts/`
(`/mnt/c/starsiege_exchange/...` in WSL, `C:\starsiege_exchange\...` on Windows, where `python3 -I` is `python -I`).

## Rules
1. **Copy with `safe_copy.py SRC DEST`**, not with `cp`, `mv`, `rsync` or a file manager, when the files matter. It never
   overwrites and never deletes, hashes the source twice, reads every copy back from the disk, and tries three times.
2. **Never move across disks.** Copy, verify, keep the original. A move deletes the source after a check that may have read
   memory.
3. **Do not delete an original because it was copied** (the old machines, `C:\starsiege_inbox`, a phone, a download) until
   `safe_copy.py SRC DEST --verify-only` has passed on two different days (after a restart on Windows).
4. **One hash is not proof.** After writing a hash list or manifest, read it back: `index_verify.py LIST.csv` (any CSV with a
   `sha256` column and a `path`, `local_path`, `name` or `file` column; `--root DIR` for relative paths). `INDEX WRONG` with an
   old file date means the list was written from a bad read: `--fix` corrects it. `UNSTABLE` means two reads differed: stop,
   tell the owner.
5. **A tool says a file changed, is different, or is new: read it again before you believe it or act on it.** One of this
   project's counts was off by one for hours because of a single bad read.
6. **Archives carry their own check: use it.** `7z t FILE` (zip, 7z, rar), `gzip -t FILE`: test the source before you copy or
   unpack, and the copy afterwards. **Unpacking is a copy too** (a 1.3 GB file came out of a tar with two flipped bits here):
   after unpacking a zip, 7z or rar run `verify_extracted.py ARCHIVE DIR`; after a tar compare the tree with a sha256 list
   from the source (`index_verify.py LIST.csv --root DIR`). A wrong file is unpacked again alone and checked again.
7. **A destination is a new, empty folder.** All three projects have `CLAUDE.md`, `docs/HANDOFF.md` and `scripts/`: a copy or
   restore aimed at an existing project merges into it and overwrites files of the same name.
8. **A clean-up deletes only what your own tool wrote**, matched by its exact name pattern, in your own subfolder. Shared
   places (`C:\starsiege_backup`, the exchange folder, the inbox) hold other projects' and the owner's files.
9. **git is the safest store you have:** commit before a risky step; `git fsck --full` after anything strange; a bundle is
   verified when it is written and its sha256 is kept beside it.

## What to report
For a copy: the last line of `safe_copy.py` (copied, already equal, different, unstable, missing). `different`, `unstable` or
`missing` above zero is not "done": say which files, and leave both sides as they are until it is understood.
