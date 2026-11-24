# Starsiege reverse-engineering project: hand-off

Last updated 2026-11-16 (evening); items 4 and 11 of section 6 updated 2026-11-18. **Current status, figures and next steps are in `STATUS.md` and `WORK_PACKAGES.md`** (the matching track: `HANDOFF_MATCHING.md`); this file stays the reference for the naming pipeline. `README_Starsiege_Tribes_matching.md` holds the full
findings (sections 1–32). This file covers what you need to carry on: the goal and rules, how
to rebuild the working state, a cheat sheet of key facts, and what to do next.

## 0. Latest session in brief (2026-11-16)
- **Every Dynamix build in the owner's archive was extracted** (Aug 1998 → Mar 1999 demo, network protocols 0.147 → 1.000) and copied to `C:\claude\builds\` with the demo recording (`RELEASE_BUILDS.md`, README §30).
- **Recordings:** the "0.305 is incompatible" theory was wrong. The player-client section is empty in recordings and the ghost section follows; ghost header and network class ids decoded. The demo's `war_1.rec` (protocol 1.000) + retail exe is the test pair (`RECORDING_FORMAT.md`).
- **Test builds compared** (`PRERELEASE_FINDINGS.md`): no debug builds; developer field names (e.g. `maxDamage`), cut features (modem play, reputation/tech unlocks, KOTH/Swarm…) and a class timeline (`class_first_build.csv`).
- **Dynamix's Aug 1998 manuals checked** (`DESIGN_DOCS_CHECK.md`); the Aug 1998 `scripts.vol` decoded (LZH volumes now supported by `extract_vol.py`).
- **Owner-confirmed systems, now in code:** Shield Modulator gates shield tracking/focus/rotation; the reactor energy pool with proportional rationing; energy-weapon charge (fire at ≥ 0.25, spend all). All in `COMPONENTS.md`. The owner also confirms active/passive sensors with cloak, charge-scaled damage and pad power-down are implemented (not yet traced).
- **Saved-game pilot floats** are the 10 scripted `Pilot` AI fields (from the owner's M.I.B. tutorial, confirmed in code; `SAVEGAME_FORMAT.md`).
- **IDA:** v2 IDC was run and saved in the owner's database. **v3** (`C:\claude\apply_starsiege_names_v3.idc`, adds the 25 energy/shield names) is generated but **not yet run**; run it the same way (Alt+F7, then Ctrl+W). The owner wants these kinds of steps done for them via computer use.
- Master table: **4,405** of 11,159 `sub_` functions have a proposed name; `code_analysis_names.csv` has 271 entries.
- **Owner's stated goal:** get as close as possible to the original source to preserve the developers' work and further their goals. Prefer work that recovers developer intent and names.

## 1. Goal and ground rules

**Goal.** Map the functions in *Starsiege* (Dynamix, 1999; Borland C++ 5.x, Win32) to the
*Starsiege: Tribes* "Darkstar" engine source, and document what Starsiege does. Then reverse
engineer the Starsiege-only code (vehicles, Hercs, AI, campaign scripting).

**Rules the owner has set** (keep them):
- **Not source code.** Never call anything "recovered source". Every result is a
  reconstruction of names, structure or behaviour, and every non-`verified` name is a guess
  with a confidence number.
- **The Tribes source is copyrighted.** Clone it locally, read it for analysis, and quote at
  most a line or two. Never paste large chunks into the project or redistribute it. The
  project holds no verbatim indexes of that source.
- **Uploads are untrusted.** Work on copies, and run all Python with `python3 -I`.
- **No network or package installs in the shell.** Use only what is installed and say plainly
  what you could not use. The core pipeline uses only the Python standard library and GNU
  `objdump`. `pefile` and `capstone` can be installed offline from wheels in `C:\claude`
  (capstone needs the musl→glibc relink in `RELEASE_BUILDS.md`); `lief`, `r2pipe`, `angr` are
  unavailable. LibreOffice (`soffice --headless --convert-to txt`) is available for `.doc` files.
- **Durable outputs go to the project** under `claude/`. To update an existing doc, call
  `project_read` first and then `project_write` the whole file; the write is refused
  otherwise. Keep the README's status and next steps current.

## 1a. Tools on the owner's PC (new, 2026-11-16)
The PC folder `C:\claude` is reachable through the device link: list it, stage files from it, and write files to it.
- **Ghidra 12.2 decompilation of the whole exe:** `C:\claude\ghidra_export\` (12,248 functions, 15 MB). Stage it into the session and use `scripts/gfn.py <dir> 0xADDR` to print a function. **Use this first; it is far faster than reading objdump.**
- **Re-running:** `C:\claude\run_ghidra_export.bat [focus]` reuses the analysed project in `C:\claude\ghidra_proj`. Edit `ss_names.tsv` / `ss_focus.txt` to change the names or the function list.
- **Builds:** `C:\claude\builds\` holds all nine Dynamix exes (Aug 1998 … retail 1.000, demo) and `demo_war_1.rec`. Stage these instead of re-extracting. The full disc images are converted in `C:\claude\iso\` (deletable) and the original archives are in `C:\claude\other_starsiege_files\`. The owner's 1.003 install is `C:\claude\other_starsiege_files\DynamixStarsiege\`.
- **IDA Free 9.5:** database `C:\claude\other_starsiege_files\Starsiege_1004.exe.i64` (moved there by the owner; IDA's recent-files entry still points at the old `C:\claude` path, so open it with File > Open). Driving it: IDA is granted at the full tier; its file dialogs may be invisible to screenshots but take typed paths. It runs IDC scripts only (no Python). The current script is `apply_starsiege_names_v3.idc` (v2 applied; v3 not yet). Regenerate with `scripts/make_ida_idc.py` whenever the master table grows.
- **Computer use:** File Explorer and the Command Prompt can only be clicked, not typed into. To run a batch file, select it in Explorer and use the Open button. Screenshot coordinates are in the reported frame (1344×896); do not double them. Clicking an already-selected file starts a rename; click another file to leave it unchanged.
- **7-Zip** (`C:\Program Files\7-Zip\7z.exe`) is installed. `convert_isos.bat` + `bin2iso.ps1` turned every disc into `C:\claude\iso\*.iso` with a listing; `pick_files.bat` pulls single files out (`RELEASE_BUILDS.md`).
- **Binary Ninja** (free edition) is now installed. The free edition has no headless or Python API, so it can't be driven from here; Ghidra stays the batch tool.

## 2. Inputs

| Input | Where it lives | Needed for |
|---|---|---|
| `Starsiege_1004.exe` | project file (the only one) | everything. A community-patched 1.004 build, PE timestamp 2023-01-12, sha256 `59f6d94e…2e37` |
| `Starsiege_sourceAddresses.html` | `data/ida/` (copied from the old Linux PC 2026-11-18, sha256 `0cadb859…`, 15,199 `<tr>` rows) | the IDA function list: 15,193 rows, the base of all naming |
| `Starsiege_sourceAddresses.i64` | **still missing** (not on the old Linux PC; `data/ida/Starsiege_1004.exe.i64`, the later database with v3 names, is there: sha256 `ec6f3f8e…`) | comments and names from IDA; read without IDA by `read_i64.py` |
| Game volumes: `scripts.vol`, `darkstar.vol`, `editor.vol`, `guitoolbar.vol`, `shell.vol`, `ted.vol`, `gameobjects.vol`, `*.ted.vol` maps | re-upload if needed | tags, definition layouts, persistent classes, TED commands, terrain |
| Loose files: patched `.cs` scripts, `.mis` missions, `.fvh`/`.veh` vehicles, `.rec` recordings, the `human15` save | re-upload if needed | format work in README §10–16 |
| Tribes source | `git clone` github.com/AltimorTASDK/TribesRebirth, checkout `1105fd0890c19c13f816b91e51b9cf0658ffc63c` | verification and naming. Ask for the repo to be attached if the shell cannot reach GitHub |

Chat uploads do **not** carry over between sessions. Only `claude/…` docs and the exe are in
the project.

## 3. Rebuilding the working state

The scripts expect this layout (some hard-code `bin/` and `out/`), so run them from the work
root:

```
work/
  bin/Starsiege_1004.exe            copy of the project file
  bin/Starsiege_1004.codeonly.exe   made below (analysis only, never run it)
  scripts/                          every claude/scripts/*.py from the project
  out/                              all generated tables
  vol/ vol2/ maps/ mis/ …           extracted game data (see README §7–16)
```

Run these in order. Each script's docstring gives its exact usage.

```sh
python3 -I scripts/parse_function_list.py Starsiege_sourceAddresses.html out/function_list.csv
python3 -I scripts/make_codeonly_exe.py bin/Starsiege_1004.exe out/function_list.csv bin/Starsiege_1004.codeonly.exe
objdump -d -M intel --no-show-raw-insn bin/Starsiege_1004.exe          > text.asm
objdump -d -M intel --no-show-raw-insn bin/Starsiege_1004.codeonly.exe > text2.asm   # use this one
strings -n 6 bin/Starsiege_1004.exe > strings.txt
python3 -I scripts/analyze_binary.py bin/Starsiege_1004.exe text2.asm out out/function_list.csv  # functions, calls, strrefs, datarefs, vtables
python3 -I scripts/extract_rtti.py bin/Starsiege_1004.exe out                  # classes.csv, class_vtables.csv
python3 -I scripts/index_source_strings.py <tribes_src> out/src_strings.csv out/src_functions.csv
python3 -I scripts/parse_src_classes.py <tribes_src> out/src_classes.csv
python3 -I scripts/match_strings.py out
python3 -I scripts/verify_matches.py out <tribes_src> text2.asm               # verified_matches.csv
python3 -I scripts/propose_sub_names.py out                                    # sub_name_proposals.csv, layout_backtest.txt
python3 -I scripts/name_virtual_overrides.py out                               # vtable_slot_names.csv, ctor_dtor_candidates.csv
python3 -I scripts/starsiege_only_classes.py out
python3 -I scripts/extract_console_commands.py out text2.asm 5E6DB8            # console_commands.csv
python3 -I scripts/extract_ted_commands.py bin/Starsiege_1004.exe out text2.asm 67A284
python3 -I scripts/read_i64.py Starsiege_sourceAddresses.i64 idb               # names.csv, comments.csv
python3 -I scripts/decode_command_handlers.py out idb                          # command_handlers.csv
python3 -I scripts/extract_vol.py <file.vol> <dir>                             # per volume
python3 -I scripts/tag_refs.py <scripts_dir> out text2.asm                     # tags.csv, tag_refs.csv
python3 -I scripts/recover_definition_layouts.py out text2.asm <scripts_dir>   # definition_fields/layouts/ctors
python3 -I scripts/persist_tags.py out text2.asm <data_dir> [...]              # persist_classes.csv
python3 -I scripts/parse_mission.py out <*.mis …>                              # mission_objects.csv
python3 -I scripts/mission_class_table.py out                                  # mission_classes.csv (version check)
python3 -I scripts/decode_event_switch.py out 0x46d844:Vehicle 0x49ec48:Herc 0x431d48:Tank 0x43a3b0:Flyer 0x445e64:Turret 0x453b3c:StaticShape
python3 -I scripts/build_master.py out                                         # function_names_master.csv
python3 -I scripts/make_ida_idc.py out <new.idc> <previous.idc>                  # IDC for IDA Free; pass the last applied IDC so its names can be updated
# optional, needs the 1.003 exe from C:\DynamixStarsiege:
objdump -d -M intel --no-show-raw-insn bin/Starsiege_1003.exe > text1003.asm
python3 -I scripts/extract_rtti.py bin/Starsiege_1003.exe out1003
python3 -I scripts/analyze_binary.py bin/Starsiege_1003.exe text1003.asm out1003
python3 -I scripts/crossbuild_match.py out out1003 out/crossbuild_1004_1003.csv   # 8,789 pairs
python3 -I scripts/parse_ai_bnet.py extras/AI/*.ai                              # AI nets
# other builds (from C:\claude\builds): extract_rtti / analyze_binary into outpre/<build>, then crossbuild_match.py
# recordings: python3 -I scripts/ssnet.py bin/Starsiege_1000_retail.exe demo_war_1.rec
```

You can reuse these project tables as they are, without regenerating them:
`script_callbacks.csv`, `code_analysis_names.csv` and `event_types.csv`. They were built by
hand or by one-off code. `event_types.csv` is regenerable by the method described in
`AI_ORDERS.md`. For an existing project table, you can use the project copy instead of
rerunning its step.

Analysis helpers:
- `func_summary.py <addr>` lists a function's string references and calls in order.
- `decode_event_switch.py` maps each `processEvent` case to its handler by running the
  compiler's compare chains and jump tables with each event type as input.

**Check you rebuilt it correctly.** All 15,193 list starts should land on instruction
boundaries in `text2.asm`. The `build_master.py` output should match the current figures:
4,405 `sub_` functions with a proposed name, out of 11,159. `mission_class_table.py` should
report 24/24 `match` once all 31 missions are parsed.

## 4. Where things stand

| Area | State | Docs and tables |
|---|---|---|
| Exe structure, function list fit | done | README §1 |
| Name verification against Tribes | 2,574 matches scored; 108 flagged | `verified_matches.csv`, README §2 |
| Names for `sub_` functions | 4,405 of 11,159 proposed (confidence 25–90) | `function_names_master.csv`, README §3 |
| Borland RTTI | classes, vtables, ctor/dtor candidates | `rtti_classes.csv`, `ctor_dtor_candidates.csv` |
| Starsiege-only classes and console commands | 652 registrations; 610/621 handlers mapped | `starsiege_only_classes.csv`, `console_commands.csv`, `command_handlers.csv`, `STARSIEGE_ONLY_NOTES.md` |
| Data-block layouts (`.cs` datablocks) | 445 stores, 343 labelled; Herc and Flyer sizes confirmed | `definition_fields.csv`, `definition_layouts.md`, `definition_ctors.csv` |
| Tags, persistent classes, TED commands | done | `tag_refs.csv`, `persist_classes.csv`, `ted_commands.csv` |
| Mission (`.mis`) format | 2,959 objects / 31 missions (multiplayer, training, AI, both campaigns) / 24 classes, all versions match | `mission_classes.csv`, `parse_mission.py`, README §10, §14–16a |
| Vehicle configs (`.fvh`/`.veh`) | decoded (LZH + record layout); also used by saves and by `PlayerSelectVehicleEvent` (64/64 network blobs decode) | `VEHICLE_CONFIG_FORMAT.md` |
| Saved games | **fully decoded** from the writer/loader; 2 saves parse byte-exact; pilot floats = the 10 `Pilot` AI fields | `SAVEGAME_FORMAT.md`, `parse_save.py` |
| Recordings (`.rec`) | container fully decoded; **packet event sections 100% decoded** (9,858 + 1,760 packets); player-client section shown to be empty in recordings; ghost header and network class ids decoded; per-class ghost updates not yet | `RECORDING_FORMAT.md`, `parse_recording2.py`, `ssnet.py` |
| Patch script changes | 10 new weapon ids, Mayfly | `PATCH_SCRIPT_CHANGES.md` |
| Engine-to-script callbacks | 12 call sites (incl. the 6 trigger callbacks); community docs cross-checked (`COMMUNITY_DOCS_CHECK.md`) | `script_callbacks.csv` |
| AI orders and the event system | `order()` path decoded; 70 event types; 6 `processEvent` switches | `AI_ORDERS.md`, `event_types.csv`, `event_dispatch.csv`, `code_analysis_names.csv` |
| 1.003 build cross-match | 8,789 function pairs; 236/238 memstar checks agree (the 2 misses are memstar errors) | `CROSSBUILD_1003.md`, `crossbuild_1004_1003.csv`, README §18 |
| AI Bayesian nets (`.ai`) | format parsed; inference, think loop, all maneuver/retreat evidence formulas and the retreat decision (P > 0.6) decoded; 4 likely bugs noted | `AI_BAYES_NETS.md`, `ai_networks.txt`, README §19 |
| Retail / pre-release builds | all 9 Dynamix exes from Jul 1998 to the Mar 1999 demo extracted (protocols 0.147 → 1.000); 7,117 functions paired 1.004↔1.000; tools `iso_bin.py`, `iscab.py`, PC-side 7-Zip batch files | `RELEASE_BUILDS.md` |
| Components and energy | type bits, mounting, engine, boosters, electroHull/ammoPack/LTADS, **Shield Modulator gate**, **reactor energy pool**, energy-weapon charge | `COMPONENTS.md`, `DEFINITION_USAGE.md` |
| Pre-release builds and manuals | developer names, cut features, class timeline; Aug 1998 manuals checked | `PRERELEASE_FINDINGS.md`, `prerelease_only_strings.csv`, `class_first_build.csv`, `DESIGN_DOCS_CHECK.md` |
| IDA database | v1 then v2 IDC applied to `C:\claude\other_starsiege_files\Starsiege_1004.exe.i64` (backup before v2: `Starsiege_1004_before_v2.i64`). **v3 generated, not run** | `scripts/make_ida_idc.py` |

### Naming methods and confidence

| method | conf | basis |
|---|---|---|
| verified | per row | IDA list name confirmed against Tribes code |
| registration | 90 | handler address taken from a command registration |
| vtable-override | 80 | slot named from an ancestor (backtest 95.4%) |
| code-analysis | 55–80 | decoded by hand (`code_analysis_names.csv`) |
| ordered-fit / string-anchor | 65–80 | source-order layout / unique strings (backtest 99.0–99.6%) |
| vtable-sibling | 75 | sibling overrides agree (backtest 97.1%) |
| vtable-slot | 70 | class and slot known, method not |
| script-callback | 60 | fires a named script callback |
| unverified-name | 30 | list name with no Tribes match |
| file-boundary | 25 | between two source files |

## 5. Cheat sheet

**Calling convention and RTTI**
- Borland `__fastcall`: arguments in eax, edx, ecx, then the stack, pushed LEFT TO RIGHT (the 4th argument is pushed first, so the last one sits at [ebp+8]; confirmed 2026-11-24 by WeaponArray::fire 0x495354).
- vtable layout in `.data`: `[tpid*][0][0][vfunc0]…`. The type descriptor (tpid) is in
  `.text`: +0 size, +4 mask, +6 name offset, +16 base list.
- Common virtual slots: 0 read, 1 write, 2 version, 7 dtor, 8 processEvent, 9 processQuery,
  10 processArguments, 11 inspectRead, 12 inspectWrite, 13 onAdd.

**Registration and runtime helpers**
- Console command registration: `mov edx,id; mov ecx,"name"; call 0x5E6DB8`.
- Plugin dispatchers are switch tables.
- `CMDConsole::printf` 0x5E6A1C; `getIntVariable` 0x5E6C88; `evaluate` 0x5E6DF0.
- `__DynamicCast` 0x6CBA2C; `stricmp` 0x693F1C.
- `SimGame::get` 0x5A11CC; `getManager` 0x5A11B8. Manager vfunc +0x6C = find object by name.
- SimSet iterator: begin 0x5A3580, next 0x5A35C8, end 0x5A3690.

**Events and AI orders**
- Event types are `1024 + n`; the full list is in `event_types.csv`. 0x401 = SimMessageEvent;
  0x433 and up are Starsiege's own; 0x464 = IssueOrderEvent.
- Vehicle::processEvent 0x46D844; Vehicle::onIssueOrderEvent 0x4AF8C4;
  Vehicle::onSimMessageEvent 0x46DAE4.
- `parseOrder` 0x4AD848; order keyword table 0x6ECC9C (17 bit-flag ids).
- `Pilot` AI fields are registered in 0x554998.

**Vehicle state blocks** (offsets in the vehicle; `COMPONENTS.md`)
- engine +0x374, cloak +0x3AC, ECM +0x3E4, thermal +0x3FC, installed-type mask +0x714,
  mount table +0x724, **reactor/energy +0x9C8**, **shield +0xA04 (modulator at +0xA08)**,
  sensors +0xA64, armor +0xAA8, boosters +0xAD0, definition pointer +0x204.
- Energy: `ReactorState::update` 0x551974, `addConsumer` 0x551BA8. Weapons: `WeaponMount::tryFire` 0x49BF1C.
- Shield actions 0x7A148–0x7A14D → `ShieldState::onAction` 0x468E18.

**Data formats**
- LZH: classic LZHUF (N=4096, F=60, threshold 2). Used by vehicle configs, mission vehicles
  and saved games.
- Object stream: `tag[4]` or u32 class id, u32 size, u32 version, payload, padded to even
  length.
- Volumes: `PVOL` and `" VOL"`, with `vols`/`voli` tables of 17-byte index entries.

## 6. Open problems, in priority order

Each item has a concrete starting point.

1. **Run the v3 IDC in IDA** (5 minutes, via computer use: open the database with File > Open, Alt+F7, type `C:\claude\apply_starsiege_names_v3.idc`, Open, then Ctrl+W). Back up first.
2. **Recordings: per-class ghost `unpackUpdate`** (`RECORDING_FORMAT.md`). Test pair `demo_war_1.rec` + `Starsiege_1000_retail.exe` (both in `C:\claude\builds`). Start with the ghost-always mission objects (SimVolume 1, SimSky 5, SimTerrain 2), then StaticShape 256, Turret 265, Herc 257 (1.004 0x4A7608), Tank 267 (0x4386A0), Flyer 274 (0x443580). Keep an index → class map across packets; find retail addresses with `crossbuild_1004_1000.csv` (or decode against 1.004, whose readers match at this level). Do **not** revive the "0.305 is incompatible" idea.
3. **Owner-confirmed systems still to trace** (`COMPONENTS.md` "Open", `DESIGN_DOCS_CHECK.md`):
   - where shields, cloak and HUD register as reactor consumers (`ReactorState::addConsumer` 0x551BA8 callers) and react to the "fully supplied" flag;
   - where an energy weapon's spent charge scales projectile damage (after `WeaponMount::tryFire` 0x49BF1C);
   - active/passive sensors and cloak detection (sensor block +0xA64, cloak +0x3AC);
   - the power-down requirement on repair/rearm pads (power bit +0x5D4 0x40);
   - the booster factor (0x40F0A8); the second engine acceleration (definition +0x74).
4. **Official 1.004: answered without running a patch program (2026-11-18, PROGRESS_LOG C2 entry).** The Action Pack disc holds an Aug 13 1999 `Starsiege.exe` equal to the project's 1.004 exe except 46 bytes (one import name renamed in two places); it is in `data/builds/Starsiege_1004_19990813_actionpack.exe`. Open: whether it becomes a second target (owner; `STATUS.md`). The owner's 1.003 has no such counterpart; applying `s1000to1003usa.exe` would still need the owner's go-ahead.
5. **Order handlers.** Decompile the `applyOrder*` functions (0x4AFA8C–0x4B035C) and the `Vehicle::Order*` classes (vtables 0x6E9BA0, 0x6E9BB4, 0x6EA054, 0x6ECE34, 0x6ECE48). Confirm IssueOrderEvent +0x28/+0x2C/+0x30 for Attack, Guard, Formation. Name the AI order builders 0x47728C, 0x47D798, 0x47F68C. Check whether the Jan 1999 `SSTimerSet` classes drive the `aiThink` schedules (`PRERELEASE_FINDINGS.md`).
6. **Tank and Flyer movement; Herc gait states** (`DEFINITION_USAGE.md`).
7. **Build ladder matching.** Cross-match functions along the test builds (`C:\claude\builds`) to date individual functions; diff the Aug 1998 balance data (decoded `scripts.vol`) against retail.
8. **Vehicle virtuals** slots 56, 58, 59, 61, 63, 65, 68 (README §22).
9. **Bayesian nets, remaining:** x87 maths of 0x47F018 (Weapon Ready; uses `WeaponMount::getChargeFraction` 0x49BDAC), what 0x4C1690/0x4C1A68 return, routines 0x480494/0x47DA60. Read float maths in objdump, not Ghidra.
10. **Hand review and leftovers:** the 108 flagged and 107 low-confidence matches; `SimGame::init`'s 30 commands and the 11 compare-chain commands; other `processEvent` overrides; `ES…` GUI `read()` functions and `.dat` tables; saved-game pilot strings and inventory +0x1410; tail of `Vehicle::read` (0x484B58); memstar community-patch sites.
11. **Archive items: all examined or accounted for (2026-11-18, `RELEASE_BUILDS.md` inventory, PROGRESS_LOG C2 entry).** Unpacked under `data/extract/`. Still not opened, each with its reason in the inventory: the seven patch programs and `ATR 2.1 (Update).exe` (must run), the Win2k patch's overlay (format not identified), Beta Disk 2 (movies and volumes only), the vault's `SSINSTALL-ALL.exe`, `2845setup.exe` and `1.005test.exe` (unknown packer). Not analysed: `Daves_Example.rec` (Oct 1998, older format) and the campaign cut-scene recordings.

## 7. Pitfalls already hit

- **Linear sweep.** Disassembling the original exe desyncs on inline jump tables. Use
  `text2.asm` and the code-only exe. To disassemble a jump table, disassemble each case
  separately.
- **Asserts.** Assert messages are compiled out (0 of 1,920 survive), except `AssertISV`.
  Don't treat their absence as "function missing".
- **IDA list mistakes.** The list has swapped inspectRead/inspectWrite and misleading
  `Parent__` names. Name vtable slots from the root-most ancestor.
- **Mission parsing.** Objects are padded to even length. `'PERS'` means the class is named in
  the file.
- **Raw strings.** Don't `grep` raw CSVs that contain control bytes; use Python.
- **Script language.** `#` starts a line comment, like `//`. On/off order arguments count only
  `true`, `on` or `set` as true; an unknown `Speed` value becomes `low`.
- **memstar addresses.** A few memstar 1.003 values are copy-paste errors (e.g. `ptrNavAtan2Call1`
  reuses the 1.004 address). Check that a value lands on an instruction boundary before trusting it.
- **0.305 recordings.** Not a protocol barrier; see `RECORDING_FORMAT.md` correction.
- **Device link.** Single transfers near 400 MB drop the link; split into 100 MB pieces or extract on the PC with 7-Zip batch files. `device_commit_files` can fail for files over ~50 MB staged from outputs; use a batch file on the PC instead (e.g. `backup_i64.bat`).
- **IDA dialogs** may not appear in screenshots; they still accept a typed path. IDA's recent-files entry points at an old database path.
- **Project writes.** `project_write` to an existing path is refused unless you `project_read`
  it first in the same session.
