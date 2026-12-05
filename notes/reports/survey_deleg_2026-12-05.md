# Survey deleg 2026-12-05 (Shell delegates: Recruit/Host, WaitRoom, ESCSDelegate)

Windows 0x530e6c-0x5353f8, 0x53bc08-0x53ea88, 0x45cecc-0x4609f0: 68 functions the status table calls unstarted. Measured with try_func strict (then -S) on the whole-file draft (recon/program/code/{esCSDelegate,hostDelegate,waitRoomDelegate,recruitDelegate}.cpp), 2026-12-05. Compiler-made functions (static ctor/dtor, Vector instances, thunks) have no symbol try_func can reach: not measured.

Totals (bytes of the listed functions): 
Totals (bytes): draft_broken 100, draft_diff 21968, draft_same_shape 5320, not_code 388, unwritten 1360; sum 29136.
| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x45cecc | 1788 | ESCSDelegate::sendConnectInfo | draft_diff | 97.7 | 99.1 | esCSDelegate.cpp | 97.7% strict; whole-file draft; class_runs: 97.0% earlier, 4 rounds in wf/wg_escs reports |
| 0x45d5c8 | 2608 | ESCSDelegate::onConnectionAccepted | draft_diff | 53.5 | 87.2 | esCSDelegate.cpp | 53.5% strict now (87.2 lenient); wg_escs lists it as left; real rework, not a spelling round |
| 0x45e0cc | 888 | ESCSDelegate::simConnect | draft_diff | 68.6 | 96.0 | esCSDelegate.cpp | 68.6% strict; left in wg_escs; needs rework |
| 0x45fa54 | 304 | ESCSDelegate::gotGameInfo | draft_same_shape | 100 |  | esCSDelegate.cpp | exact; parked line esCSDelegate_p2 (swaps 1187): needs communal pins @$xt$8StreamIO 460b60/@$xt$9BitStream 460ae4, pinning shifts later files (-80/-40 B); blockers.csv rows 18/94 |
| 0x45fb84 | 116 | ESCSDelegate::getGameInfo | draft_same_shape | 100 |  | esCSDelegate.cpp | exact, same parked part esCSDelegate_p2 (communal pins) |
| 0x45fbf8 | 512 | ESCSDelegate::gotPingInfo | draft_same_shape | 100 |  | esCSDelegate.cpp | exact, same parked part esCSDelegate_p2 (communal pins) |
| 0x45fdf8 | 324 | ESCSDelegate::getPingInfo | draft_diff | 67.8 | 76.5 | esCSDelegate.cpp | 67.8% strict; left in wg_escs |
| 0x45ff3c | 352 | ESCSDelegate::gotMasterServer | draft_diff | 73.0 | 95.3 | esCSDelegate.cpp | 73.0% strict in esCSDelegate.cpp; wf_escs report records a 99.1% variant in tools_wf not merged into the file: first line of a spelling round |
| 0x460180 | 312 | ESCSDelegate::banKick | draft_diff | 38.2 | 51.8 | esCSDelegate.cpp | 38.2% strict; draft far off, left in wg_escs |
| 0x460454 | 120 | ESCSDelegate::activateTransport | draft_diff | 91.7 | 91.7 | esCSDelegate.cpp | 91.7% strict, small |
| 0x4605e4 | 76 | ESCSDelegate::~ESCSDelegate | draft_diff | 68.4 | 68.4 | esCSDelegate.cpp | 68.4% strict (C30 style dtor, 76 B) |
| 0x460630 | 84 |  | unwritten |  |  |  | static ctor of banList/ESC object; compiler-made, no symbol for try_func; escs report: tail compile matched (tailcmp); not in any active part |
| 0x460684 | 28 |  | unwritten |  |  |  | static dtor, compiler-made; same as 0x460630 |
| 0x4606a0 | 108 |  | not_code |  |  |  | type descriptor (tables/export_gaps.csv: a, type descriptor) |
| 0x46070c | 48 |  | unwritten |  |  |  | Vector<SortPair/PlayerInfo> template instance, compiler-made; escs report |
| 0x46073c | 28 |  | unwritten |  |  |  | Vector<PlayerInfo> ctor 28 B, template instance (named in joinDelegate_p.h) |
| 0x460758 | 156 |  | unwritten |  |  |  | Vector template instance (resize 156 B), compiler-made |
| 0x4607f4 | 48 |  | unwritten |  |  |  | Vector<SortPair> instance, compiler-made |
| 0x460824 | 28 |  | unwritten |  |  |  | Vector<SortPair> instance, compiler-made |
| 0x460840 | 152 |  | unwritten |  |  |  | Vector<SortPair> instance, compiler-made |
| 0x4608d8 | 280 |  | not_code |  |  |  | type descriptor (tables/export_gaps.csv: 336 B a, type descriptor) |
| 0x530e6c | 8 | RecruitDelegate Responder thunk | unwritten |  |  | recruitDelegate.cpp | 8 B Responder thunk emitted by C30 with the RecruitDelegate constructor (recruitDelegate.cpp line 18); no symbol for try_func |
| 0x530f68 | 100 | compareNames (static, HostDelegate file) | draft_broken |  |  | hostDelegate.cpp | static comparator not emitted in the object (NO-SYMBOL); swaps line parked (z2): code 100 B short at 0x530f68, "try a public name"; blockers.csv row 100 |
| 0x530fcc | 48 | SimGui::HostDelegate::bctr | draft_same_shape | 100 |  | hostDelegate.cpp | exact, not in relink: hostDelegate head 0x530e74-0x530fcc needs compareNames 0x530f68 (100 B short, parked z2) and the Axis/Timer helper set; no active part covers it |
| 0x530ffc | 92 | SimGui::HostDelegate::getVisiblePageTab | draft_same_shape | 100 |  | hostDelegate.cpp | exact, no active swaps line (x1 not swapped; part x1 waits for data ownership: prev_ buffer 0x6e234c, literals mid-dword per class_runs row 31) |
| 0x531058 | 80 | SimGui::HostDelegate::showPage | draft_same_shape | 100 |  | hostDelegate.cpp | exact, same as getVisiblePageTab (x1 part not swapped) |
| 0x5310a8 | 104 | SimGui::HostDelegate::focusEdit | draft_same_shape | 100 |  | hostDelegate.cpp | exact, same (x1 part not swapped) |
| 0x531650 | 676 | SimGui::HostDelegate::startServer | draft_diff | 97.9 | 97.9 | hostDelegate.cpp | REGISTERS-ONLY; 97.9% strict; functional candidate (not in functional.csv); REGISTERS-ONLY under -S (functional candidate) |
| 0x5318f4 | 164 | SimGui::HostDelegate::loadMissionList | draft_same_shape | 100 |  | hostDelegate.cpp | exact (x1c not swapped; data placement/literal ownership) |
| 0x531998 | 24 | SimGui::HostDelegate::resetMissionCycling | draft_same_shape | 100 |  | hostDelegate.cpp | exact (x1c not swapped; data placement) |
| 0x5319b0 | 564 | SimGui::HostDelegate::buildVehicleButtons | draft_diff | 97.5 | 97.5 | hostDelegate.cpp | 97.5% strict; calls compareNames (static, 0x530f68) |
| 0x531be4 | 524 | SimGui::HostDelegate::buildWeaponButtons | draft_diff | 69.2 | 94.4 | hostDelegate.cpp | 69.2% strict (94.4 lenient) |
| 0x531df0 | 2932 | SimGui::HostDelegate::buildItemButtons | draft_diff | 99.6 | 99.6 | hostDelegate.cpp | 99.6% strict, 2932 B: largest single draft here, whole-only candidate |
| 0x532ae4 | 332 | SimGui::HostDelegate::fillTransportCombo | draft_diff | 68.8 | 97.2 | hostDelegate.cpp | 68.8% strict (97.2 lenient); hostDelegate_zb/z1 swapped around it |
| 0x533084 | 156 | SimGui::HostDelegate::fillGameTypeCombo | draft_same_shape | 100 |  | hostDelegate.cpp | exact; hostDelegate_zc/x1d: literals (0x6e2aae..) not contiguous with the prev_ buffer 0x6e234c, no _DATA from fixups (blockers.csv row 101, wd_host_b report) |
| 0x533120 | 160 | SimGui::HostDelegate::updatePreview | draft_same_shape | 100 |  | hostDelegate.cpp | exact; same data-ownership block as fillGameTypeCombo (prev_ buffer 0x6e234c vs literals 0x6e2aae) |
| 0x5331c0 | 780 | SimGui::HostDelegate::updateControls | draft_diff | 89.0 | 92.1 | hostDelegate.cpp | 89.0% strict |
| 0x5339d4 | 516 | SimGui::HostDelegate::onMissionChanged | draft_same_shape | 100 |  | hostDelegate.cpp | exact; hostDelegate_x1e not swapped, data windows conflict with zd (wd_host_b report) |
| 0x533bd8 | 168 | SimGui::HostDelegate::onNewContentControl | draft_same_shape | 100 |  | hostDelegate.cpp | exact (x1e not swapped, same as onMissionChanged) |
| 0x533c80 | 76 | SimGui::HostDelegate::onAdd | draft_same_shape | 100 |  | hostDelegate.cpp | exact (x1e not swapped) |
| 0x533ccc | 44 | SimGui::HostDelegate::saveServerPrefs | draft_same_shape | 100 |  | hostDelegate.cpp | exact (x1e not swapped) |
| 0x533cf8 | 1988 | SimGui::HostDelegate::loadSettings | draft_diff | 77.7 | 86.3 | hostDelegate.cpp | 77.7% strict |
| 0x5344bc | 2184 | SimGui::HostDelegate::validate | draft_diff | 63.6 | 92.9 | hostDelegate.cpp | 63.6% strict (92.9 lenient) |
| 0x534d44 | 132 | SimGui::HostDelegate::parseNumber | draft_diff | 60.9 | 76.5 | hostDelegate.cpp | 60.9% strict |
| 0x534dc8 | 48 | SimGui::HostDelegate::isNumber | draft_diff | 72.7 | 90.9 | hostDelegate.cpp | 72.7% strict |
| 0x535314 | 48 |  | unwritten |  |  |  | Vector<{id,name}> dtor, template instance, compiler-made; hostDelegate.cpp head comment |
| 0x535344 | 28 |  | unwritten |  |  |  | Vector<{id,name}> ctor instance, compiler-made |
| 0x535360 | 152 |  | unwritten |  |  |  | Vector<{id,name}> resize instance, compiler-made |
| 0x53bc08 | 1128 | SimGui::WaitRoomDelegate::onMessage | draft_diff | 99.5 | 99.8 | waitRoomDelegate.cpp | 99.5% strict (5 B short: pm kept in ebp for case 0x1fbdd); wd_waitroom stop rule; gates the exact 0x53c0c0-0x53c55c group |
| 0x53c0c0 | 324 | SimGui::WaitRoomDelegate::fireMissionEnd | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; no part: literal pool preceded by onMessage literals, part needs onMessage exact (wd_waitroom report: preflight 149 of 252 B data differ) |
| 0x53c204 | 764 | SimGui::WaitRoomDelegate::updateButtons | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; same gate: needs onMessage 0x53bc08 exact first |
| 0x53c500 | 92 | SimGui::WaitRoomDelegate::getVisibleTabMessage | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; same gate (onMessage) |
| 0x53c55c | 412 | SimGui::WaitRoomDelegate::showTab | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; same gate (onMessage) |
| 0x53c6f8 | 316 | SimGui::WaitRoomDelegate::preRender | draft_diff | 99.5 | 99.5 | waitRoomDelegate.cpp | 99.5% strict: retail xor ecx,ecx before the byte arg of sendPlayerInfo; stop rule per wd_waitroom |
| 0x53cd00 | 3784 | SimGui::WaitRoomDelegate::buildLists | draft_diff | 51.2 | 93.5 | waitRoomDelegate.cpp | 51.2% strict (93.5 lenient), 3784 B: listed NOT WORKED (cap) in wd_waitroom |
| 0x53dcf4 | 296 | SimGui::appendRow(WaitRoomDelegate*) | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; not covered by swapped p3 (53dbc8) or x3 (53def4); placement/merge of the part, check data |
| 0x53de84 | 112 | SimGui::WaitRoomDelegate::setButtonsEnabled | draft_diff | 87.1 | 87.1 | waitRoomDelegate.cpp | REGISTERS-ONLY, 87.1% strict; functional candidate (not in functional.csv); neighbours swapped as p4 (53de1c) and x3 (53def4); REGISTERS-ONLY under -S (functional candidate) |
| 0x53e4fc | 256 | SimGui::WaitRoomDelegate::onDialogPush | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; no active line (p6 starts 53e3bc, ends 53e4fc); needs a part 53e4fc-53e860 incl. its literals |
| 0x53e5fc | 612 | SimGui::WaitRoomDelegate::onDialogPop | draft_same_shape | 100 |  | waitRoomDelegate.cpp | exact; same, no active part for 53e4fc-53e860 |
| 0x53e860 | 48 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<char> instance, compiler-made (waitdel report: not written, comes with the file) |
| 0x53e890 | 28 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<char> instance, compiler-made |
| 0x53e8ac | 32 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<char> instance, compiler-made |
| 0x53e8cc | 148 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<char> instance, compiler-made |
| 0x53e960 | 48 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<ListEntry> instance, compiler-made |
| 0x53e990 | 28 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<ListEntry> instance, compiler-made |
| 0x53e9ac | 156 |  | unwritten |  |  | waitRoomDelegate.cpp | Vector<ListEntry> instance (156 B), compiler-made |
| 0x53ea48 | 8 |  | unwritten |  |  | waitRoomDelegate.cpp | 8 B Responder thunk of WaitRoomDelegate (vtable 0x6e5538), compiler-made with the vtable |
| 0x53ea50 | 56 |  | unwritten |  |  | recPlayerDelegate.cpp | RecPlayerDelegate ctor: declared in recPlayerDelegate.cpp, no body; fresh, twin shape in RecruitDelegate ctor |

