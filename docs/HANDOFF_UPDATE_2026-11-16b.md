# Handoff addendum (2026-11-16, late evening)

Read `HANDOFF.md` first; this file overrides it where they differ.

## Done this session
- **IDA v3 IDC applied** to `C:\claude\other_starsiege_files\Starsiege_1004.exe.i64`.
  IDA reported "24 functions renamed" (the v3 script adds 25 energy/shield names; one was
  presumably already named or unchanged) and "Database has been saved". Method: the database was
  already open; Alt+F7, typed `C:\claude\apply_starsiege_names_v3.idc`, Enter, OK on the warning
  dialog, Ctrl+W. The dialog was visible to screenshots this time.
- No `.i64` backup was taken before v3 (the v2 backup `Starsiege_1004_before_v2.i64` still exists).
  If a rollback is needed, re-open that backup and re-run v2.
- Device link: `C:\claude` must be re-granted each session (`device_request_folder_access`).
  Computer-use access to IDA: resolve the name "IDA Free 9.5" (not "IDA Free").

## Open problems
Item 1 of `HANDOFF.md` section 6 is finished. Next in priority order:
2. Recordings: per-class ghost `unpackUpdate` (`RECORDING_FORMAT.md`).
3. Owner-confirmed systems still to trace (`COMPONENTS.md` "Open").
4. Official 1.004 diff (ask the owner first).
5. Order handlers (`applyOrder*` 0x4AFA8C-0x4B035C).
