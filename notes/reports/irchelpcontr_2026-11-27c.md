# irchelpcontr run, 2026-11-27 (class run SimGui::GuiIRCConnectControl range 0x4c2d18-0x4c3a18)

## Bounds and what the range is
The queue's Tribes files (fearGuiIRCHelpControl.cpp, fearGuiIRCActiveTextFormat.cpp) are NOT this range: they belong to 0x4c1d3c.. and 0x4c28e0.. (other agents / swapped fearGuiIRCActiveFormat.cpp).
0x4c2d18-0x4c3a18 is ONE Starsiege-only file: the IRC server list, SimGui::GuiIRCServerFancyList (GuiFancyList base, RTTI 896 B, vtable 0x6ce580) + GuiIRCServerScrollList::onWake.
Evidence: first function 0x4c2d18 is the qsort callback reading the byte 0x6ce4ac (file data start, ".sae" 0x6ce4ad follows, as in the swapped sibling fearGuiIRCChannelList.cpp 4bff24 6cd8fc);
0x4c2cd0-0x4c2d17 are GuiTextFormat thunks ending the previous file; 0x4c3a18 is GuiIRCTextEdit's ctor. The file is the exact twin in shape of fearGuiIRCChannelList.cpp (copied its pattern).
Files: recon/program/code/fearGuiIRCHelpControl.cpp (whole file, 17 of 18 functions byte-exact incl. ctor/dtor/onAdd/onRenderCell), recon/program/code/fearGuiIRCHelpControl_p1.cpp (part 1), recon/include/fearGuiIRCHelpControl_p.h.
The draft recon/program/code/fearGuiIRCServerList.cpp (ircconn run) was copied, not edited; it is superseded (same functions).

## Functions
0x4c2d18 compareServers (static, guess) DIFF 55.8% at stop rule: retail keeps the two first strings in stack slots ebp-4/-8 and r in ebx, a2/b2 in esi/edi; we put a1/b1 in registers. Tried: -x vs 0-x, r-first, declaration orders, returns in the r==0 branch, permuter (3 rounds, no gain).
0x4c2db0 ctor EXACT; 0x4c2e64 dtor EXACT; 0x4c2fac onAdd EXACT; 0x4c31a8 clearServers (guess .3) EXACT; 0x4c3204 onRemove EXACT; 0x4c322c sort (slot 66) CALLS (compare address only);
0x4c32a8 addServer (guess) DIFF at stop rule, -S 99.3%: retail name in ebp / port in edi, ours swapped (7 spellings + permuter 3 rounds);
0x4c33e8 selectServer, 0x4c3430 getSelected, 0x4c3450 getSelectedIndex, 0x4c3458 selectRow (guess; fix: `int n = size(); if (n > row)` after `row >= -1`), 0x4c347c getServer, 0x4c3498 onRenderCell (slot 72), 0x4c36a8 getCount, 0x4c36b0 deleteSelected, 0x4c3764 onKeyDown: EXACT;
0x4c377c GuiIRCServerScrollList::onWake CALLS (ctor address). Vector<ServerEntry *> triple 0x4c37e4/0x4c3814/0x4c3830 and the Responder thunks 0x4c3958-0x4c39a7 emitted by the whole-file object (not checked as functions: whole file is TEXT NO because of the two DIFFs).
Layout: +0x360 markBmp, +0x364 servers (Vector, chunk 5), +0x374/378/37c three Resource<GFXFont>; Entry {name, port} strnew copies; default port "6667" (0x6ce559, replaces the .sae header literal slot).

## Parts / gate
Part 1 = fearGuiIRCHelpControl_p1.cpp 0x4c33e8-0x4c37e0 (1016 B, 10 functions EXACT/CALLS), data run 0x6ce55e (mid-dword, "$Gui::NoAutoCreate").
Gate (one run, work/irchelpcontr/check_full.log): the relink fails ONLY on `Unresolved external SimGui::ServerList_g::getCount()/deleteSelected()/...` from swapped optionsDelegate_p1 / optionsDelegate_p5
(stand-in class ServerList_g: SimGui::ServerList_g in p1, global ::ServerList_g in p5). The 52 .text differing bytes are those two files' unresolved calls; p_scane/p_rastdc data diffs follow the failed link.
name_conflicts: 9 UNRESOLVED-AFTER-SWAP, all that. Whole-file / ctor part not attempted (compare and addServer DIFF; the ctor part also needs the callback's static in its object).

## Requests
1. optionsDelegate_t.h / optionsDelegate_p5 stand-in `ServerList_g` (placeholder, blocks the swap): replace by SimGui::GuiIRCServerFancyList from recon/include/fearGuiIRCHelpControl_p.h
   (names: clear->clearServers, addServer, selectServer, getSelected, getSelectedIndex, setSelectedIndex->selectRow, getEntry->getServer, getCount, deleteSelected). Retail evidence: RTTI GuiIRCServerFancyList, vtable 0x6ce580.
   Then add: `recon/program/code/fearGuiIRCHelpControl_p1.cpp 4c33e8 6ce55e` (check _DATA base: port_file prints 6ce559 with the 5 B ".sae" header literal; 6ce55e is its end, mid-dword device).
2. Once addServer (0x4c32a8) and compareServers match, the whole file swaps (base 0x4c2d18, _DATA 0x6ce4ac).

## Lab proposals
none

```records
class_run:
  file: IRC server list (SimGui::GuiIRCServerFancyList; fearGuiIRCHelpControl.cpp, name a guess)
  retail_range: 0x4c2d18-0x4c3a18
  runs: irchelpcontr 2026-11-27c
  written: 18
  exact_swapped: 0 (part 1 0x4c33e8-0x4c37e0 exact, blocked by the ServerList_g stand-in in optionsDelegate_p1/p5)
  exact_waiting: 16
  functional: 0
  diff: 2 (compareServers 0x4c2d18, addServer 0x4c32a8: stop rule)
  left: none unwritten
  report: recon/notes/reports/irchelpcontr_2026-11-27c.md
```
