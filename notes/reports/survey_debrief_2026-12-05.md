# survey debrief 2026-12-05 (window 0x542000-0x546e24, rows naming DebriefDelegate)

Four unstarted rows in the window carry a DebriefDelegate label (the 8 B row 0x5423e8 is SaveLoadDelegate and is not covered here).
Unstarted bytes in these rows: 112 + 1796 + 624 + 14764 = 17,296 B.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x5424e4 | 112 | DebriefDelegate::DebriefDelegate (ctor) | draft_same_shape | 100.0 (109 B code) | same | debriefDelegate.cpp | C30: it emits the vtable and the 0x546e24 thunk, so it must be swapped with the vtable's file; listed in second_tier.csv |
| 0x542738 | 1796 | DebriefDelegate::buildScreen (guess 0.2) | unwritten | - | - | debriefDelegate_buildScreen.draft.cpp (empty body, behaviour only) | NO-SYMBOL. A reconciliation of two campaign inventories (loops over 0x400/0x100/0x40/0x20 entries, vehicle blobs, pilots). Blocked on the Campaign layout (members +0x14, +0xd414, +0xe944, +0xed54, +0xfe7c are not in recon/include): header_first. Report debriefwrite_2026-12-03 (11 min box) |
| 0x542e3c | 624 | DebriefDelegate::onAdd | draft_same_shape | 100.0 | same | debriefDelegate_p3.cpp (and debriefDelegate.cpp) | Not in the relink: p3's data starts mid-dword (0x6e6519) and shares a literal dword with 0x543478 ("$Gui::NoAutoCreate"); 5 data bytes differ (debrieffix_2026-12-03). Needs 0x543478 written, or p3 swapped together with it |
| 0x543478 | 14764 | DebriefDelegate slot 29 (Delegate_vfunc_29) | unwritten | - | - | none | No draft anywhere: the "draft" state of open_functions is a text-scan error (the name occurs only in comments saying "other agent writes it"). Lead of 14,764 B confirmed. Kind: one giant vtable slot, a long screen-building init (many control creations; the inline GuiTextFormat ctor sits in the helper set before it) |

## Next units
1. 0x543478, 14,764 B, whole_only. Never written; a single giant function counts only when all of it is exact. Needs first: the Campaign layout and the helper set (swapped, 0x5430ac) as callee models; closes onAdd's literal problem as a by-product.
2. 0x542738 buildScreen, 1,796 B, header_first. One header request (Campaign members at the five offsets listed above, from the draft comment) then a fresh_write.
3. 0x542e3c onAdd, 624 B, swap_ready after (1): needs the data run of p3 swapped with the part of 0x543478 as one run (0x542e3c-0x546e24), or a literal-order fix in p3.
4. 0x5424e4 ctor, 112 B, swap_ready: exact, needs placement with the vtable and thunk 0x546e24 (C30) i.e. with the tail of the file.
Combined: the whole file 0x5424e4-0x546f20 is blocked on the two big functions; onRemove 0x5425b8 (register choice, stop rule) is a swapped part and not in this survey.

## Stale records
- open_functions.py state "draft" for 0x543478 and 0x542738 is wrong: no body exists (comments only / empty draft).
- class_runs.csv row 122 (debriefDelegate.cpp): "other agent" for 0x542738/0x543478 never delivered; 2026-12-03 reports confirm both unwritten.
- second_tier.csv 0x5424e4 lists 109 B (code), the status table says 112 B (3 B padding); consistent, not an error.

## Not covered
Other windows' functions; the tail 0x546e24-0x546f20 lies outside the DebriefDelegate rows. 0x5423e8 (8 B, SaveLoadDelegate) skipped. No -S was needed (all measured are 100.0). The ctor figure was measured with symbol @SimGui@DebriefDelegate@$bctr$qqrv.
