# Survey hercplug (HercPlugin), window 0x4a5268-0x4a9c2c, 2026-12-05 (174th session)

Measured now: try_func strict and -S on consoleCallback; switch_cases (plain and --frame --regs) on the object try_func left. Everything else is from records and head comments.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x4a5268 | 15432 | HercPlugin::consoleCallback | draft_diff | 49.9 | 85.3 (DIFF) | recon/program/code/hercPlugin_p3.cpp | 47 cases all written; compiles 14,808 B vs 15,432 B retail; whole-only (one switch, no per-case swap) |
| 0x4a8fb4 | 168 | (type descriptors) | not_code | - | - | - | hercplugin5 report: type-descriptor records (SimTreeView etc.); not_class_runs.csv row 0x4a8fb4-0x4a95e4 |
| 0x4a905c | 260 | (type descriptors) | not_code | - | - | - | same evidence |
| 0x4a9160 | 664 | (type descriptors) | not_code | - | - | - | same; end-hint blocks of SimTreeView/SelectionSet |
| 0x4a93f8 | 28 | MissionEditor::RenderImage::~RenderImage | unwritten | - | - | - | deleting dtor, only call is delete 0x448508; no body in any recon file (hercPlugin_p1 only mentions it in a comment); class is MissionEditor, not HercPlugin |
| 0x4a9414 | 40 | GWEditBox::~GWEditBox | unwritten | - | - | - | ~GWWindow + delete; class sources in recon/window/code/gwEditBox.cpp |
| 0x4a943c | 424 | MissionEditor::SelectionSet::~SelectionSet (vtable slot 7) | unwritten | - | - | - | 3x ResourceManager::unlock, member dtors, ~SimSet, delete; see MissionSelect.cpp, Tribes MissionEditor.h |
| 0x4a95e4 | 248 | (GWTreeView, no name) | unwritten | - | - | - | calls nothing; Tribes has GWTreeView.h and recon/window/code/GWTreeView.cpp; fresh |
| 0x4a96dc | 72 | GWTreeView::~GWTreeView (slot 0) | unwritten | - | - | recon/include/gwTreeView_p.h (declaration only) | calls ~GWWindow; header declares it, no body; fresh |
| 0x4a9724 | 596 | (GWTreeView, no name) | unwritten | - | - | - | no callees listed; fresh |
| 0x4a9aa8 | 60 | (GWWindow, start:status) | unwritten | - | - | - | sits right after the 10-function helperSet_4a99b4 (0x4a99b4-0x4a9aa8) swap; no body; blockers.csv row is not about it |

Totals of the window's unstarted: 11 functions, 17,992 B. consoleCallback 15,432 (draft_diff); 1,092 B not_code (3 TD blocks); 1,468 B unwritten code (7 functions: 28+40+424+248+72+596+60).

## consoleCallback score (giant switch, run once)
switch_cases.py: plain, EXACT 1 of 44 retail case bodies (45 of 15,062 B, 0.3%); with --frame --regs, EXACT 4 of 44 (956 of 15,062 B, 6.3%); 0 cases missing. try_func strict 49.9%, -S 85.3%, "90 type-descriptor references, 0 differ". Size gap 624 B (compiled 14,808 B, 3,999 insns; retail 4,161 insns). Records: cases 0x17/0x18 were lifted to ~80% in round 3 (131st session); the known open items are the prologue register allocation, float temporaries in 0x21-0x24 and 0x2c, and 0x35's loop-index copies. Nothing swaps until the whole function is exact.

## Next units
1. consoleCallback per-case work, 15,432 B, whole_only: counts only when all 47 cases are exact; 44 cases are DIFF under strict; best lever is the per-case frame/register view (switch_cases --frame --regs), cases ordered by size (the 1.4-1.8 KB cases 0x17/0x18 first). Needs a model of the prologue/local frame allocation first, else every case differs by frame offsets.
2. GWTreeView 0x4a95e4, 0x4a96dc, 0x4a9724 (916 B), fresh_write: the class header exists (gwTreeView_p.h, dtor declared), Tribes GWTreeView.h and recon/window/code/GWTreeView.cpp are twins to read first; likely one small partial file in 0x4a95e4-0x4a9978 (the helper functions 0x4a9978-0x4a99b4 are already swapped as gwTreeView_p1).
3. MissionEditor::SelectionSet::~SelectionSet 0x4a943c (424 B), fresh_write: the dtor is described in hercplugin5 (member offsets listed); needs the SelectionSet layout from recon MissionSelect.cpp / Tribes first.
4. Three small dtors 0x4a93f8 (28), 0x4a9414 (40), 0x4a9aa8 (60), 128 B, fresh_write: tiny, each is a class-owned deleting dtor; they only count if the owning TU placement is decided (they sit in a TD-group between files), so batch them with unit 3.
5. TD data 0x4a8fb4-0x4a93f8 (1,092 B), toolchain/park: not code; counts only when the files that own the RTTI (SimTreeView, MissionEditor, GWEditBox) are in the relink. Park.

## Stale records
- tables/class_runs.csv hercPlugin rows 0x4a5268-0x4a8eb0 (runs 2 and 3) show 0 matched and one function open each: true; the later 44-case figures are only in the head comment/ report (EXACT 4 of 44 with --frame --regs).
- docs/next_targets "hercPlugin_p3 14,808 B to fix": 14,808 B is the compiled size; retail is 15,432 B; strict is 49.9% now.
- Report hercplugin3 says 13,400 B / funcdiff 56.0%: older; now 14,808 B compiled, 49.9% strict (different metric, the function grew by 1.4 KB).
- hercPlugin_p2.cpp head says the 1999 file ends at 0x4a8fb4-0x4a9160 TD data and hercPlugin_p1 says the file's end is probably there: consistent with not_class_runs.csv; the 1092 B are not HercPlugin code.
- Tool lead: open_functions state "draft" for the three TD blocks (0x4a8fb4 etc.) and "named" for 0x4a9160 and 0x4a93f8 is wrong; they are not_code and unwritten.

## Not covered
- No other-range functions: hercPlugin2 (0x4a9b58+) and parseOrder 0x4a9c2c are outside the window. The matched swaps in the window (0x4a8eb0, 0x4a9978-0x4a9aa8 parts, 0x4a9ae4-0x4a9c2c) were not re-measured. 0x4a9aa8's exact owner was not worked out (no body found in any recon file by grep for its address).
