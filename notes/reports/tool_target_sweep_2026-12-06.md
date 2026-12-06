# scripts/target_sweep.py (2026-12-06, builder report)

Tool: for every function counted exact outside the relink (second tier, functional rows, or swapped files) each call and global fixup is
compared with the retail dword at the paired place; the name's expected address comes from the relink map (work/retail_relink/x.map,
names demangled with borland_demangle) and the publics of the swapped objects, then confident rows of function_names_retail.csv; Windows
API names through the retail import table (thunk `jmp [slot]`). Output tables/target_sweep.csv, summary on stdout, leave-out line last.

Usage:
- `.venv/bin/python -I scripts/target_sweep.py --tier all` (second + functional; 90 s; writes tables/target_sweep.csv)
- `... --tier swapped --every 33` (the no-false-alarm truth; 5 s)
- `... --file recon-stem-or-path/code/X.cpp` (every EXACT/CALLS function of one file; a function tu_report cannot place by bytes is placed by its name in the map)
Set `SS_WORK`/`--work` for the scratch folder (used here: work/t190/target_sweep).

## Gate (round 1, no fix round needed)
- Truth 1: 41 swapped files (every 33rd of 1359 active lines), 435 functions, 78,712 B, 1855 fixups (1011 judged): WRONG 0, UNKNOWN 0.
  The first run had 96 UNKNOWN (9.5%), all API thunks; fixed in the same round by reading the import table (no WRONG, so no second measurement round used).
- Truth 2: three seeded copies in work/t190/target_sweep/program/code, 3 of 3 WRONG with the right names:
  1. `sed 's/stepIfDue();/tick();/' recon/program/code/herc_p1f.cpp`: expected 0x49afbc Herc::tick, retail 0x49af74 = Herc::stepIfDue.
  2. `sed 's/return Vehicle::processQuery(q)/return SimMovement::processQuery(q)/' herc_p1f.cpp`: expected 0x57f8e4 SimObject::processQuery, retail 0x46c7dc = Vehicle::processQuery.
  3. `sed '0,/if (hudChatShowAlways)/s//if (hudChatShowOverride)/' simGuiHudChat_p3.cpp` (onRender): expected 0x6dc6f5, retail 0x6dc6f4.
  (A first seed replacing stricmp by strcmp showed no fixup at all: the compiler inlines strcmp; dropped.)
- Command: `.venv/bin/python -I scripts/target_sweep.py --file work/t190/target_sweep/program/code/seedN_*.cpp`.

## Rate (tables/target_sweep.csv, same run, functions / bytes)
| tier | rows | judged | OK | OK-WITH-UNKNOWN | WRONG |
|---|---|---|---|---|---|
| second | 100 of 102 | 100 / 23,910 B | 88 / 21,923 | 11 / 1,435 | 1 / 552 |
| functional | 85 of 93 | 85 / 52,730 B | 68 / 35,664 | 15 / 14,562 | 2 / 2,504 |
Fixups: second 1007 (533 ok, 1 wrong, 14 unknown = 2.6% of judged, 339 local, 120 communal/xt); functional 1049 (587 ok, 6 wrong, 42 unknown = 6.6%, 255 local, 159 communal/xt). Unpaired 0 in both.

## Left out (counts)
second: 2 twin rows whose symbol was not found in the compiled twin object; functional: 8 rows tu_report does not place; 8 fixups outside any public function;
communal/xt and own-segment fixups are counted, not judged (second 120/339, functional 159/255).

## Findings (about our records)
1. second_tier.csv 0x5a36dc ToolPlugin::FopenOrSave (recon toolPlugin, 552 B): `operator delete(void*)` in our source, retail calls 0x44854c = operator delete[](void*) (quirk C48 kind). Shown by `--tier second | grep WRONG` (or CSV row).
2. functional.csv 0x42af98 Navigator::sub_42af98 (aiManeuver_p44, 1204 B) and 0x42cb64 Navigator::sub_42cb64 (aiManeuver_p45): our call order is `_sin` then `_cos` (m_sin(a)*85, m_cos(a)*85), retail reaches 0x6ad8b0 (_cos) first and 0x6ae0a4 (_sin) second at each pair: 4 wrong fixups in the first, 2 in the second. funcdiff -S reads 100% because both calls normalise to `call A`. Shown by `--tier functional | grep WRONG`; verify with `funcdiff.py <obj> sub_42af98 0x42af98 --json`.
3. Unknown names that reach one retail address under two names (not in the relink map): 0x74c2cc _gSquadSlots / _squadDefs, 0x74c2dc _gSelectVehicleA / _squadVehicles, 0x74d85c _gFlag_74d85c / _gPlaybackMode; also `_gSquadTable` x3 at 0x74c16c where the tables say `_gSaveGame`, and `axisSet(Axis*,...)` vs table `axisSet(CamAxis*,...)` at 0x483d68. Same command.

## Friction
- tu_report leaves small functions UNPLACED (bytes occur many times), so --file needs the map-name fallback; second-tier rows are placed by the table address.
- The first full run placed 78 functional rows, later runs 85 (identical to each other): other builders edit recon/ and tables meanwhile; not investigated.
- fixups() drops the OMF displacement field; taken as 0 (no false alarm in 1011 judged fixups).
- The map is a work/ file (stale when no check_state --full ran); its date is printed on the last line.
