# Lead tasks prepared during wave 2 (2026-11-22); apply after wave 2 is accepted, then ONE tools/check_state --full

1. joindel: add recon/notes/pins_joindel_2026-11-22.txt to tools/communal_pins.txt, then the three lines
   recon/program/code/joinDelegate_p1.cpp 535400 / joinDelegate_p2.cpp 535574 / joinDelegate_p3.cpp 536da0
   (all functions 100% by accept_run; the agent's relinks grew by text +0x200, BSS -376 without the pins).
2. optdel p5: line `recon/program/code/optionsDelegate_p5.cpp 53a35c 6e47f4` (already in work/optdel/swaps.txt; accept_run
   optdel: 7 functions 100%, 0 unresolved; 0x71d3d0 is InputConfig::Plugin::actionMapTypes).
3. recon/include/esCSDelegate.h: GameInfo::address char[42] -> char[41] (joindel: retail copies 41 bytes, rep movsd x10 + movsb at
   0x536f32 and 0x5375ce; ping stays at +0x58 by alignment). esCSDelegate.cpp is swapped: the check proves nothing moved.
4. TWO-NAMES 1-3 of recon/notes/two_names_plan_2026-11-22.md (vehicle_p.h StaticShape view + Vehicle casts; C4c = PartBC;
   tank_p.h duplicate sub_471854).
5. Later (a refactor of swapped vehicle files, own check): vehicle_m5*.cpp call eight ESNavMarker members as free functions on a
   NavMarker stand-in (sub_4885a8 ESNavMarker::sub_4885a8(bool), sub_488b1c static findEnabled(int, SimManager*), sub_488cb0 /
   sub_488d7c static nextId / prevId(int, uchar, SimManager*), sub_488e48 setEnabled(bool), sub_488e58 setLabel(const char*),
   sub_488ed0 / sub_488ee0 setNavType / setTeamMask; navm report). Renaming both sides lets 0x4885a8 and 0x488b1c (184 B) swap.