## Next units (largest first)
1. HostDelegate DIFF drafts, 10,160 B (buildItemButtons 99.6%, validate 63.6%, loadSettings 77.7%, startServer REGISTERS-ONLY 97.9%, buildVehicleButtons 97.5%, updateControls 89.0%, buildWeaponButtons 69.2%, fillTransportCombo 68.8%, parseNumber, isNumber): spelling_round. All compile, none is far off by lenient figure except validate/loadSettings; needs nothing first. startServer (and WaitRoom setButtonsEnabled) are REGISTERS-ONLY: a functional row costs nothing.
2. ESCSDelegate DIFF drafts, 6,468 B (onConnectionAccepted 53.5%, sendConnectInfo 97.7%, simConnect 68.6%, getPingInfo, gotMasterServer 73.0% with a 99.1% variant in recon/program/tools_wf not merged into the file, banKick 38.2%, activateTransport, dtor): spelling_round (merge the wf variant first; onConnectionAccepted/banKick need a rework rather than a variant).
3. WaitRoom buildLists 0x53cd00, 3,784 B at 51.2% strict (93.5% lenient): spelling_round, the one big function of the range; wd_waitroom lists it as not worked (cap).
4. WaitRoom exact group 2,756 B (0x53c0c0, 0x53c204, 0x53c500, 0x53c55c, 0x53dcf4, 0x53e4fc, 0x53e5fc): swap_ready except that the first four need onMessage 0x53bc08 exact (99.5%, 5 B ebp spelling at its stop rule) because the literal pool is shared; 0x53dcf4 and 0x53e4fc/0x53e5fc need part files cut and a preflight.
5. HostDelegate exact group 1,632 B (ctor, getVisiblePageTab, showPage, focusEdit, loadMissionList, resetMissionCycling, fillGameTypeCombo, updatePreview, onMissionChanged, onNewContentControl, onAdd, saveServerPrefs): model_first, a data-ownership model of the page: prev_ buffer 0x6e234c vs literals 0x6e2aae and compareNames (0x530f68, parked: 100 B short, static not emitted).
Parked, not in the five: ESCS p2 (gotGameInfo, getGameInfo, gotPingInfo, 932 B exact, toolchain: communal pins @$xt$8StreamIO 460b60 / @$xt$9BitStream 460ae4 shift later files). Compiler-made 1,360 B plus 388 B type descriptors (ESCS tail 0x460630-0x4608d8 except the dtor; Host Vector trio; WaitRoom Vector instances and thunks; RecPlayer ctor 56 B is a real fresh write) come with their files.

## Stale records
- tables/class_runs.csv row 24 (ESCS "34 of 44", 16 near) and rows 282/295/312: sendConnectInfo was 97.0% earlier, now 97.7%; gotMasterServer is 73.0% in the file (99.1% only in the tools_wf variant); onConnectionAccepted 53.5%, banKick 38.2%.
- tools/swaps.txt hostDelegate_z2 comment says compareNames is "unreferenced in its object": try_func finds NO-SYMBOL in both hostDelegate.cpp and hostDelegate_z2.cpp (static, not emitted by itself).
- The text-scan state of open_functions.py calls the Vector instances, the Responder thunks, the static ctor 0x460630 and RecPlayer ctor 0x53ea50 `draft`/`named`: they have no body (or only a declaration).
- docs/blockers.csv row 18 (esCSDelegate_p2) is consistent with swaps line 1187: still parked.

## Not covered
Compiler-made functions (static ctor/dtor, Vector instances, thunks): no try_func symbol, not measured. The part files other than a few spot checks (hostDelegate_x1d, zc, x1e, esCSDelegate_p2: same shape as the whole file) were not measured separately; hostDelegate_z2 NO-SYMBOL. Whole-file drafts only: part variants with better spelling may exist in recon/program/tools_*.
