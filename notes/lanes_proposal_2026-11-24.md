# Proposal: lanes that can run at the same time (lead, 2026-11-24; owner asked "ideas to concurrently run work that is cheap or high value")
ACCEPTED by the owner 2026-11-24 ("We will make sure your recommendations are followed for the next session"): the Recommendation at the end is the
instruction, written as START HERE in STATUS "Next" (the order lives there; this file explains).
Figures: next_targets.py / gap_owner.py / class_queue.py / work_coverage.py / blockers.csv as of commit c274a6b.

## What collides
- `tools/swaps.txt` and the gate: one writer (the lead). Agents use `SS_WORK=work/<name>` and a swaps copy; check_state is serialized (flock).
- `recon/include`: only the headers agent edits; matchers send change requests (or use a light private header, as simCameraOrbit_t.h).
- The delinker (`scripts/delink_retail.py`, `omf_communal.py`): a toolchain agent that edits it must NOT run beside agents that relink.
  Lane A therefore runs before B/C, or beside read-only lanes only. (2026-11-24 slip: commit by path while an agent works.)

## Lane A: harness, ONE toolchain agent (cheap per byte: the code is already exact)
blockers.csv holds 101,455 B of function-exact code that waits (49 rows; 14,459 B of it toolPlugin, parked by the owner). Today's
mid-dword device freed 7,566 B with one agent. Next devices / retests, by row:
- A1 "_DATA in two pieces or out of order": netCSDelegate_p2 3,081 B (pointers 0x713dd8 + strings from 0x71407f), optionsDelegate head
  6,464 B (function-local statics 0x6e3d3c-0x6e3d70 between), vehCust p4b 286 B, glidesfc_p12, vehicle_p1 260 B.
  Gate: netCSDelegate_p2 swaps, ALL CHECKS PASSED, fires on none of the 618 lines. Stop: two rounds.
- A2 retest with the mid-dword device every row whose reason is literals: herc_p1 1,258 B, simCameraOrbit onAdd/onSimActionEvent
  1,340 B, staticShape_p3 processArguments 119 B, snowfall's end part (3,768 B waits on renderSnow too), the GUI tail parts (icdel).

## Lane B: Tribes files, one matcher agent per file (skill backport), independent files
B1 grdRender 21.1 KB (brief: grdRender_brief_2026-11-24.md; 3 compile errors: GridBlock cover bitmap -> headers request).
B2 gOGLTx 15.2 KB (26 errors: the 1999 texture cache; June 1999 object has 76 functions). B3 FearDynamicDataPlugin 17.4 KB (13 of 63
functions named). B4 soundFX 7.9 KB (with queue row Sfx::Manager+SoundEvent). B5 dlgIRCChat 5.9 KB (with SimGui::Delegate tail).
Each: `msvc1999_check.py locals` first for engine files; bounds from blockmap, not from split_map.

## Lane C: class runs (workflow starsiege-classruns, sonnet, own folders; waves of five were allowed)
Corrected queue: Projectile 27.3 KB (fork header names), Flyer 46.7 KB, HudBaseCtrl 29.3 KB, Turret 16.0 KB, HudMtrCtrl 65.0 KB
(15 large functions: later). CHECK FIRST: "Redbook" 32.5 KB unstarted although redbook.cpp and redbookPlugin.cpp are swapped: the label
is probably wrong (scattered range 0x425a84-0x5a5084); one blockmap look before anyone runs it.

## Lane D: read-only, cheapest model, no relink (can run beside anything)
D1 the 980 June 1999 names onto retail's unnamed engine functions (table + sample check by the lead). D2 the about 50 debug texts of
the pre-releases that name game-layer functions (NAMES_WANTED section 8): function in that build -> retail function -> name (guess,
confidence). D3 bounds for the 14 CUT SHORT? files and owners for the 19 BLIND ranges (work_coverage.py; blockmap each): makes lane
B/C briefs correct. D4 briefs (make_brief.py) for the next class runs.

## Recommendation (question 2)
Stage 1, three agents: A (toolchain, alone on the delinker) + D (one cheap agent: D3 first, then D1) + B1 grdRender (matcher; it uses
port_file.py per function and leaves the relink to the lead after A is done). Stage 2 after A: a wave of five (B2, B3, B4, Projectile,
Turret). The lead only briefs, gates and commits, from a fresh context after /clear.
