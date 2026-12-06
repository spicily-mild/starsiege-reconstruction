# Matching harness (plan §4) — first version, 2026-11-16

**Every tool by name, one line each: `docs/TOOL_INDEX.md` (written by `python3 -I scripts/script_index.py`; grep it). This file is in the
order the tools were made; sections are named, so point at a section by its name, never as "the last section".**

`tools/ssdiff` (`scripts/ssdiff.py`) is the per-function diff; `tables/match_status.csv` is the status table it fills in.

    tools/ssdiff diff --src <file.cpp> [--as darkstar/Core/code/stringTable.cpp] [--flags base] [-v] [--update --model NAME]
    tools/ssdiff status [--init]

**diff.** Compiles the file with `tools/bcc32` (flag set `base` = the Tribes makefile flags, others from `scripts/calibrate.py`;
`--flags raw:<flags>` for anything else), parses the OMF object, and compares every function that the tables pair with a retail
address against its retail bytes with relocation holes masked. The functions to check are the `verified_matches.csv` rows of
the file named by `--as` (default: the file's path below `tribes/darkstar/`), translated to retail addresses through the
crossbuild pairs, with the retail extents from `work/out1000/functions.csv`. A reconstruction in `recon/` passes `--as`.
Verdicts: `EXACT`, `EXACT+calls` (identical apart from the rel32 targets of calls to functions in the same file, which depend
on layout), `DIFF n%` with the first differing instruction on both sides (call targets skipped; a length difference is said as
such), `NOSYM`, `COMPILE-FAIL (include | blueprint-gap | syntax)` (heuristic class: a missing header, a header that lacks a
type/member, anything else). Exit info: counts, and bytes exact.

**match_status.csv** (13,376 retail functions): `addr, name, tu, size, status, byte_match, calls_only, last_fail_class, model,
attempts`. `status` = `unstarted | wip | matching | lib` (`functional`: the rule of `WORK_PACKAGES.md` G1, listed in `tables/functional.csv`, set by `ssdiff status --from-relink`, never counted as matching). `lib` = in a
library range of the split map (linked from the original `.lib`, not reconstructed, excluded from the headline). `--update`
sets `matching` only for `EXACT`. `EXACT+calls` stays `wip` with `calls_only=1`, because a match counts only after integration
(the whole TU compiled and linked in order); "almost right counts as zero". `last_fail_class` is `compile-error:<class>`,
`no-symbol`, `length`, `codegen` or `calls-only`. `ssdiff status` prints the headline the plan asks for: **bytes matching /
reconstructable bytes**, the function count second, and the call-target-only bytes separately.

**Sync from the relink (2026-11-18).** `tools/ssdiff status --from-relink [work/m4/all.log]` marks every function that lies whole inside the
text range of a swapped-in file as `matching` (model `integration-relink`), but only when the log has a passing VERDICT; rows it marked
earlier that are no longer inside a swapped file go back to `unstarted`. `tools/check_state --full` calls it after a passing integration
relink, so the table is the integration-verified figure the plan asks for (before this it showed 0.504% while the relink had 13.26% of
game code from source). The function total is a little below `swap_coverage.py`'s byte figure, which also counts padding, communals
and short functions merged into a neighbour. After a failed relink: `python3 -I scripts/relink_triage.py`. Headline figures for docs:
`python3 -I scripts/status_figures.py`.

**State (2026-11-16):** no reconstruction exists yet (`recon/` is empty). As a harness test the unmodified Tribes
`stringTable.cpp` is recorded (model `baseline-tribes`): 4 functions exact (188 B, 0.007%), 3 more call-target-only, 2 real
differences (`StringTable::resize` has another length: 180 B compiled vs 149 B retail; `~DataChunker` differs in its body).

**Not built yet (plan §4 / M3 test):** distance and vtable-slot verdicts, per-TU flag sets and stamps from the split map,
the brief generator, the auto-fixer (missing includes, renamed types, `__fastcall` spelling, forward declarations), the
size-sorted work queue, the integration build (whole TU, in link order), and a diff of the first mismatch that handles
reordered basic blocks. objdiff conversion is optional.

## Per-file report: `scripts/tu_report.py` (2026-11-17)
The work queue for back-porting Tribes files to the 1999 version. `.venv/bin/python scripts/tu_report.py [OBJDIR]` (default `work/cov/cov`,
the objects of `scripts/compile_coverage.py`) ranks every compiled file by the bytes still to fix (closest first) and writes
`tables/tu_report.csv` (one row per function: retail address, how it was placed, sizes, verdict, similarity). `--file NAME` prints one file
function by function with the first differing instruction (`ssdiff.first_diff`). About 50 s for 65 files.
**Placing functions** (no dependence on `verified_matches.csv`): a unique exact byte match (fixups as wildcards); contiguity (after a
matching function the next one starts at the same distance as in the object; before one, if at least 50% similar there), which also
beats the next method; the retail names table (`function_names_retail.csv`, carried names, can be wrong: `ContinueStmtNode::execute`
was placed on a near-identical neighbour); source order between placed functions when the counts agree. Compiled extents run to the next
public, so static functions are counted with the function before them; the retail extent is taken to the next placed function to match.
**Validation:** all 24 C++ files that swap in identically (`tools/swaps.txt`) report 100% exact.
**Result 2026-11-17:** 65 files, 1,979 functions, 1,713 exact (289,495 of 408,310 compiled bytes = 70.9%). Closest non-swapped files:
`filwstrm` and `gwDeviceManager` (all functions exact, data differs), `simGuiTextWrap` (35 B to fix), `tagDictionary` (52), `streamio` (72),
`stringTable` (95), `simShape` (120). Not covered: communals (inline/template functions), data differences (use `find_whole.py`).

## Tools added 2026-11-18 (seventh session); usage is in each script's docstring
| script | what it answers |
|---|---|
| `scripts/next_targets.py` | Which file next: every file not in the relink, ranked by retail bytes per function still to fix, parked reason beside it. |
| `scripts/vtable_check.py NAME` | Is each virtual function where the report placed it? Compiled vtable slots against retail's (`MOVED`, `NEW-1999`, `GONE-1999`, slot counts). |
| `scripts/funcdiff.py ... -s / -S / --slots` | `-s` ignores stack slots, `-S` also registers; `--slots` prints the stack-slot table compiled vs retail (order of the 1999 locals). Switch tables are one `jumptable` line. |
| `scripts/funcdiff_variants.py NAME FILE VARIANTS SYM ADDR SIZE` | try_variants.py scored by funcdiff (one line per variant; `FDS=1` for -S): for functions port_file cannot place. |
| `scripts/parallel_wrap.py` | Wrap-up of a multi-agent run (skill `parallel-run`): rebuild every new/changed recon file, candidate swaps lines, funcdiff re-check of member functions; `--record` turns the agents' reports into names, differences and functional rows. |
| `scripts/variant_sim.py FILE VARIANTS 0xADDR SIZE SYM` | Like `try_variants.py`, but prints each variant's similarity to retail at a given address (functions without a retail name). |
| `scripts/split_verified.py` | `tables/split_verified.csv`: the code/data range of every swapped file from the last passing relink (run by `check_state --full`); overrides `split_map.csv`. |
| `scripts/class_history.py [CLASS]` | Size and vtable length of a class in all 14 game builds, date order (RTTI in `work/rtti/`); without arguments fills `history` in `differences_1999.csv`. |
| `scripts/diff_1004.py` | Fills `in_1004` in `differences_1999.csv` (1.004 vs retail per row). |
| `scripts/retail_tables.py` | `tables/<name>_retail.csv` for the 14 tables with 1.004 addresses: a `<col>_retail` column beside each address column (function via the pair table; a site inside a function only if its byte matches). |
| `scripts/blockmap.py START END` | One line per retail function in a range: size, name, strings it loads, named callees (map a file before reconstructing it); `MORE STARTS?` marks rows that hold more than one function. |
| `scripts/xref.py 0xADDR` / `--member 0xOFF --in WHAT` | Every retail read, write, call of an address, or of a member offset inside a file, class or range. |
| `scripts/objdis.py OBJ [SYMBOL]` | Disassembly of a Borland object with fixup targets named; without a symbol, one line per function. |
| `scripts/try_variants.py` (`@@@ FILE` sections) | One variant can change a header and its .cpp together. |
| `scripts/status_update.py [--check]` | Rewrites the figures block of `docs/STATUS.md` from the tools' output. |
| `scripts/toolbin_index.py [--match]` | Which engine files the Dynamix tool binaries contain (`tables/tool_index.csv`). |
| `scripts/obj_externs.py: fixups(obj)` | Every fixup of an object with its target name (used by vtable_check and objdis). |
| `scripts/obj_data.py OBJ... [--literal-only]` | An object's `_DATA` and the offsets its code references; `--literal-only` lists the objects whose `_DATA` nothing references (quirk O3: retail has no `_DATA` for them). Added 2026-11-18, eighth session. |
| `scripts/port_file.py` (data report) | Code whole, data not: O3 files get their vtable as the data address; otherwise the bases the code implies and the first difference at each. Eighth session. |
| `scripts/relink_triage.py` (linker rules) | `Error processing module` (a record of 32768 B or more) and `Unresolved external` from a swapped object (needs its vtable address). Eighth session. |
| `scripts/swap_bisect.py NAME... / --none / --auto` | Which new swaps line breaks the relink: committed list plus chosen candidates, about 15 s per try, no compile. Eighth session. |
| `scripts/port_file.py NAME --apply` | Writes the swaps line (replaces the file's parked line). Eighth session. |
| `scripts/vtable_check.py` (sub-tables) | Compares every sub-table of a class with several bases; the count is checked for the first table only. Eighth session. |
| `scripts/relink_triage.py` (bytes inside files) | When nothing moved but bytes differ: lists them per swapped file with retail and relinked values. Eighth session. |

**Why a PASSING relink still shows differing `.data` and `.rsrc` bytes in `relink_triage.py` (checked 2026-11-20):** triage counts raw section bytes, the verdict (`delink_retail.py`) masks them. `.rsrc` 156 B = the timestamps of the 39 resource directories (4 B each); `.data` 6,201 B = all inside the two `tables/linker_leftovers.csv` ranges (p_scane 0x7049b8-0x705e04, p_rastdc 0x70dba0-0x70e314: 1999 ILINK32 leaked memory in `dup (?)` arrays), every one with 0 in the relink, the only case the verdict masks. Also masked: the PE and import timestamps and section-header pointer fields (`delink.py` `uninitialised_fields`), thunk-block spare bytes, 8 B at 0x6b4768.
| `scripts/retdata.py ADDR [N] [--floats\|--strings]` | Retail bytes as hex/dwords/floats, or the strings of a range. Ninth session. |
| `scripts/retdis.py ADDR [N]` | (existing; now named in the backport skill) Retail disassembly with known names. |
| swaps lines `KEY=HEX` tokens | Extra tokens go to the delinker as they are (`_BSS=75d9c0`); check_state, swap_bisect, port_file, reloc_pages read them. Ninth session. |
| `libsyms.place_modules` cache (`work/cache/`) | Library placement cached by a hash of the exe, the .lib files and libsyms.py: placement pass 24 s -> 3 s, `check_state --full` about 105 s -> 45 s (same output). Ninth session. |

## Partial files (WORK_PACKAGES F1, 2026-11-18, tenth session)
A swaps line may name a recon source that holds only a contiguous run of a 1999 file's functions; the delinked parts fill the rest.
Tested: `gwtool.cpp` split into two partial objects (functions 1-4 at 0x56a900, 5-23 at 0x56ab08, the second with the class's
vtable and `_DATA`) gave `ALL CHECKS PASSED` with 224 lines, same matching bytes as the whole file. Rules: cut at function starts
(Borland 5.02 pads each function of an object to a dword, so every cut is dword-aligned and the linker's padding between objects
reproduces it); give the second part its own `_TEXT` address; the part holding the key virtual emits the vtable and needs the
`_DATA` placement as a whole file would. Status sync (`ssdiff status --from-relink`) rounds each swap's end up to the dword: before
this, the last function of any file whose code ended short of a dword was not counted (125 functions, 33,442 B were missing).
A partial file is named `<file>_pN.cpp` (N = part number) with a first-line comment giving the retail range.
Data rule (found on the E1 pilot): an object's `_DATA` starts dword-aligned and is padded to a dword, so a partial file can hold
string literals only if its data ends on a dword boundary in retail. Borland puts a file's literals in function order and the
strings of template communals (emitted at the end of the file) after them, so the last literals before those can end mid-dword.
Leave out the functions that own such literals (the pilot keeps two constructors under `#if 0` in `PlayerManager_p3.cpp`) or cut
where the data is aligned. Declarations shared by several partial files of one 1999 file go in a header in `recon/include`.
Since 2026-11-24 the mid-dword device (below) lifts this rule for a run that starts or ends mid-dword.

### Mid-dword _DATA (2026-11-24)
A partial file may own a literal run that starts and/or ends mid-dword in retail. Give the run's real start in the swaps line
(`... 4527d4 6ba3da`: after O3b has taken the header literals off, the address the object's own code fixups imply; `port_file.py` prints
the base with the header literals, add their length). `delink_retail.py` (after O3/O3b) then links the part from a copy
(`$SS_WORK/o3/NAME.obj`, `omf_communal.borrow_data_edges`) whose _DATA is widened to the enclosing dwords with retail's bytes of the
neighbouring delinked data, and whose trailing zero padding that lies on retail's next literal is replaced by those bytes; its _DATA
address becomes `ADDR & ~3`; `MIDDW:` lines in prep.log name what was borrowed. Why borrowing: ILINK32 lays every contribution out
dword-aligned, a SEGDEF with byte alignment (A=1) too (measured: the part landed 2 B late, the gap filled with 0x90; `docs/TOOLCHAIN.md`).
Fires only when the given address is unaligned or the padding differs from retail; refused when its own fixups do not imply the address
(then quirk O3 reports it as before), when retail relocates a borrowed byte, or when a public/fixup lies in replaced padding.
Gate: fired on none of the 613 swapped files (relink unchanged); staticShape_p2c (inspectRead/inspectWrite, 5,581 B), staticShape_p1h
(fnLookup/fnResolve, 752 B), vehicle_m3d (0x46fe20..0x46ff84, 932 B) and simCameraOrbit_p8 (restoreTarget, 300 B, end only) then
passed together: ALL CHECKS PASSED, 618 lines. Limits: two swapped parts cannot share one dword (vehicle_p1's resolveScripts and
findGhostPlayer runs meet at 0x6c6156: only one of the two; since 2026-12-05 (176th) the earlier part's swaps line takes `DATAEND=ADDR`, the
dword below its run's end: its _DATA stops there and the next part's MIDDW head borrows the dropped bytes, which must equal retail with no
public, fixup site or target in them: flyer_rb4/rb7, simGuiHudBase_vd1/ri3, vehicle_p1n/p1o, ALL CHECKS PASSED 1314 lines); the data-order rule still applies (vehicle_p1's literal owners come before
vehicle_m1a's vtables at 0x6c6264 in data but after it in code: blocked, as vehCust p4b/p8c).
Same day, exported-communal rule: a copy this rule drops no longer counts as an earlier definer (p8 dropped ~SimNetObject, so p7, later,
must drop it too; it had been laid out, +52 B). On the 613 lines: 11 drops instead of 7, relink unchanged.
2026-11-30 (125th), aligned start with an odd length: a part whose run starts on a dword but whose `_DATA` length is not a dword (dustManager_p1c: 225-B table 0x6bb238) was let through, and ILINK32 filled the 3 B to the next dword with 0x90 where retail has 0. Now the tail is borrowed too, unless retail itself has the 0x90 fill there (the TASM modules ts_shadow, rn_persp, m_trig, ts_color, m_qsort; borrowing it anyway broke ts_shadow, 2 B at 0x7007aa). Gate: 1064 lines (dustManager_p1c added) ALL CHECKS PASSED; MIDDW fired 34 times. 2026-12-03 (156th), record order: the borrowed tail bytes were written as an LEDATA just before MODEND; in an object with communal code segments (many LEDATA of other segments after `_DATA`'s) ILINK32 ignored that record and the relink had 00 there although the copy held retail's bytes (joinDelegate_sx2, debriefDelegate_st1; preflight PASS, relink 3 B / 1 B off). The record now follows `_DATA`'s last LEDATA and its fixups. Gate: both parts in, 1278 lines ALL CHECKS PASSED. **False lead to skip in triage:** the p_scane/p_rastdc "data zeroed" lines and the 11 B of `.text` from 0x6b3322 (thunk spare bytes) are in EVERY relink, the passing ones too (masked); a failure is only what the verdict counts "outside .reloc": diff `.data` by hand outside `tables/linker_leftovers.csv` (esCSDelegate p4/p5 had been parked on that misread; they pass).

## Parallel agents (2026-11-18, tenth session)
Each agent sets `SS_WORK=work/<name>` (exactly one level below `work/`) in its shell. Then `tools/check_state`, `port_file.py`,
`try_variants.py`, `next_targets.py`, `swap_bisect.py`, `relink_triage.py` and the other scripts that used `work/m4` use that folder
for objects, logs and swap lists, and the relinks write to `work/<name>/relink` (`SS_RELINK` overrides it). `SS_SWAPS=<file>` makes
`check_state` check another swaps list (an agent's copy of `tools/swaps.txt` with its own line). `check_state` runs one at a time
(`flock` on `work/.check_state.flock`; a second run waits up to 30 min; about 35 s warm, 70 s for a cold agent folder), so the
shared outputs (`work/cache`, the stage-1/2 tests) are never written twice at once. Only the default `work/m4` run syncs
`tables/match_status.csv`: the lead merges agents' swaps lines into `tools/swaps.txt` and runs the gate. Tested: a default and an
`SS_WORK=work/agentA` run started together both gave ALL CHECKS PASSED, the second after the first, table unchanged by the agent run.
`scripts/tool_compare.py` keeps its own `work/dbg`. The guard hook still keys on `work/.check_state.lock` (any run blocks edits to
`recon/include` and the delinker, since every run reads them).
A whole run with many agents (choosing items, the workflow `starsiege-timebox`, the timer, the wrap-up): skill `.claude/skills/parallel-run`.
`port_file.py` also proposes the swaps line when the object is WHOLE although some verdicts are not exact, and for a partial file whose
bytes occur several times in retail (address of its first function). `xref.py 0xADDR` finds relative calls (a function's callers).

## Twelfth session (2026-11-19)
- `scripts/funcdiff.py -S` now also renames `ebp` (Borland uses it as a general register in frameless functions; before, `[ebp]`
  vs `[edi]` showed as a difference). processEvent 0x41e00c: 95.3% / 26 hunks -> 97.1% / 23 hunks, all real allocation
  differences; figures quoted earlier for processEvent are the old measure.
- `scripts/rtpatch.py`: stdlib RTPatch 5.00 reader/applier (port of rtptool, MIT): `inspect`, `list`, `records`, `extract`, `ops`,
  `apply`; accepts the self-extracting patch exes (payload offset from the "DKNJ" trailer). Use on `data/patches/*.exe`.
- Waiting for a background command: do not `pgrep -f check_state` inside the loop (it matches the loop's own command line);
  run the command itself with `run_in_background` and wait for the notification.

## Thirteenth session (2026-11-19)
- port_file's placement guesses ("prev"/"next") were wrong several times (scan: CMDlex 0x90 too early; tedPlugin: a "length" DIFF
  because a removed helper was guessed inside the previous function). When a DIFF starts at +0 or says only "length", read retail at
  that address (`scripts/retdis.py`) before changing code; an "UNPLACED after X" hint often means the function is absent in 1999.
- Absent-in-1999 test: search the 1.000 exe for the function's or command's name strings (`python3 -I` over
  `data/builds/Starsiege_1000_retail.exe`); none of them present = remove the function.
- Member offsets of a Tribes class: compile a scratch TU with `offsetof(...)` values as initialized data (copy the header with
  private/protected made public) via `calibrate.compile_at`, read `_DATA` with `calibrate.parse_omf` (PROGRESS_LOG thirteenth (6)).
- Several Tribes sources are Latin-1 (LS_IO.cpp, ts_*.cpp, gsdevice.cpp): edit them with encoding='latin-1'.
- `scripts/variant_sim.py` works on any function by address and is the fastest way to test declaration placements.
- **New tools (end of the thirteenth session; usage in each docstring):**
  - `scripts/find_in_retail.py OBJ [SYMBOL...] [--near 0xADDR]`: where a compiled function's bytes are in retail 1.000 (fixups and
    rel32 call distances are wildcards; 100% = found). Use when port_file's placement looks wrong (DIFF at +0 or "length" only).
  - `scripts/absent_check.py OBJ [--all] [--exe PATH]`: per function, its string literals and whether each is in the 1.000 exe;
    ABSENT? = probably added after 1.000, CHANGED? = a 1999 text differs. `--exe` another build to see when a text appeared.
  - `scripts/class_layout.py HEADER CLASS [--pre H,...] [--range LO-HI]`: our member offsets and sizeof (scratch offsetof TU).
  - `scripts/offset_pairs.py NAME`: all `[reg+N]` ours->retail pairs over a file's DIFF functions; `*` where the delta changes.
    Potential future uses (owner, 2026-11-19: note them even when unclear): a sweep over every recon file not yet swapped to
    list which shared classes have 1999 layout differences (one header fix can lift several files at once, as SimTed did);
    comparing 1.004 or pre-release builds' offsets for `class_history.py`; checking a new private header before a full relink.
  - `scripts/probes/` (README there): kept experiment harnesses (register ranking, flag probe, multi-edit variants, test functions).
- `scripts/ssdiff.py status --from-relink` now merges touching swapped ranges before testing whether a status row lies inside
  swapped code: 26 rows that straddle two adjacent swapped files are credited (+16,896 B, 1,072,472 -> 1,089,368 B, check_state
  --full ALL CHECKS PASSED). Rows only partly inside swapped code are still not credited: WORK_PACKAGES T1.

## Fourteenth session (2026-11-19): inbox and archive tools (usage in each docstring)
- `scripts/inbox_index.py OUT.csv ROOT... [--known tables/evidence_builds.csv] [--summary tables/inbox_summary.csv]`: path, size, sha1,
  sha256, kind of every file of an unpacked tree; prints kinds, distinct exes known/unknown by hash, duplicates. The full index goes
  under `data/` (paths can come from forum and member-list dumps); the summary is safe to commit. Future uses: compare two snapshots by sha1 to review
  only what an agent added; index the old PCs' archives.
- `scripts/inbox_nested.py INDEX.csv OUT.csv`: members of every archive named in an index (`7z l -slt`, nothing unpacked or run).
  `grep` OUT for a file name before unpacking anything. Future uses: `data/archive`, any later snapshot.
- `scripts/pe_debugdir.py FILE...`: debug directory entries of a PE file: whether CodeView data is inside the file (NB09/NB11) or
  only names an external `.pdb` (NB10/RSDS), and the developer's pdb path. Use when `pe_triage.py` says `codeview`.
- `scripts/cs_reference_join.py REF.csv [OUT.csv]`: joins the scripting agent's `cs_command_reference.csv` to retail handler and
  registration addresses and marks names not in the 1.000 exe (`tables/cs_command_reference_retail.csv`). Re-run on each snapshot;
  `grep` a plugin name in OUT before reconstructing its command switch.
- Unpacking a snapshot: `data/extract` is read-only, so inbox material goes to `data/inbox_extract/<name>/`; an InstallShield 5
  self-extractor is opened with `7z x` and then `scripts/iscab.py` (the Tribes demo was read this way).
- `scripts/export_for_agents.py OUTDIR [--list]`: builds the cleaned export set for the archive and scripting agents (retail command
  tables, names, format documents, patch notes and readmes, build identification, the installer readers) with a `MANIFEST.csv`.
  Refuses files under `recon/`, `tribes/`, `data/` and text that looks like quoted source. The exchange folder is `/mnt/c/starsiege_exchange/from_reconstruction`
  (owner approved 2026-11-19; `docs/THREE_PROJECTS.md` §5); a new kind of file on the list needs the owner's OK first. Rerun after a session that
  changed a listed table.
- `scripts/contact_scan.py FILE_OR_DIR... [--lines]`: counts phone-like, street-address-like and postal-like lines and e-mail
  addresses per text file, with line numbers on request and never the text. Run before an export or publication of a register,
  catalogue or log (owner's personal-data rule as revised 2026-11-19: handles, group names and published e-mail addresses are
  kept; phone numbers, physical addresses and anything shared with malicious intent are not published; memorials are preserved whole). A hit is a candidate to look at.
- **`scripts/inbox_pass.py NAME ROOT...` (skill `inbox-intake`)**: one whole inbox pass in one command: index, nested members, exe
  triage and the comparison with every earlier pass, one table printed (25 lines per section) and the full report in
  `work/inbox_NAME_report.txt`. It replaces the inline comparisons of the first two passes. Run it in the background and wait for
  the notification; never wait with `pgrep -f ... | tail --pid` (it matches the waiting shell and hangs).
- **Exchange with the two other projects** (`/mnt/c/starsiege_exchange`; rules `docs/EXCHANGE_README.md`; skill `inbox-intake` step 6):
  - `scripts/exchange_check.py ROOT --me reconstruction [--mark] [--all] [--schemas]`: validates all three `from_*` folders (manifest,
    sizes, sha256, unlisted files, agreed columns, source-like lines, phone-like lines), lists what is new for us and the requests
    open for us. Exported to the others; all three use the same check.
  - `scripts/exchange_import.py [ROOT] [--dry]`: takes the agreed files into `tables/` (`trace_names.csv` into
    `code_analysis_names.csv` as guesses, the command reference through `cs_reference_join.py`, the manifest into
    `build_provenance.csv`, picks into `data/inbox_picks/from_archive/`). Imports nothing while a drop has errors.
  - `scripts/export_for_agents.py OUT`: now also writes the folder's `README.md` and our `REQUESTS.md` from `docs/EXCHANGE_*.md`.
  - `tables/holdings.csv` (from `data/holdings_index.csv`, made with `inbox_index.py` over `data/archive iso cd_images builds
    patches`): rebuild it when files are added there, so the archive project sees what we hold.

## Fourteenth session (2026-11-19): safety tools (file-loss audit, `docs/THREE_PROJECTS.md` §10)
- `scripts/index_verify.py INDEX.csv [--fix] [--only S] [--min-mb N]`: reads every file of a hash index twice from the disk (page cache
  dropped) and compares with the index: OK, INDEX WRONG (written from a bad read, or the file changed), UNSTABLE (two reads differ:
  hardware). Run it after writing any index and before trusting a "changed" or "new" verdict. Found the bit errors of 2026-11-19.
- `scripts/backup_data.py DEST [--only S] [--verify-only]`: copies the inputs listed in `data/holdings_index.csv` and `data/inbox_picks`
  to `DEST/reconstruction_data/`; copy only, never deletes or overwrites, every copy read back from the disk, three tries. Run it
  twice on different days once the owner has named DEST.
- `tools/backup_repos.sh`: now writes to `/mnt/c/starsiege_backup/reconstruction/`, prunes only its own exact file names, stores a
  `.sha256` beside each bundle and re-checks the previous bundle at every run.
- `.claude/hooks/guard_check_state.py` (2026-11-26, the owner: "block git stash, checkout and reset in recon/ while the lock file exists"):
  the three are blocked anywhere in the recon repo while `work/.check_state.lock` is held, with or without a path (`git -C recon ...`, after
  `cd recon`, or when the session's shell folder is inside recon/: the hook now reads `cwd` from the PreToolUse JSON, which also closes
  `sed -i include/x.h` from a shell in recon/). `stash list/show`, status, log, diff, show, add and commit pass. `RECON_TREE` turns the rule
  off for `guard_other_projects.py`. Test: `sh scripts/hook_test.sh` (10 of 10, 24 of 24, recon tree set 18 of 18; since 2026-11-30 a fourth set, Python code that names a header relative to recon/, 10 of 10: PROGRESS_LOG that day) and a live call with a
  held lock (blocked). For the committed form of a file during a gate: `git -C recon show HEAD:PATH > work/...`.
- `.claude/hooks/guard_other_projects.sh` (+ `.py`, `other_projects.txt`): blocks writes into the other projects' folders, the owner's
  inbox and the others' exchange folders. Test: `python3 -I scripts/hook_test_projects.py` ("all 22 as expected"); the older
  `sh scripts/hook_test.sh` must still pass, since the new guard reuses `guard_check_state.py`'s analysis.
- Overwrite guards inside `export_for_agents.py`, `exchange_import.py`, `inbox_index.py`, `inbox_nested.py` (what each refuses is in
  its docstring or error text). `data/builds` and `data/cd_images` are read-only now: `chmod u+w` the folder to add a build, then
  `chmod a-w` again and rebuild `data/holdings_index.csv`.
- **Kit for the two other projects** (exported; `docs/THREE_PROJECTS.md` §11): `scripts/kit_check.py --me X` (environment check),
  `scripts/exchange_manifest.py ROOT --me X` (writes a manifest from `DROP.csv`), `scripts/safe_copy.py SRC DEST` (verified copy of
  any file or folder; use it here too), `scripts/retail_lookup.py TERM` (search all exported tables; also a quick lookup here),
  `scripts/index_verify.py` now reads any sha256 list (`--root`). Skills: `.claude/skills/verified-copy` (also ours) and
  `tools/agent_kit/skills/starsiege-exchange` (theirs; exported as `skills/<name>/SKILL.md`). To test as another project use a
  scratch exchange folder (`export_for_agents.py <scratch>/from_reconstruction`), never the real `from_scripting`/`from_archive`.
- `scripts/archive_test.py INDEX.csv [--only S] [--max-gb N]`: `7z t` on every archive of an `inbox_index.py` index (each distinct file
  once; a damaged one is tested twice): DAMAGED, ENCRYPTED, UNREADABLE (also `.rar` methods this 7z lacks). Run it after files arrive
  from another machine; exported to the other two projects.
| `scripts/class_vtable.py CLASS [OTHER]` | Retail vtable of a class slot by slot beside its base (or OTHER): overridden slots, names, sizes, and slots that fall inside another listed function (the function list is wrong there). Decided the 1999 SimLight. Fifteenth session. |
| `scripts/reloc_diff.py [EXE]` | Relocation entries only in retail / only in the relink, grouped by target; `relink_triage.py` runs it when the verdict says `same set False`. Found the delinker's missing BSS publics. Fifteenth session. |


### Starsiege-only queue and briefs (2026-11-19, sixteenth session)
- `python3 -I scripts/class_queue.py [--small N] [--top N] [--all]`: untouched class runs ranked by bytes in functions <= 1 KB
  (754 runs, 1,336,852 B, 767,622 B of it in small functions); large functions (e.g. the 47 KB ESBasePlugin::consoleCallback and
  32 KB DatPlugin::consoleCallback, single giant switches, NOT mis-split rows) are counted apart.
- `.venv/bin/python -I scripts/make_brief.py CLASS [START END]`: work/briefs/<CLASS>.md with RTTI, vtable, functions with strings
  and callees, the Tribes headers of the bases, and the Ghidra decompilation of each function (about 65 KB for 37 functions).
- `python3 -I scripts/comdat_order.py OBJ [SUBSTRING]`: communal order in an object (template emission order, BORLAND_QUIRKS O4).
- `python3 -I scripts/swaps.py park NAME "reason" | unpark NAME | list`: park or unpark a tools/swaps.txt line (then run check_state --full).
- **BSim (Ghidra, local, 2026-11-19):** `tools/bsim_build` (about 40 s; H2 database `work/bsim/retail`, no server) then `tools/bsim_similar [thresh] [minsize]` (about 50 s; `scripts/bsim/SimilarFunctions.java`, headless) writes `work/bsim/similar.csv` (function pairs inside retail 1.000). `python3 -I scripts/sibling_finder.py [MIN_SIM] [--csv OUT]` joins it with the status table: unstarted functions that have a `matching` near-twin. Not signed: the two giant consoleCallbacks and one vfunc (decompiler errors).
- **Twin jobs for cheap agents (2026-11-19):** `scripts/twin_jobs.py work/bsim/siblings_090.csv --min 0.99` writes work/twins/jobs/jobNN.md
  (about 20 functions each, the twin's recon source pasted in, the target's decompilation; template instances skipped: they come with
  their file). Agent `twin-matcher` (model sonnet, `.claude/agents/twin-matcher.md`) works one job with `scripts/try_func.py SRC SYMBOL
  0xADDR SIZE` (verdict line: COMPILE-ERROR / NO-SYMBOL / SAME-SHAPE / SAME-INSTRUCTIONS / DIFF; SAME-INSTRUCTIONS, exit 4, since 2026-12-06: all instructions pair, the bytes differ) and appends to work/twins/results.csv. SAME-SHAPE is
  function-level only (call/data targets unchecked); integration into recon/ files is a later, stronger pass.
- **Leftovers job (2026-11-20):** `python3 -I scripts/twin_leftovers.py left2 job06 job08 ...` collects the non-SAME-SHAPE targets of those jobs (last row per address in results.csv) with their earlier attempt into work/twins/jobs/left2.md, for one sonnet pass. Reuse after any new batch of haiku jobs.
- **Twin runs (2026-11-20):** `python3 -I scripts/twin_runs.py [--all]`: twin SAME-SHAPE functions grouped into runs of consecutive retail functions, with bytes and the neighbours' status (integration planning; PROGRESS_LOG seventeenth (2)).
- **Twin classes (2026-11-20):** `.venv/bin/python -I scripts/twin_classify.py [--all] [--csv work/twins/classes.csv]`: each not-yet-swapped twin run classed A (no literals, no vptr stores), B (vptr stores), C (string literals), with counts of calls into swapped/delinked code. `bytes` = real code (twin job sizes; the status table merges unstarted functions). Recipe for integrating class A runs as partial files in `recon/twins/int/code/`: `.claude/skills/starsiege-only/twin-integration.md` (one agent, one run per `check_state --full`).
- **Twin calls (2026-11-20):** `.venv/bin/python -I scripts/twin_calls.py 0xSTART BYTES [OBJ]`: call targets of a retail range, the swapped file each lies in and its real name in `work/retail_relink/x.map` (such callees need the exact mangled name); with OBJ, warns when a class of the object also has code elsewhere (name collision: the relink then routes the real class's vtable slots to your functions).

## Eighteenth session (2026-11-20): review tools
- `python3 -I scripts/file_bounds.py CLASS | START END` / `--eval [--skip N] [--tol N] [-v]`: evidence for the extent of the 1999 file
  around a class run, from the exe's `.reloc` table alone (no disassembly): vtable users (constructors), a lower-bound range (no file
  boundary is possible inside it by the order of code and data references), how far it may reach. Measured on 184 swapped files:
  exact 10, inside the real file 118, too wide 46, shifted 10: a hint, not the file. Future uses: the `--eval` harness scores any
  new boundary rule against the swapped files (try the INIT/EXIT records of `tables/startup_anchors.csv`); the reference list
  (code site -> data target) is a cheap xref source for other tools.
- `.venv/bin/python -I scripts/make_brief.py CLASS`: now widens the class run to `file_bounds.py`'s lower-bound range (the constructor
  is often before the run), prints the evidence in a "File extent" section and lists the functions up to `may reach`.
- `.venv/bin/python -I scripts/second_tier.py [--list]` (about two minutes): function-exact functions outside the relink (EXACT/CALLS
  of unswapped recon files via `port_file.py --all`, twin SAME-SHAPE with sizes from `recon/twins/jobs/`), each address once ->
  `tables/second_tier.csv`; `status_figures.py` prints its totals with the table's date. Future use: the list of functions that are
  one integration step from the headline (S2 and PK targets); `--list` shows them by address.
- `python3 -I scripts/script_index.py`: rewrites `docs/TOOL_INDEX.md` (every script, probe and wrapper with the first sentence of
  its docstring). Run it at each handoff. Future use: a check that every tool has a docstring (it lists the ones without).
- `scripts/status_update.py` now warns when STATUS is longer than about 60 lines, holds answered questions, or lacks the
  "Sessions left" line; `status_figures.py` dates the `tu_report` line (the table is of 2026-11-18).

## Nineteenth session (2026-11-20): Starsiege-only class runs
- `scripts/missing_code_scan.py`: the S2 scan (every not-exact function of the unswapped recon files under `funcdiff -s`, instruction
  counts, first `+` line). A scan read by hand. Run once; rerun when a file is parked with many DIFF functions.
- `scripts/names_from_recon.py NAME...`: guessed names from recon files into `tables/function_names_recon.csv` (symbol and retail
  address from `port_file --all`; constructors, destructors, operator=; slot-number placeholders skipped). Score 94 agree, 0 differ
  against hand-entered rows. `--dry`, `--score`. After every accepted class run.
- `scripts/make_brief.py`: new section "Script evidence" (console commands with usage text, script argument -> member offset,
  guessed names) from the scripting project's tables at retail addresses (`tables/*_retail.csv`, `retail_tables.py`).
- `scripts/function_starts.py`: merges into `tables/function_starts_extra.csv` instead of rewriting; kinds `recon_exact` (exact
  functions of unswapped recon files, from `tables/second_tier.csv`) and `recon_reported` (by hand after `retdis.py`). Run
  `missing_starts.py --csv work/ms.csv` first; the next `check_state --full` splits the status rows.
- `scripts/port_file.py`: honours `SS_SWAPS` (neighbour lookups and `--apply`); before, an agent's `--apply` wrote the real list.
- `scripts/delink_retail.py` (2026-11-21, delink1): outside-communal rule: a communal a swapped object defines and its own fixups locate
  extends the object's range only if it continues the chain (starts at most 3 B after the code/data or the last kept communal; measured
  over 469 swaps: every kept gap 0..3 B). One further away is dropped from the object and its references go to the retail copy (a public
  of the delinked part); prep.log prints "communals this object defines whose retail copy lies outside its range". Pins work for such names.
- `scripts/delink.py` (2026-11-21, delink1): keep references: every delinked part with bytes gets one self-relative fixup per object after
  it, up to the next such part, on 4 free bytes (addend chosen so the bytes stay the same; no .reloc entry), so ILINK32 drops no object
  (quirk L3, trap 17). `SS_NO_KEEPREFS=1` turns it off.
- `scripts/delink_retail.py` + `delink.py` (2026-11-29, DatPlugin_p1): a keep reference that finds no free 4 bytes in its host part was only
  a hidden warning (the list prints 6 of ~12,000), and the object it held was dropped. DatPlugin_p1 took 0x6b5944-0x6b5f24 out of g38, whose
  data shrank to 4 B; eight of its nine keep references were lost, two of them the only hold on helper sets hs40fab0/hs40fd30 (ILINK32 DROPPED,
  code -268). Unplaced references now go to the next delinked part with bytes (`delink_tu.keep_left`); a line `KEEP gNN.obj: holds N keep
  reference(s)` names the part that took them, and `KEEP WARNING` is printed if none is left. Gate: the baseline relink stays identical
  outside .reloc (1026 files) and the failing list passes (1027, ALL CHECKS PASSED); on the full list g45, g184, g194 take carried references.
- `scripts/delink_retail.py` (2026-11-29, teamHost_p3): a carried keep reference could land in the object it points into (g52 =
  0x419934-0x419970, dead code between helperSet_419840 and chatHelpers_419970; the 52 B part before it had no room): a self-reference keeps
  nothing, ILINK32 dropped g52 and s52 and the code after 0x4199e4 moved -176. A carried reference now skips its own target part
  (`KEEP g53.obj: ... anc_419934`). Gate: the failing list (1032 files) passes, ALL CHECKS PASSED. The standing `KEEP WARNING: 27` (references
  after the last part with room) is unchanged by it and does not fail the relink.
- `scripts/delink_retail.py` (2026-11-26, netStats_p1): the chain had no reference INTO g00, and ILINK32 drops a single unreferenced
  segment too (g00 kept for its data, its 272 B `_TEXT` gone, code -272). The next delinked part with bytes now references g00's code
  anchor (`SS_NO_G0REF=1` turns that off), and the dropped-object check looks up each delinked part's anchors per segment in `x.map`
  (scored: names `g00.obj _TEXT (anc_401108)` with the switch, silent without it on 757 swaps).
- `scripts/names_without_retail.py` (2026-11-26): names held only at a 1.004 address (code_analysis, definition_ctors, script_callbacks,
  ctor_dtor_renames) with a retail address proposed from the neighbour pairs of function_names_retail.csv; never writes; `--line` in session_start.
  Gate (leave-one-out, round 1): 7117 pairs, agree 6481 proposals 99.7% right, one-neighbour 438 98.2%; 169 code_analysis rows: agree 151 98.7%, one-neighbour 11 of 11.
  Added by the lead the same day: verdict `paired` (the pair table knows the retail function, the name is not on it), the note
  "retail function HAS the name X" when the target is named otherwise (16 of 79 targets: the proposal or a name is wrong), and rows whose
  target carries the same name under its namespace are dropped as filled (6). `session_start.py` prints the `--line` count.
- `scripts/script_index.py` (2026-11-26): `[venv]` at the end of a TOOL_INDEX line = the tool imports capstone at module level (itself or
  through our modules): `.venv/bin/python -I`. 30 tools; scored 12 of 12 against what the session ran.
- `scripts/addr_comment_lint.py` (2026-11-21, cheap item): the `// 0xADDR` comment above each function of a swapped recon file against
  its relinked address (swaps address + offset in work/m4/<stem>.obj); any address of the block counts; `pad` = the comment names the
  alignment before the function. Gate in its docstring (3 of 3 plants caught; 481 agree, 0 mismatches on 2026-11-21). Run it after a
  class run's accept, before the commit.
- `scripts/name_conflicts.py` (2026-11-22, multiplier): one name per retail address. Per swapped object, the retail address each
  external lands on (obj_externs.resolve) against the swapped definitions: UNRESOLVED-AFTER-SWAP (a caller uses another name than the
  swapped definition: the relink fails) and TWO-NAMES (two names for a not-yet-swapped address: breaks when it is swapped). `--new OBJ
  ADDR` checks a part before its swap; `accept_run.py NAME` runs it and refuses --merge on UNRESOLVED. Gate: 4 of 4 failures of 2026-11-21.
- `scripts/stack_width_check.py` (2026-11-22): the stack bytes a Borland mangled name implies (__fastcall: this and up to three
  integer-sized arguments in registers, the callee pops the rest) against the retail callee's `ret N`. Current tree: 0 mismatches of
  2,098 judged; catches 45 of 57 planted width errors, blind to width-keeping ones (gate in its docstring). Use it when a call site's
  pushes differ.
- `scripts/delink_retail.py`: **KNOWN_AT rule** (2026-12-05, 184th): a communal the object keeps but never references is located by its
  bytes after the object's code or data; such a place is now refused when a fixup target of the communal, read there, is an address the
  swaps' own fixups know under ANOTHER name (`KNOWN_AT`, address -> the one name; an address with several names is not used; a segment name
  `_BSS`/`_DATA`/`_TEXT` is exempt). Each refusal is a line `KNOWNAT-REFUSE obj: communal at ADDR: its target X is [Y]` in prep.log.
  Why: hudMtrCtrl_p1's unreferenced `VectorPtr<void*>::front`/`back` (`call begin; ret`, 6 B, the call masked) matched simGuiHud_p8's
  `call HudMtrCtrl::onRemove; ret` at 0x523cec and the part overlapped its neighbour. Gate: on the 1,349 lines the placement pass changes for
  hudMtrCtrl_p1 only (24 refusals, all at 0x523cec; text end 0x523d02 -> 0x523ce9), ALL CHECKS PASSED. First form, same day, failed its
  gate unnoticed: without the segment exemption it refused three right matches (target `_BSS`, known to other swaps as the first variable:
  ecm_p2, aiManeuver_p49, missionBrief_p2; 504 B of rows fell back to retail's bytes while the relink still passed: a refusal costs
  headline, not a failed check, so read `grep KNOWNAT work/m4/prep.log` whole after a delinker change). Limits: needs the other swaps, so
  `swap_preflight.py` (one object alone) cannot apply it and reports hudMtrCtrl_p1's line as an owner overlap; names pinned in
  `tools/communal_pins.txt` are added to KNOWN after KNOWN_AT is built (not measured); a caller's stand-in name for an address that ONE
  other swap knows by its real name would be refused (not seen on 1,349 lines).
- `scripts/delink_retail.py`: later-communal rule: a name pinned in `tools/communal_pins.txt` (address outside all swaps) is dropped
  from every swapped object that defines it without keeping it, so a pin works whichever comes first in link order. Pin the copy
  retail's callers of that object call (`xref.py`), never a name other swapped files use with another copy (`backport/traps.md`).
- `scripts/export_for_agents.py`: `docs/SCRIPT_FACTS_FROM_RECON.md` and `docs/AI_ORDERS.md` on the list for the scripting project.
- `tables/blockers.csv` (by hand): exact bytes that wait on one cause, the blocker, what differs, rounds spent. The order for PK.
- Agents: `.claude/agents/matcher.md` (sonnet; standing rules for a class run; full report to `recon/notes/reports/`),
  `.claude/agents/verifier.md` (haiku; numbered claims, one line each). `scripts/parallel_wrap.py` is the accept tool for a
  single agent's run too (rebuild, candidate lines, `functional` re-check).
- Agents' part generators are kept in `recon/program/tools_hud/`, `tools_orders/`, `tools_inputcfg/` (regenerate parts from a draft).

## C++ permuter: `scripts/cpp_permuter.py` (2026-11-20)
Rewrites one function of a recon file with source passes that decided earlier matches (BORLAND_QUIRKS C20-C39) and keeps the variants that
raise the score (exact, same size, funcdiff -S, raw similarity). The idea is decomp-permuter's (weighted passes + a diff score); that tool
parses C only and targets MIPS/PPC/ARM, so this one rewrites C++ text. Passes: split_and/join_if, swap_cmp, not_form, swap_decls,
hoist_decl/sink_decl, inline_var, reverse_if, chain_assign/split_chain, compound, incr_form, for_init. The source is never edited: the best
body goes to recon/notes/permuter/<tag>/best.cpp with a log of the passes that improved; a human applies it (an improvement can be an
accident: keep only sensible changes, the decomp-permuter authors' advice). Gate: 4 of 4 planted reversions recovered (docstring).
Usage: `.venv/bin/python -I scripts/cpp_permuter.py FILE "Class::func(" '@Class@func$' 0xADDR [--depth 3 --beam 3]`; batch:
recon/notes/permuter/run_20261120.sh.

## Twentieth session (2026-11-20/21): accept routine, lint, guards, probes
| tool | what it does, when to use it |
|---|---|
| `scripts/accept_run.py NAME` / `--merge` / `--post` / `--since REV` | The lead's accept routine for one agent run: added swaps lines, every function of every added part against retail at its swaps address (raw bytes, fixups masked), merge, and after the full check the records (names, starts, second tier, lint, figures). Gate: 34 parts, 63 functions, 11,611 B all 100%; a part 16 B off reads 2%. A byte-identical twin also reads 100% at its sibling's address: the relink decides. |
| `scripts/table_lint.py` | Every `tables/*.csv` row has the header's field count. A `check_state` step (every mode). Gate: flags the 21 bad rows of commit 3a156bd. |
| `scripts/cpp_permuter.py` | Section above. Results as `best.cpp.txt` under `recon/notes/permuter/` (never `.cpp` there). |
| `scripts/function_starts.py` | Now makes the `data_ref` starts itself (code addresses that data references; 94.7% precise in swapped code); `--no-dataref` to skip. |
| `scripts/find_in_retail.py --exe PATH` | Search a compiled object's functions in another exe (a tool binary, another build). Used for RemapArt (8 of 9 byte-equal) and the Tribes demo. |
| `scripts/cs_reference_join.py` | `name_in_1000` is now y / part / n and `sweep_1000` joins the scripting project's in-game sweep: use `sweep_1000` for "does 1.000 know this command"; a name can be built at run time (TedPlugin: `"%s%s"` of `Ted::` and the short name). |
| `scripts/diff_1004.py` | A rerun never turns `same`/`differs` back into `unknown` (new function starts lose 1.004 pairs). |
| `scripts/port_file.py` | Ignores `recon/notes` and `recon/twins` when it looks a file up by name. |
| `scripts/second_tier.py` | Counts files `next_targets.py` marks `stale` too. |
| `scripts/make_brief.py` | New section "Twin code": functions of the range a twin job already wrote. |
| `scripts/exchange_import.py` | Takes `command_sweep.csv`, `var_defaults.csv`, `var_defaults_client.csv`, `message_checks.csv` (R-016..R-018). |
| probes (`scripts/probes/`) | `end_markers.py` (file-end marks scored), `dataref_starts_eval.py`, `name_strings.py [--misses]` (strings of low-confidence names), `flag_probe2.py` and `remap_flags.py` (flag variants), `bitset_hole/gen2.py` (inline dead slots, C33), `tribes_demo_equal.py`, `patch_step_pairs.sh` + `patch_step_diff.py` (1.000 -> 1.002 changed functions). |

**Waiting for a long command in this harness:** start it with the Bash tool's background option and wait with a second background
command `until grep -qE "ALL CHECKS PASSED|FAIL" work/check_full.log; do sleep 5; done`; a foreground `sleep` is refused. Always
match the failure words too, or a failed run waits for ever.


## Twenty-second session (2026-11-22): parallel class runs, the C10 probe, a guard fix
| what | where | note |
|---|---|---|
| parallel S1 class runs | `.claude/workflows/starsiege-classruns.js`, skill `parallel-run` section 7, items `recon/notes/classruns_<date>_args.json` | one sonnet `matcher` per class, own `SS_WORK`/`SS_SWAPS`; the script refuses overlapping `limits` and duplicate names; wrap-up with `accept_run.py NAME --merge`, one full check, `--post`. Not run yet: a syntax error would show at the launch (no node here; only the brackets were checked) |
| C10 context probe | `scripts/probes/c10_context.py FILE TARGET... [--lines A-B]` | one compile per removed preceding function (or line range), prints each target's size, verdict and first prologue difference; edits the file in place and restores it; gate in its docstring (met on toolPlugin) |
| exchange picks triage | `pe_triage.py data/inbox_picks --csv tables/evidence_inbox.csv` | the `--csv` file is rewritten whole: always pass the whole `data/inbox_picks`, never one subfolder |
| `guard_other_projects` false positive and a gap (fixed 2026-11-22 on the owner's word: "Fix the guard hook issues") | `.claude/hooks/guard_check_state.py` `prot()` and its git branch, `guard_other_projects.py` | (1) `git -C recon checkout <file> include/<header>` was refused as "another project": the shared `prot()` treats `include/...` after `-C recon` as protected, a rule only the check_state guard needs; the flag `RECON_REL` (set False by `guard_other_projects.py`) switches it off there. (2) `git -C <other project> checkout/commit/add/...` passed, because only the arguments after the subcommand were looked at; a git write whose `-C` folder is protected is now blocked (reads such as `log` pass). Tests: `scripts/hook_test_projects.py` all 26 as expected (4 new cases), `sh scripts/hook_test.sh` 10 of 10 and extended 24 of 24; the refused command run live on a clean tree passes. A first attempt without the owner's word was refused by the permission classifier: guards are changed only when the owner says so |

## Twenty-third session (2026-11-22): review of plans, exchange, tools, skills (owner: "tighten up our goals so work isnt doubling up via the exchange"; "improve them")
| what | where | note |
|---|---|---|
| doubled work in the exchange made visible | `scripts/exchange_check.py` (exported) | `TWICE` line: one `.csv` name from two projects with at least half of the smaller copy's lines equal (found `ingame_results.csv`, 403 lines equal; not the two different `picks.csv`); requests we answered (`Answered: **ID**` / `Noted:` lines in our own REQUESTS.md) are counted apart; statuses `answered` and `note` are not open; "your open requests" by addressee; `--find WORD` over every MANIFEST and REQUESTS (look before asking or building) |
| one source per table | `scripts/exchange_import.py` (`RUN_TABLES`) | a table made by game runs is taken from the lab when the lab publishes that name, else from the scripting project; the old import copy is in `tables/superseded/` (not linted, not regenerated) |
| session start shows the whole exchange summary | `scripts/session_start.py` | from "new or changed" on, plus ERROR and TWICE lines (it cut the output to its last four lines before) |
| doc_refs | `python3 -I scripts/doc_refs.py [FILE...] [--all] [--selftest]` | names of files that CLAUDE.md, the current docs, the skills, agent pages and workflows mention and that do not exist; self-test 12 of 12 planted, 0 of 12 good flagged; live: 6 lines after two rounds, 3 of them stale (fixed), so a hint list, not a `check_state` step. Run after changing a skill or a doc (handoff step 0) |
| briefs carry what the game showed | `scripts/make_brief.py`, section "Game evidence" | for the commands a range handles: up to 3 lab findings per command (`tables/from_lab_engine_facts.csv`, 1.000 first) and the 1.000 sweep answers unknown / crash / hung. Tested on HercPlugin (13 lab lines, e.g. the setPilotId server ends; `CollisionDetail` unknown). 24 handler commands have lab rows today (ESBasePlugin 16, HercPlugin 6) |
| exported skill `starsiege-exchange` | `tools/agent_kit/skills/starsiege-exchange/SKILL.md` | four projects, `--find`, whom to ask, one table one writer; its "Never" list no longer forbids forum pages and member lists (README rule 8, owner 2026-11-19) |
| one writer per run table (owner's decision, same day) | `exchange_check.py` `RUN_TABLES`, `exchange_import.py`, README rule 12 | `TWICE` names whose copy goes; `NOTE` = a run table another project still publishes alone; the importer moves our superseded `tables/from_scripting_<name>` to `tables/superseded/` when the lab's copy arrives; readers of the command sweep take the lab's copy if there is one |
| guard: a Python READ refused as a write (fixed on the owner's word, 2026-11-22: "Please fix the guard hook issue") | `.claude/hooks/guard_check_state.py`: `open_writes()`, `mode_in()`, `call_args()`, `mode_writes()` inside `python_writes()` (shared by `guard_other_projects.py`) | before: any string within seven tokens after `open(<protected path>` holding w, a, x or + counted as a write mode, so `open(X + 'wanted.csv', encoding='utf-8')` was refused, while `open(os.path.join(<protected>, n), 'w')` and `Path(<protected>).open('w')` passed. Now only the mode decides: the second positional argument of an enclosing `open()`/`fdopen()` (the first of `.open()`) or `mode=`, when a string in it is made of mode letters and has w, a, x or +; the path may sit anywhere in the first argument. Old against new on 9 snippets: 3 wrong before (1 false refusal, 2 misses), 1 now (below). Suites: `hook_test_projects.py` "all 35 as expected" (9 new cases), `hook_test.sh` 34 ok lines, "extended set: 24 of 24"; the refused read run live. **Not changed:** a read with a string `.replace()` on the same statement (`open(P).read().replace(...)`) is still refused, because `replace`, `copy`, `remove`, `move` are writer names (`os.replace`, `Path.replace`); narrowing that could let `Path(P).replace(dst)` through, so it stays (owner, 2026-11-22: "use the workaround to do the replace on the next line from now on"): assign the text on one line, replace on the next |


## Twenty-fourth session (2026-11-22): the owner's links, the second compiler
- `scripts/github_org_survey.py ORG OUTDIR`: every repository of a GitHub organisation with its file tree through the public API (60
  requests an hour, answers cached), no clone; prints sizes, kinds and the binaries, symbols and archives of each.
- `scripts/memstar_sites.py [DIR]`: `tables/memstar_sites_retail.csv`, every patch site of the community `mem.dll` source with its
  1.004 function and that function's retail partner (gate 332 of 338 against `tables/memstar_function_pairs.csv`). For the work
  after the goal: `docs/AFTER_RECONSTRUCTION.md`.
- **Two compilers.** `C:\BC5` (bcc32 5.2, calibrated, never touched) and `C:\CB3` (bcc32 5.3, C++Builder 3): set
  `BC5_DIR='C:\CB3'` before any tool that calls `tools/bcc32`. 5.3 writes every function into its own virtual segment, which
  `calibrate.parse_omf` and `tool_compare.functions` do not read: use `scripts/vseg_funcs.py` (`funcs`, `same`, `found`).
- `scripts/probes/compiler_compare.py EXE...`: which compiler made a build (functions the two compile differently, and which form
  each binary holds). `scripts/probes/source_check.py FILE`: a stuck function's source tested against the five 5.3 pre-releases,
  with a baseline line; skill `starsiege-only`, "When a function is stuck", step 5.
- `scripts/probes/tool_flags_sweep.py SRC EXE...` (which flags built a tool binary: `dBshow.exe` is release flags plus
  `-pc -DDEBUG -x -k -r-`), `tool_frames.py OBJ EXE START` (frames of a file's functions beside the tool's, paired in order; 5.2
  objects only), `multi_compile.py SRC...` (several files in one compiler process, as Dynamix's makefile did; changes nothing for C10).
- `scripts/probes/compiler_census.py [-j N] [--reuse]`: every swapped `.cpp` compiled with 5.3 too and compared with the relink's
  verified objects in `work/m4` (run `tools/check_state --full` first); `tables/compiler_census.csv`. Answers whether a file of the
  relink could be a 5.3 build (2026-11-22: none; 533 functions in 169 files only match as 5.2 output). About 15 minutes with `-j 8`.
- A background command that writes its log into a folder the tool itself creates fails before the tool starts (the census, first
  start): `mkdir -p` the log folder in the same command line.
- Friction met: `data/archive`, `data/iso`, `data/extract` are read-only, so new intakes went to `data/github`, `data/web` and
  `data/toolchain` (skill `evidence-intake` now says so); `pgrep -f check_state` matches the shell that runs it (use `pgrep -x`).

## Twenty-fifth session (2026-11-22): second review of plans, exchange, tools, skills, docs (owner, same words as the twenty-third)
| what | where | note |
|---|---|---|
| `--find` reads inside dropped files | `scripts/exchange_check.py` (exported) | besides file names, the manifests' `what` and request rows, every dropped `.md`, `.txt`, `.csv` under 8 MB is searched: one `inside` line per file (count, first line). Before: `--find .mis` could not show a document or index that names a tool. Checked on three words that stand only inside a file (docstring). Round 2, the same day: those three were all in other projects' drops, and a word inside a file of OUR drop was not found (its files lie under `<for>/`): fixed after the first export of the tool index showed it; `--find parse_mission` now names `both/docs/TOOL_INDEX.md`, and the lines print the real path |
| files two projects hold | `python3 -I scripts/held_twice.py [--same] [--kind docs\|scripts\|skills]` | our notes, tools and skills (also the exported ones of `tools/agent_kit`) against the same names in the other three projects, read in place: 53 equal, 3 differ on 2026-11-22 (gate in the docstring, two rounds). Handoff step 6a. A `DIFFERS` line for `starsiege-exchange/SKILL.md` = that project has not taken the new copy yet |
| export refuses an option as its folder | `scripts/export_for_agents.py` | `--help` was taken for OUTDIR and a whole export (70 files) was written into a folder of that name in the repo root; now an OUTDIR starting with `-`, or none, prints the usage and writes nothing |
| the `--help` trap, stated once | `scripts/script_index.py` (header of `TOOL_INDEX.md`), skill `inbox-intake` | 181 of 186 tools have no help option; 13 of them write to a path taken from the first argument (extract_rtti, extract_vol, gen_strings_h, iscab, iso_bin, lzh_decode, lzh_encode, make_brief, parse_function_list, read_i64, sizeof_probe, twin_jobs, twin_verify). Not changed one by one (eight are held or exported byte for byte elsewhere: a new hash is a `CHANGED` line for three projects); read the docstring: `sed -n 1,15p scripts/NAME.py` |
| owner questions, one line each | `scripts/session_start.py` | prints the numbered open questions of STATUS line by line and stops at "Decisions in force" (it printed the first 600 characters of a paragraph that had grown into a decision log) |
| requests as a package | `docs/WORK_PACKAGES.md` X1, STATUS Next item 0, skills `inbox-intake` (step 7) and `handoff` | cut by cost: a reading in byte-exact code now; of a format tool the container now, fields with the class run; code not started joins the class order. `Part of **ID**` keeps a request open in the checker |
| the tool index is exported as a catalogue (owner agreed 2026-11-22) | `scripts/export_for_agents.py` (`SETS`), `from_reconstruction/both/docs/TOOL_INDEX.md` | 71 files in the export; `--find parse_mission` now shows it. The index changes whenever a tool is added: the others then see one `CHANGED` line |
| **Guard gap, fixed on the owner's word (2026-11-22: "I agree with all of your suggestions"):** the two paths are in the list, `scripts/hook_test_projects.py` has six lab cases (four block, two reads pass): "all 41 as expected"; `hook_test.sh` 34 ok lines, "extended set: 24 of 24"; two deny lines in `.claude/settings.json`. As found: | `.claude/hooks/other_projects.txt` | the lab's working folder and `from_lab/` are not listed: a redirect and an Edit into `from_lab/`, `sed -i` and an Edit in the lab project all leave the hook with exit 0 (the same Edit in `from_archive/` exits 2). Proposed: the two paths, four `block` cases in `scripts/hook_test_projects.py`, `Edit(//home/olli/claude/starsiege-lab/**)` and `Edit(//mnt/c/starsiege_exchange/from_lab/**)` in the deny list of `.claude/settings.json`. STATUS, owner question 1 |


## Twenty-sixth session (2026-11-22): tools made or changed
| what | where | note |
|---|---|---|
| `.mis` container and fields | `scripts/mis_tool.py` (`dump`, `build`, `check`) | L-007 for the lab; gate 75 of 75 retail missions byte for byte; `place` (5 classes, 4,226 objects) and `vehicle` (755, pilot id) views; layout in `docs/MIS_FORMAT.md`; exported |
| LZH final byte rule | inside `mis_tool.py` (`vehicle_put`) | `lzh_encode.py` adds one final zero byte the retail streams lack: dropped when the stream still decodes the same (755 of 755 byte for byte); `lzh_encode.py` unchanged |
| replace carried names | `scripts/names_from_relink.py --replace` | 713 names replaced, old ones in `tables/names_replaced_relink.csv`; check names not in `tribes/` by hand (they are guesses) |
| T1 measurement | `scripts/probes/t1_partial_rows.py` | 0 of 14,137 status rows partly in swapped code |
| note | `xref.py` | "0 hits in 0 functions searched" means no function holds the address as a dword (the count is after the filter), not a broken tool |

## Twenty-seventh session (2026-11-22)
| what | where | note |
|---|---|---|
| people and words in recordings | `scripts/rec_people.py` | A-005; gate: the Dynamix recordings 0 undecoded packets, Tribes files reported as not decoded; `readable = n` marks misdecoded text (ATR2, protocol 0.305) |
| StaticInterior fields | `scripts/mis_tool.py` (`"interior"`) | 333 of 333 retail nodes; 75 of 75 files still byte for byte through the writer |
| parallel wrap-up | skill `parallel-run` §7 | `--post` before the recon commit; checks A/B/C; twin-copied cast targets can be wrong |
| swap_bisect with SS_SWAPS | `recon/program/tools_ppsc/swap_bisect_ss.py` (agent ppsc) | not adopted yet: `scripts/swap_bisect.py` reads tools/swaps.txt only |

## 2026-11-23 session (class runs, file tools)
| what | where | note |
|---|---|---|
| stand-in rename after a class run | skill `starsiege-only` (When a function is stuck), `scripts/accept_run.py` docstring | five runs blocked by a caller's stand-in name; rename with a typedef, add the lines by hand, check_state --full + name_conflicts on work/m4 decide |
| type-descriptor pins from RTTI | `scripts/xt_pins.py` | gate 12/12; pins are right by address, whether they help is the relink's word |
| canonical vehicle streams | `scripts/mis_tool.py check` | a writer's gate must force the re-encode: the old round trip returned unchanged input and hid a cut stream (lab: Hercs not created); 994 .mis measured |
| recordings, Starsiege only | `scripts/parse_recording2.py`, `scripts/ssnet.py` | kind 8, per-record control size, timed/Tribes refused, version reported; tables from the 1.000 exe; 55 of 56 Starsiege recordings |
| Clickteam installers | cicdec 3.0.1 under Wine (docs/TOOLCHAIN.md "Third-party readers") for Install Creator; `scripts/clickteam_im.py` (ours, stdlib) for the older Install Maker layouts cicdec refuses ("File list could not be read") | cicdec: owner's OK per tool, own Wine prefix; clickteam_im: read-only, `--out` a new empty folder |

## 2026-11-23 session after the restart (lead): tools made or changed
- `scripts/omf_communal.py strip_leading_literals` + `_blank_trailing_literals`, hooked in `delink_retail.py` after O3 (quirk O3b):
  a tail part's unreferenced header literals (`.dtb .dtf .sae .bay`) are stripped (leading; the padding to an aligned initialiser goes
  too) or blanked (trailing) where retail's bytes at the part's _DATA address lack them; `O3b:` lines in prep.log. Gate in the docstring
  (fired on none of 574 swapped files; p6, p8c, joinDelegate p5 then passed). Light private headers are no longer needed for that.
- `scripts/probes/o3b_test.py`: what O3b does to one object before a relink (3 of 3 predictions matched).
- `scripts/mis_tool.py check`: verdicts SAME / OTHER ENCODER / SHORT; `vehicle_reader_need` (the game's LZH read-ahead, from the code:
  LZHuffman::getBit, BlockRStream EOS, Tank/Herc::read ReadError). `scripts/lzh_decode.py lzh_decode(stats=)` gives the bits used.
- Isolated full checks for the lead: `SS_WORK=work/<name> SS_SWAPS=work/<name>/swaps.txt tools/check_state --full` tests a swaps change
  without touching tools/swaps.txt (used for every O3b part; promote with cp, then the standard check). Since the third review: only
  while an agent runs or for two candidates at once; otherwise test in the standard folder (two checks for one result, WORK_PACKAGES §1.7 e).
- Trap (matcher page): an agent that ends its turn "waiting for" a background permuter is not woken; foreground with a timeout.

## 2026-11-23 thirtieth session (third review): tools made or changed
- `scripts/session_review.py` (new): where a session spent its tokens, from its transcript: requests, context per request, cost
  shares, results by kind of command, largest results, failed and repeated commands, agents, notifications; `--now` (one line: the
  running session's context, OVER above 150k) and `--last` (one line for the last finished session). Checked on the twenty-ninth
  session: 253 requests = 253 distinct request ids; cache read within 1% of the sum of the context sizes.
- `status_update.py`: warns when STATUS is over 9,000 bytes; ends with `session_review.py --now`. `session_start.py`: the exchange
  part is no longer cut at 16 lines; ends with `session_review.py --last`.
- `exchange_check.py`: more than 12 new files are printed by folder, smallest first (`--all`: every file). Exported to all.
- `export_for_agents.py` removes `__pycache__` folders from our drop; `mis_tool.py`, `ssnet.py` write no bytecode.
- the Dynamix-binaries index tool is now `toolbin_index.py` (it was run by mistake for `script_index.py`); the table keeps its name.

## 2026-11-23/24 thirty-fifth session (Tribes first, the fork headers, the June 1999 MSVC build): tools made or changed
- `scripts/calibrate.py` `glob_inc()`: the Glide SDK folder of the Tribes tree (`darkstar/Dgfx/glide`) is on the include path (it is not
  named `inc`, so glide.h was never found: glidein, gglidedev, glidesfc, glidetx compile now). A header a Tribes file misses: `find tribes -iname NAME` first.
- `scripts/port_file.py`: finds sources with an upper-case `.CPP` (PERSIST.CPP, GRAM.CPP).
- `scripts/probes/fork_headers_bc5.py SRC OUT --patches recon/notes/fork_headers_bc5_patches.txt`: Borland 5.02 readable copy of a third
  party's re-created Tribes game headers (gate: 116 of 205 game files compile); `scripts/probes/tribes_program_sweep.py --fork DIR`.
- `scripts/fork_names.py` (`--survey`, `CLASS [--body]`, `--grep WORD`): names from those headers; printed by `tribes_relatives.py`
  in every brief (its gate re-run: 90% / 95%).
- **Dynamix's June 1999 MSVC debug build** (`data/tribes_initial_80988cf/`): `scripts/probes/msvc1999_check.py` (the lead's reader:
  `names ROOT WORD`, `pdb PDB`, `classes PDB [WORD]`, `type PDB CLASS [--methods]`, `locals OBJ WORD`, `sizes ROOT [--csv]`; gate: every
  type stream parses to its exact length, no unknown leaf, offsets ascending) and `scripts/msvc1999.py` with `probes/msvc1999_vs_tree.py`,
  `probes/msvc1999_gate.py` (the agent's independent reader; tables `msvc1999_symbols/types/locals/vs_tree/class_sizes_seen.csv`;
  the two readers agree on all 2,350 class groups). Use: `locals` before any engine function, `type` before any engine header;
  a class changed after retail: look in `Terrain2/dmterr.pdb` and the exporter's `vc50.pdb` first (older header copies).
- `scripts/probes/names_census.py [--csv tables/names_missing_classes.csv]`: names found against names missing.
- `scripts/debug_scan.py PATH... [--csv OUT]`: files that carry names (PDB, TDS, objects, libraries, exes with debug information,
  unstripped ELF, linker maps, leftovers, Dynamix build names, developer paths); gate in its docstring; exported to the archive (R-050).
- Habits this session showed: (1) `tools/check_state` is started from the project root (started from `work/` it never ran; the log
  said so and I did not read it); (2) a wait loop must not `pgrep -f` a pattern that its own command line holds: run the long command
  with run_in_background and act on its notification; (3) a text replaced inside a CSV by hand: no commas, or go through the csv
  module (`table_lint.py` caught six broken rows); (4) evidence handed to an agent is still read first-hand before a verdict on its
  worth is written (owner, twice); (5) the context passed 400k tokens: after a `/clear` advice that the owner does not take, keep every
  step to one command and put long jobs into agents.

## 2026-11-24 thirty-ninth session: tools made or changed
- `scripts/gap_owner.py` (new): probable size of a Tribes file whose split_map range stops at its last NAMED function (the CHAIN rule:
  following `?gap` rows and `class:` rows the Tribes file names, up to the next file). `--gate`: 76% on the 103 cut-short swapped files,
  median overshoot 52 B. `next_targets.py` prints its list (files that do not compile included); `class_queue.py` lists class runs in a
  Tribes file's chain apart ("probably a Tribes file's tail"). A hint for ranking, never a file bound.
- `scripts/work_coverage.py` (new; rule WORK_PACKAGES §1.7b): every unstarted function in exactly one bucket by the work list that shows it
  (asserted to add up), the BLIND ranges with their neighbours, and `CUT SHORT?` for not-swapped Tribes files whose named functions are
  under half of a second estimate (source definitions, June 1999 object). `--line` is printed by `session_start.py`; gate in the docstring.
- `scripts/class_queue.py` (changed): a run leaves the ranking only when a recorded class run worked it (`tables/class_runs.csv` ranges),
  no longer when any one function matches; worked runs with code left and Tribes tails are listed under the ranking.
- `scripts/session_start.py` (changed): prints next_targets' gap_owner section (it cut the output after six lines) and the audit line.

## Forty-second session (2026-11-24)
- `omf_communal.strip_leading_literals` (quirk O3b) has a trailing cut: after the header literals are stripped, dwords at the end that hold
  only the object's own old padding are cut when retail's bytes there are not zero (FearDynamicDataPlugin_p2, 712 -> 708 B; DELINK.md
  "O3b trailing cut and a vtable pin"). Gate: the 644 other lines relinked unchanged.
- Data references per function of a cut, without a new tool: `for r in "ADDR NBYTES" ...; do .venv/bin/python -I scripts/retdis.py $r |
  grep -o '0x6e[0-9a-f]\{4\}' | sort -u; done` (retdis takes ADDR and a BYTE COUNT, not an end address). A part's literals must start on
  a dword or use the mid-dword device; a vtable after another part's literals needs a communal pin of its block (`@Class@3 ADDR`).

## 55th session (2026-11-25): terrain reader
- `scripts/ted_tool.py` (`dump`, `check`, `heights`; L-014): `.ted.vol`, GridFile `.dtf`, GridBlock `.dtb` (versions 1, 3, 4, 5).
  Gate in its docstring (157 of 157 held volumes to the last byte). `vol_hash.members_raw()` gives each member's bytes (shared reader).
- `script_index.py` takes a tool's description up to the first colon: start a docstring's first line without one.

## June 1999 names onto retail (`scripts/june_names_retail.py`, 2026-11-26)
Proposes names from the June 1999 MSVC 5.0 debug build for retail 1.000's unnamed engine functions by order alignment, per June
object: the out-of-line functions of an object sit in ONE non-COMDAT `.text` section in source order (measured: 158 objects with
functions, every one has exactly one such section; header inlines and templates are COMDATs and are left out), retail functions in
address order (`function_names_retail.csv`, `function_names_recon.csv` over it; stand-ins `vfunc_N`/`func_N`/`sub_X` count as
unnamed). Same-named functions are anchors (longest increasing chain); between two anchors equal counts are paired in order (tiers
A/B/C), more June than retail functions only when exactly one choice passes the `ret N` argument check (tier D). Check per pair:
Borland `__fastcall` stack bytes (`ret N`) against the June signature; a retail stand-in's class must match the June class.
Gate (two rounds, docstring has the table): anchors hidden 1, 2 and 3 in a row, 99.7-99.8% precision at 84-87% coverage; simulated
June-only functions, tier D 97-98%. MSVC trap: statics are emitted after their first caller (console.obj), Borland keeps source
order. Output `tables/msvc1999_names_retail.csv` (proposals only: the lead checks them before `function_names_recon.csv`).
First run: 17 proposals (Core 9, Dgfx 8); the remaining 642 June-only names are mostly not in retail (glLoader wrappers, Window
proxies, Terrain2, C forms of the Ml .asm files) or June-only functions in a gap (buildCoverBitmap and 28 others).
`--show --obj WORD` prints every gap of an object; `--gate` the gate.

## 75th session (2026-11-26): the queue's row rule, record_run key
- `class_queue.py`: one row-level rule, `categories()` (tables/not_class_runs.csv -> not_run; inside a recorded run's retail_range ->
  worked; inside a gap_owner chain -> tail; else queue), called by `work_coverage.py`; both print the same four totals (queue 484,660 B
  on 2026-11-26). `tables/not_class_runs.csv`: blocks that are a known file's inline/communal tail, not a class (three rows, evidence in `why`).
  The queue's range column shows the open rows only; a class may appear in the queue and under "worked" at once.
- `record_run.py`: the class_runs key is run + file (a run that writes two files gives two records; ircjoin was refused before).

## 77th session (2026-11-27): the wave tools (review of the five-agent wave)
Usage and each gate's score are in the docstrings; what each is for:
- `scripts/wave_items.py [N]`: drafts a wave's items (workflow `starsiege-classruns`): whole unported Tribes files first, then the class
  queue's top rows; skips blocked rows, single-run families and back-port continuations and says so; makes the briefs; `range` from the
  brief, `limits` cut at the other items, recorded runs and swapped files; twins, existing files and the Tribes check into `facts`; a
  self-check (no two limits overlap, none holds a swapped file); writes `recon/notes/classruns_<date>_args.json`. 18 s for five items.
  Gate probe `scripts/probes/wave_items_gate.py` (range equal to the hand-made args for 17 of 28 older items; Tribes check 5 of 5).
- `scripts/accept_run.py`: `NAME NAME ... --merge` (several runs, one call), `--post NAME ...` (ONE project-wide pass for the whole wave,
  one line per run first), a covered twin line is dropped on `--merge` (TWIN COVERED), a line the committed list has lost is not put
  back (NOT RE-ADDED), `--list FILE` / `--base REV` for a replay on a scratch list.
- `scripts/record_run.py`: a record that is in the tables already is skipped and printed; only a contradiction (same key, other cells)
  refuses, with both rows. Cause of the old refusal: `--post` writes a `confirmed` start for every swapped function before this runs.
- `scripts/swarm_cost.py FOLDER`: per agent of a workflow run tokens, requests, cache read, cost units, tool uses, minutes, and what
  went in (lines and verified bytes); appends `tables/swarm_runs.csv`. The table for comparing models (one item per wave with `model`).
  `scripts/session_review.py --agents` now lists workflow agents too (they were invisible).
- `scripts/range_state.py LO HI`: status runs, swapped files, holes and placed Tribes files of a range (`--all`: the gate).
- `tables/tribes_ranges.csv` (lo, hi, tribes_file, evidence): a Tribes file placed by hand where `split_map.csv` anchors nothing
  (itrcollision.cpp 0x5fe430-0x600954). Read by `gap_owner.py` (so by `class_queue.py`, `work_coverage.py`, `next_targets.py`).
- `scripts/next_targets.py`: the section of unswapped Tribes files hides nothing now (every file with unstarted code has a row, the
  rest are named in one line; the 1,500 B threshold hid fearGuiIRCBanControl.cpp); `session_start.py` prints the whole section.
- `scripts/probes/makefile_holes.py`: unplaced Tribes files by the makefiles' object order between swapped neighbours (leave-one-out
  88.2% on 119 objects); `scripts/tribes_relatives.py` prints a Tribes file of the class's name (`same_name_files`: right 88 of 89
  times when it answers, answers for 41% of 213 classes; probe `same_name_gate.py`); the brief carries the line.
- Is a check running? `flock -n work/.check_state.flock true || echo busy` (the lock `tools/check_state` holds while it runs or waits).
  Not `pgrep -f tools/check_state`: the asking shell's own command line holds that text and matches.

## 80th session (2026-11-27)
- `scripts/record_run.py`: a records key written without its colon (`class_run` instead of `class_run:`) is now taken with a note
  instead of refused (three of five reports of wave 2026-11-27d had it). Gate re-run: record_run_gate.py 3 of 3.

## Tool changes of 2026-11-30 (review of the 118th session)
What went wrong on 2026-11-29 (hudChat addLine 0x524ef8) and what each change does about it; gates in the docstrings.
- **`try_func.py` verdict words.** The strict compare (no flag) decides. With `-s` / `-S` a match prints `SLOTS-ONLY` / `REGISTERS-ONLY`
  with the strict figure (exit 3: record `functional`, do not swap), never `SAME-SHAPE`; a DIFF line under a flag gives both figures
  (`DIFF 99.6% under -S (lenient); strict 94.5%`). The twin tools call it without a flag and are unchanged.
- **`table_lint.py --fix`** rewrites a table with mixed line ends as LF (read back from disk) and reports it as fixed, not bad.
  `tools/check_state` and `commit_both.py` pass `--fix`. A lint failure that is left (field count, "(this commit)") stops a `--full` or
  `--m4` run BEFORE the relink with `LINT FAIL:` lines (0.3 s); it used to be reported after the relink and cost a second whole run.
- **`commit_both.py --check`** runs `tools/check_full` in the foreground first (Bash timeout 600000), then figures, lint, the STATUS
  size rule, both commits and the backup: one command after a result, no background check to wait for.
- **`session_start.py --quick`** for a "Continue" within 6 hours of a full form: 23 lines instead of 79 (2,314 B instead of 8,716 B).
  It names what it leaves out and refuses when no full form is recorded (`work/session_start.stamp`). Both forms print
  `== full check: NOT needed / NEEDED` (the last check passed and no recon source or swaps line is newer than its log) and name
  untracked files in recon/ (an agent that outlived a `/clear`).
- **`standin_sweep.py --named`** (2026-11-30, review of the 126th session): every `extern ...; // 0xADDR` line and every `sub_ADDR(...)`
  declaration (with its class) of recon/ whose retail address the last relink's map, or the names table at confidence >= 80, holds
  under ANOTHER name or in another class: such a stand-in cannot link there and its real name is known. Ranked by the bytes of the
  not-matching functions that use it; then the addresses declared under two or more extern names. Gate (docstring): the three cases of
  the 126th session, 4 of 4 rows on the tree before the fix, none after. That day: 99 rows, 18 addresses. `make_brief.py` now prints
  the head of its "Tribes relatives" section (the lead's back-port decision without reading the brief).
- **`standin_sweep.py`** lists the non-matching functions that still call a manager by a raw object id or through a GUESS<=0.2
  stand-in, ranked by bytes, with the inline finders our headers hold. A hint list: strict `try_func.py` says whether a change helped.
- **`swap_preflight.py`** (toolchain agent): the checks on a partial file before a line goes into `tools/swaps.txt`; see its section.

## Swap preflight (`scripts/swap_preflight.py`, 2026-11-30, toolchain agent)
Run it on a (partial) file BEFORE its line goes into `tools/swaps.txt`: `python3 -I scripts/swap_preflight.py SRC TEXT_ADDR [DATA_ADDR]`
(the fields of the line; 4 s, against about 3 minutes for a `tools/check_state --full` that fails). It compiles SRC into
`work/preflight/<stem>/` and writes nothing else. First line `PREFLIGHT PASS` or `PREFLIGHT FAIL (n reasons)`, then four blocks:
- **1 strict**: every public function against the retail bytes at its address, fixup bytes masked (what the relink compares). A function
  that differs gets funcdiff's similarity and the kind of difference; `REGISTERS ONLY` means: record it as `functional`, the swap cannot
  work (a `try_func.py -S` verdict does not see this). The object's `_DATA` bytes are compared the same way.
- **2 owner**: the active swaps lines whose text, data or BSS range overlaps the object's, by ADDRESS (ranges from the last placement
  check, `work/m4/prep.log`). A part's name does not say whose code it holds: `simGuiHudIntDamage_p1.cpp` holds HudChat's onPreRender.
  The same question alone: `python3 -I scripts/swap_preflight.py --at 0xADDR[-0xEND]` (instant, no venv).
- **3 place**: `delink_retail.py --swap OBJ ... --prep-only` on the object alone (1.5 s): quirk O3 / O3b, two-piece and mid-dword `_DATA`.
  When a line without `_DATA` fails with `not a multiple of 4`, it tries the address the fixups imply (and that address plus the
  leading header literals, O3b) and prints the line the placement pass accepts.
- **4 extern**: each external by the retail address of its fixup sites. Inside ANOTHER swapped file the name must be a public of that
  file's object (else ILINK32: `Unresolved external`; the name the owner has there is printed, demangled); in library code it must be
  the name of the last relink's map (`probes/lib_extern_check.py`'s rule).

Gate (`scripts/probes/swap_preflight_gate.py`, 2.5 minutes; round 1 of 2): the four failed runs of the hudChat addLine swap of 2026-11-29
are each named (G1 placement + registers only, G2 owner IntDamage_p1 text and data, G3 unresolved `SimGui::teamIndex`, G4 `--at`);
25 swapped lines run as if new: 25 PASS, 0 false FAIL. Not checked, so a PASS is a hint and the relink the proof: the bytes of kept
communals, names OTHER swapped files use for addresses inside the new object, link order and communal ownership over the whole list
(traps 17-18), externals referenced only from communals, import thunks and library data. Ranges are as old as `prep.log`: lines newer
than it count with their start address only (the tool says how many).

## Part move (`scripts/part_move.py`, 2026-11-30, 127th session)
`python3 -I scripts/part_move.py DRAFT 0xADDR PART [--note TEXT] [--include LINE]... [--data HEX] [-n]` moves ONE exact function from a
draft into a partial file (existing, or a new one it makes) and changes the part, the draft and the part's `tools/swaps.txt` line in the
same call, only when `swap_preflight.py` passes on a test copy (`work/part_move/<stem>/code/`); on FAIL nothing is written. Why: by hand
a move cost about 8 requests, and file and swaps line were 4 minutes apart (a running check failed on it; skill `starsiege-only` 2b).
- Before it: the body edit that makes the function exact (strict `try_func.py`), and a `// 0xADDR` comment line above the function (a
  Tribes-style draft such as PlayerManager.cpp has none: add the line first).
- It writes: the block in address order into the part; `--include` lines after the part's last #include; the head's `retail 1.000
  0xA-0xB` as the placed text range (and `, NAME since DATE` when the head lists names as `0xA-0xB: name)`); in the draft ONE line
  `// 0xADDR NAME: exact since DATE (NOTE), moved to PART`; the swaps line's start address when the function now comes first, a new line
  after the family's last line below the address for a new part.
- After it: read the part's head (free text is not rewritten: it says so), then `commit_both.py --check` (the relink is the proof).
- Refused: a running check (lock), a swapped file as DRAFT, a parked PART, a block already in PART, no block at the address.
Gate and score: the docstring (`scripts/probes/part_move_gate.py`: the four hand moves of the 126th session).
`record_run.py --not-run 0xLO-0xHI NAME WHY` (same session): the `tables/not_class_runs.csv` row of a run that was no class and no file of
its own; agents write a `not_run` record instead. `standin_sweep.py --named`: column `2nd tier` and `--second` (function-exact functions
outside the relink that use a named stand-in: the rows where the name alone keeps code out).

## msvc1999 types in Ghidra (`tools/ghidra_typed`, 2026-11-30, STATUS 1a multiplier)
The June 1999 MSVC debug build's class layouts as Ghidra data types in a COPY of the retail project, and a typed decompiler export.
- `python3 -I scripts/msvc1999_ghidra_types.py` writes `ghidra/msvc1999_types.tsv`: for each of the 205 classes of
  `tables/msvc1999_class_sizes.csv` with a PDB version of exactly the retail 1.000 RTTI size, that version (offsets from the PDB,
  read with `scripts/probes/msvc1999_check.py`'s reader), plus 33 "helper" types they hold by value (Point3F, Point2I, RectI, TMat3F,
  enums ...; their size is pinned by the slot). Pointers to anything not emitted are void*; bit fields become their container
  (names joined with `|`, shown as `a_b` in Ghidra); bases are members `base_<Name>`, the MSVC vfptr `_vptr`. Skip rules (virtual base,
  vfptr before a non-polymorphic base, empty base sharing an offset): none of the 205 hit one. F rows: 1,315 functions named
  `Class::method` of those classes (72 more are static in the PDB and left alone; 249 of the 1,315 have a table confidence below 70).
- `tools/ghidra_typed [LIST]` (3 min 40 s for all 13,918 functions): on `ghidra/proj_retail_typed` (verified copy of proj_retail made
  2026-11-30; a second untouched copy `ghidra/proj_retail.bak_20261130`) runs `scripts/SSApplyTypes.java` (category `/msvc1999_june`;
  decompiler parameters committed, then parameter 0 in EAX retyped `Class *this`) and `SSExport.java` into
  `data/ghidra_export_retail_typed/` (15 MB, same format: `scripts/gfn.py data/ghidra_export_retail_typed 0xADDR`).
  `ghidra/proj_retail` and `data/ghidra_export_retail` are never touched. Run twice: idempotent (types replaced, `this` re-typed).
- Gate (`scripts/msvc1999_types_gate.py`):
  (a) (`.venv/bin/python -I scripts/msvc1999_types_gate.py a --tribes --csv
  tables/msvc1999_types_gate_a.csv`, ~20 min of bcc32 runs) own data members, PDB offset vs our toolchain's layout of our header, by
  name. Headers in recon/include reached from swapped files: 25 classes: 10 agree (144 members), 7 have no own data member (bases
  only; sizes equal), 6 do not compile alone (StreamIO, Glide::Surface, Persistent::AbstractClass/TaggedClass/UntaggedClass,
  TS::Material: need `--pre` headers), 2 disagree: **TS::ShapeInstance** (real: retail 1.000 has one more byte at 0x9c, so
  fUseAnimation/fUseDetails/fUseOverride are 0x9d-0x9f in retail and 0x9c-0x9e in June 1999; recon's ts_shapeInst.h records it, the
  PDB confirms the June form; in the typed export these three names are ONE BYTE off) and TS::ShapeInstance::ShapeObjectInstance
  (tool artifact: fObject is a reference, offsetof gives 0). Unchanged Tribes headers the swapped files include (`--tribes`): 113
  classes: 77 agree (395 members), 0 disagree, 30 no own member, 6 do not compile alone. Names only on the PDB side (6 classes, e.g.
  GridBlock::materialList, TS::Camera::fptrTransformProject*) are members our headers lack or name otherwise: no offset conflict.
  (b) 1,247 typed-`this` functions in both exports: raw `+ 0x..)` offsets 5,496 -> 1,801, `->member` accesses 1 -> 7,395; 881
  functions gained member names, 350 lost every raw offset, 2 got more raw offsets. Whole export: 72,770 -> 67,652 raw offsets.
  (c) by hand: BitStream::readSignedInt (bitNum/maxReadBitNum/error/dataPtr, as recon's bitstream.h), GWCanvas::setEnforceCanvasSize
  (GWWindow minSize/maxSize at 0x11c-0x128), GridBlock ctor 0x5d88d0 (members zeroed in declaration order, heightRange fMin/fMax),
  TS::Camera::transformProject2Inverse (fVc/fVs), VolumeRStream::~VolumeRStream (paths Vector loop, fileRStream dtor): 5 of 5 read right.
- How to read it: the typed export is a READING aid next to the untyped one, not a replacement. Member names are June 1999 MSVC
  names (guesses for retail unless a recon header agrees, gate a); a class whose retail layout differs from June's (gate a disagree
  list) shows wrong names past the first moved member. `this` of a function whose table name has confidence below 70 rests on that
  guess. Other functions see the types only through the callees' signatures.

## The diff tools refined (190th session, 2026-12-06; gates and figures: PROGRESS_LOG 190th, each docstring)
- `scripts/funcdiff.py`: a fixup is what retail's `.reloc` table says is one (and the object's own fixup records on the compiled side), not a
  value of 0x400000 or more. A large immediate (a float pushed as a dword, a colour) is compared now. `--json` prints both listings with the
  normalised text at the three levels (strict, `-s`, `-S`) for other tools. Old tool for a comparison: `git show e6ed40ab:scripts/funcdiff.py`.
  Known: a final `ret N` loses its last 00 on the compiled side when the sizes differ (§4a).
- `scripts/draft_classes.py [--functional | --list FILE | --one SRC SYMBOL 0xADDR]` -> `tables/draft_classes.csv`: one class per draft for the
  WHOLE diff (exact, slot, register swap/local, order, copies, const, structure), distances d0/d1/d2 at the three levels (not monotone; the
  table sorts by the smallest). Read it before a spelling round: `exact` rows are placed first (`swap_preflight.py`), `slot`/`register`/
  `order` rows are `functional` candidates at their stop rule, `const` is a wrong number, `structure` is real work. `--functional` re-runs
  every `tables/functional.csv` row and prints the rows that are no longer register- or slot-only (a lost draft shows as `structure`).
- `scripts/quirk_triggers.py 0xADDR [SIZE] | --diff OBJ SYMBOL 0xADDR | --range LO HI | --rules | --gate`: the BORLAND_QUIRKS rows whose pattern
  is in a retail function or in a draft's diff, each with one "try:" line. A hint, never a verdict; no hit does not mean no quirk (27 rules
  for 25 of the 141 rows). `try_func.py` prints the hits under a DIFF; `make_brief.py` writes them into the brief ("Quirks that apply").
  A new quirk row gets its rule when its pattern is mechanical: one tuple in `RULES` (listing) or a predicate in `HRULES` (hunk), then `--gate`.
- `scripts/target_sweep.py [--tier all|second|functional|swapped] [--file SRC]` -> `tables/target_sweep.csv` (only `--tier all` writes it): the
  call and data targets that the per-function compare masks, against retail's. WRONG = another address than retail's; OK-WITH-UNKNOWN = a
  name without a known address. Run `--file` on a `functional` or second-tier file before it is recorded. Its two limits are in the docstring.
- `scripts/probes/rettype_scan.py` -> `tables/rettype_conflicts.csv`: one function declared with two return types (class A1: a swapped file
  uses one of them, which is then the evidence).
- `scripts/cpp_permuter.py`: a timed-out candidate is counted and left out; the last line lists what was left out.
- An extern for a 1999 file-local (static) function in a part gets a name no other file defines (`compareNames_530f68`): the relink binds a
  shared name to the other file's public, and no pre-check sees it yet (§4a).

## The tool fixes of 2026-12-06 (191st: the inventory of the 188th-190th)
What changed for the user of each tool (the why and the gates: PROGRESS_LOG 191st; every gate is one command that ends `GATE PASSED`).
- **`funcdiff.py`**: "identical after normalisation" now means the bytes are equal too (fixups masked). Every instruction paired but other
  bytes: `same instructions, bytes differ (NOT identical): N jump(s) near here, short in retail at +0x..`; `--json` has `aligned_identical`,
  `byte_diffs`, `size_delta`, `notes`. `--batch FILE` (lines `OBJ SYMBOL 0xADDR [SIZE]`) prints one JSON object per line. A final `ret N`
  is whole. `| head` ends quietly. Gate: `SS_WORK=work/t191/funcdiff .venv/bin/python -I scripts/probes/funcdiff_next_gate.py [--quick]`.
- **`try_func.py`**: a fifth verdict, **`SAME-INSTRUCTIONS`** (exit 4): not done, treat as DIFF; the line under it names the jumps. The
  agent files and job texts say so (`twin-matcher.md`, `twin_jobs.py`, `small_jobs.py`). Scripts that test `startswith('SAME-SHAPE')`
  read it as not same, which is right.
- **`swap_preflight.py`**: new FAIL reasons `bound elsewhere` (an extern whose name the relink binds to another address: give a 1999
  file-local function a unique extern name) and the data order (a part earlier in code with data after a later part's); a part newer
  than the last relink is placed for the owner step; **`PREFLIGHT PASS (1 WARNING)`** = trap 17 may apply (a delinked neighbour's literal
  starts in the part's last dword): the warning names the `DATAEND=` to give; it is a warning because the keep rule of the delinker is
  not modelled (1 false alarm in 91 lines when it was a FAIL). Gate: `SS_PF_OUT=work/t191/preflight/gate/out python3 -I
  scripts/probes/preflight_next_gate.py a b c d` (b: 91 lines, 9 minutes).
- **`part_move.py`**: `--sig TEXT` names a function that has no `// 0xADDR` line (the tool writes the line); a failed test compile names
  the missing identifiers and `--carry NAME` (repeatable) copies that declaration from the draft into the part; a trailing `//` comment
  on the signature is accepted; the head's function list is extended on PASS. `SS_PM_TEST` moves the test-copy folder.
  Gate: `python3 -I scripts/probes/part_move_next_gate.py`.
- **`target_sweep.py`**: verdict INCONSISTENT (one name at two retail addresses, or two names at one, by our own tables), UNKNOWN split
  into calls and data, `--out`, `--swaps`, `--start`; a name defined by a swapped object is judged by where the LINKER binds it.
  Gate: `.venv/bin/python -I scripts/probes/target_sweep_gate.py`.
- **`draft_classes.py`**: `--functional --check` (the lost-draft test over `tables/functional.csv`; exit 1 on a failing row; a row whose
  reason holds `#if 0` or `check-accepted:` is accepted and printed), sub `operand-order`, `--out PATH`, cache by content hash.
  Gate: `SS_WORK=work/t191/draft_classes python3 -I scripts/probes/draft_classes_gate.py [--no-full]`.
- **`symfind.py`** (new): `python3 -I scripts/symfind.py OBJ 0xADDR [NAME] [--size N] [--src FILE.cpp]`, or `from symfind import find`:
  the public symbol of an object that is the function at a retail address; no answer on a tie. Use it instead of a name guess.
- **`swarm_cost.py`**: credits lead-placed functions (`placed by the lead`, `--placed FILE.cpp`), takes one agent transcript or a session
  folder. **`probes/unit_wave_args.py --check ARGS.json`** before a launch; the workflow `starsiege-classruns` takes `dry: true`.
- **`rule_grep.py PHRASE`**: every file that states a rule (skills, agent files, workflows, CLAUDE.md, docs): run it when a rule line
  changes. **`probes/path_independence.py`**: bcc32's output does not depend on the folder (13 of 13 files at 3 locations).
