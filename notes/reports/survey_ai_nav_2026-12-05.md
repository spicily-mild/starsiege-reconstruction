# Survey ai_nav 2026-12-05 (174th session)

Windows 0x426ca4-0x42d904 (maneuver file, 9 unstarted functions, 14128 B) and 0x484464-0x488184 (Navigation, 21 unstarted, 13868 B).
All figures measured now with try_func.py (strict, then -S), SS_WORK=work/sv_ai_nav.
Only active swap lines for these windows: aiManeuver_p* (others) and navigation_p1..p6; none of the rows below is a swap line.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x426ca4 | 432 | Navigator::sub_426ca4 | draft_diff | 99.3 | 99.3 | aiManeuver_p17 | Vehicle::def loaded twice after |speed| test (open point shared with p29/p35; Vehicle turn-rate inline, 21 retail sites, blockers row 90) |
| 0x426e54 | 612 | Navigator::sub_426e54 | draft_diff | 98.3 | 98.8 | aiManeuver_p29 | same turn-rate inline |
| 0x4270b8 | 1140 | Navigator::sub_4270b8 | draft_diff | 99.7 | 99.7 | aiManeuver_p35 | one difference left, the same Vehicle::def second load |
| 0x427948 | 856 | Navigator::sub_427948 | draft_diff | 93.7 | 99.6 | aiManeuver_p37 | parameter register order esi/edi only (register) |
| 0x427fb8 | 1712 | sub_427fb8 | draft_diff | 45.3 | 93.7 | aiManeuver_p39 | Point2F temporaries copied twice; record says 88.7 funcdiff, different metric |
| 0x428668 | 1740 | Navigator::sub_428668 | draft_diff | 97.3 | 99.0 | aiManeuver_p41 | esi/edi pointer temporaries of the hit distance |
| 0x4294e8 | 2412 | Navigator::sub_4294e8 | draft_diff | 95.0 | 98.8 | aiManeuver_p42 | at stop rule (two runs, three regions) |
| 0x42a890 | 1768 | Navigator::sub_42a890 | draft_diff | 97.2 | 97.0 | aiManeuver_p46 | inline event constructor zero-register order |
| 0x42b700 | 3456 | Navigator::sub_42b700 | draft_diff | 78.3 | 99.3 | aiManeuver_p48 | case 4 pointer spill of vehicle position, 4-byte frame shift |
| 0x484464 | 80 | worldToCell | draft_diff | 91.8 | 91.8 | navigation | small; shape |
| 0x4844b4 | 240 | NavOpenList::push | draft_diff | 55.2 | 81.6 | navigation | |
| 0x4845a4 | 128 | NavOpenList::sift | draft_diff | 41.3 | 93.5 | navigation | registers likely |
| 0x48473c | 1952 | Navigation::search | draft_diff | 44.8 | 72.3 | navigation | A* body |
| 0x484edc | 988 | Navigation::expandNode | draft_diff | 58.8 | 56.5 | navigation | |
| 0x48536c | 2432 | Navigation::expandCell | draft_diff | 60.8 | 86.3 | navigation | |
| 0x485cec | 200 | Navigation::Navigation | draft_same_shape | 100 | 100 | navigation | SAME-SHAPE; not in relink: ctor emits whole-class vtable, largest exact run 0x485cec-0x486c18 needs addLink/addNode/removeNode exact (blockers row 28) |
| 0x485e14 | 468 | Navigation::addLink | draft_diff | 69.8 | 92.7 | navigation | |
| 0x486210 | 1220 | Navigation::addNode | draft_diff | 51.9 | 77.4 | navigation | 932 of 1218 B written per record |
| 0x486818 | 748 | Navigation::removeNode | draft_diff | 93.1 | 98.3 | navigation | |
| 0x486b04 | 172 | Navigation::~Navigation | draft_same_shape | 100 | 100 | navigation | same reason as the ctor (my first try with a "Navigation::~" substring gave NO-SYMBOL; the symbol is $bdtr) |
| 0x486c18 | 1896 | Navigation::build | draft_diff | 68.3 | 90.8 | navigation | |
| 0x487380 | 1632 | Navigation::makeNoise | draft_diff | 19.2 | 57.9 | navigation | GUESS 0.3, mostly open |
| 0x4879e0 | 48 | Vector<Point2F> member | unwritten | | | | template instance; no body in navigation.cpp (comment only); fresh, Vector instances exist elsewhere |
| 0x487a10 | 28 | Vector<Point2F> member | unwritten | | | | as above |
| 0x487a2c | 152 | Vector<Point2F> member | unwritten | | | | as above |
| 0x487ac4 | 48 | Vector<SpecialPoint> member | unwritten | | | | template instance |
| 0x487af4 | 28 | Vector<SpecialPoint> member | unwritten | | | | |
| 0x487b10 | 156 | Vector<SpecialPoint> member | unwritten | | | | |
| 0x487bac | 336 | type descriptors | not_code | | | | navigation.cpp head comment: Navigation, BitVector, Vector<SpecialPoint> descriptors (comment only; not re-verified) |
| 0x487df0 | 916 | placeAtDropPoint | draft_diff | 45.1 | 69.9 | navigation (and vehicle_vm2 text hit) | header request: 2nd parameter SimSet * (wd_navigation) |

## Next units
1. 0x426ca4+0x426e54+0x4270b8 (2184 B): model_first, the Vehicle turn-rate inline (21 sites in Tank/Herc too); one spelling of the double def load would move three drafts to 100 percent and unblocks the sites elsewhere.
2. 0x42b700 (3456 B): whole_only/spelling_round, 99.3 -S, 78.3 strict, a frame shift (spill) to model.
3. 0x4294e8 + 0x428668 + 0x42a890 (5920 B): park, at stop rule (95.0, 97.3, 97.2 strict).
4. Navigation 0x484464-0x487380 (about 10 KB incl. search/expand/ctor run): header_first, navigation.h (placeAtDropPoint SimSet, NavCostFn order, cellOf helper) then spelling rounds; ctor and dtor are already same-shape and wait on addLink/addNode/removeNode.
5. 0x4879e0-0x487b10 (460 B): fresh_write of the two Vector template instances (needs a template instantiation spelling; check sibling Vector<T> matches).

## Stale records
- class_runs aiman5: "0x42d078 waits for a shared dword" and "0x426e54 98.3%": 98.3 still true. p17 head comment says 94.0%; measured 99.3 (the 94.0 line is stale, p35 comment says 99.3 for p17 correctly).
- blockers row 28 says 0x486210 932 of 1218 B; addNode measures 51.9 strict. The ctor and dtor are SAME-SHAPE (100.0), not "not exact".
- p39 head: 88.7 (funcdiff -s); try_func strict now 45.3, -S 93.7.
- open_functions.py state for these ranges (blocker/draft) is only a hint; status table calls the Vector instances unstarted: truly unwritten.
- Lead "Navigator::sub_42a0f4 third parameter float": 0x42a0f4 is swapped (aiManeuver_p23, not unstarted); its header says `int x`. Not re-examined.

## Not covered
No retail-vs-draft diff reading per function; sibling twins for the Vector instances not searched; docs/PROGRESS_LOG not grepped.
