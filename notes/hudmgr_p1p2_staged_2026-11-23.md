# hudManager p1/p2: staged pins and swaps lines (lead, 2026-11-23; apply AFTER the ircview class run is accepted)

Blocker row: tables/blockers.csv "hudManager_p1/p2 (Hud::HudLayout, file A)", 1100 B waiting; report recon/notes/reports/hudmgr_2026-11-22.md
(p1 0x508aa0-0x508e54, p2 0x508e54-0x508fb8; without the pins the relink grew p1 by 128 B).
Checked against retail today: the 4 @$xt$ pins = the RTTI tpids (scripts/xt_pins.py on work/m4/hudManager_p1/p2.obj); every name below
is defined in those objects; every address is a function start in retail (retdis: 0x508fb8 is a bare `ret`, the empty Entry ctor;
0x5090f4 processQuery `xor eax,eax; ret`; 0x5090f8 the TaggedClass dtor (the name table runs 0x5090f4 on for 288 B: two functions)).
Not pinned: the other 8 PIN rows of xt_pins.py (Persistent::Base, SimObject, typeinfo ...): not in the report, other GUI parts link without.
Vtable pins (@Hud@HudLayout@3 data 0x6dc698, TaggedClass @3 data 0x6dc680) are listed in the report but are data: check whether
communal_pins.txt takes data addresses (none of its 24 lines is data) before adding them; if not, leave them and let the relink say.

## Lines for tools/communal_pins.txt
# hudManager p1/p2 (Hud::HudLayout file A, report hudmgr_2026-11-22; checked 2026-11-23)
@$xt$13Hud@HudLayout 508fbc
@$xt$8GWCanvas 47aecc
@$xt$8GWWindow 4470e8
@$xt$41Persistent@%TaggedClass$t13Hud@HudLayout% 50903c
@Hud@HudLayout@Entry@$bctr$qqrv 508fb8
@Hud@HudLayout@$bdtr$qqrv 509014
@Persistent@%TaggedClass$t13Hud@HudLayout%@create$xqqrv 5090ac
@Persistent@%TaggedClass$t13Hud@HudLayout%@dump$xqqrv 5090cc
@Persistent@%TaggedClass$t13Hud@HudLayout%@initFields$xqqrv 5090e8
@Hud@HudLayout@processEvent$qqrpx8SimEvent 5090f0
@Hud@HudLayout@processQuery$qqrp8SimQuery 5090f4
@Persistent@%TaggedClass$t13Hud@HudLayout%@$bdtr$qqrv 5090f8

## Lines for tools/swaps.txt (before hudManager_p4)
recon/program/code/hudManager_p1.cpp 508aa0 6dc274
recon/program/code/hudManager_p2.cpp 508e54 6dc5c8

## Then
tools/check_state --full; on failure scripts/relink_triage.py and scripts/find_pins.py hudManager_p1 (it prints missing pins by bytes);
revert both files if it cannot pass. On a pass: blockers.csv row, PROGRESS_LOG, status_update.py, commit both repos, backup.
