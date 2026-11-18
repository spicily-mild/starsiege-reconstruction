# Progress log (matching-build track)

Chronological record moved out of `STATUS.md` on 2026-11-17 (it keeps only the current state). Newest entries last. Each entry names the script or doc
with the details; `HANDOFF_MATCHING.md` is the curated summary.

- **Milestone:** M0 met; M1 partly (stage A+B); M2 core proven (giant-object relink). Plan: `MATCHING_BUILD_PLAN.md`.
- **Target:** retail 1.000 (`data/builds/Starsiege_1000_retail.exe`, sha256 `42569d34…`).
- **Last result (2026-11-16):** project moved from claude.ai to this repo; IDA v3 names applied on the
  Windows PC; plan updated with f3decomp methods.
- **Setup (2026-11-16):** BC5.02 (bcc32 5.2, tlink32 2.0.68) installed in `~/.wine-bc5/drive_c/BC5` (copied from the ISO's `BC5/`; CFGs repointed D:→C:); compile+link+run of a hello-world works. `tools/check_target` verifies exe hash, tribes commit and bcc32.
- **Calibration (2026-11-16):** `scripts/calibrate.py` (writes `work/cal/`). Tribes makefile flags give
  94/172 exact vs retail, best of 16 sets; M0 exit test met. Details and caveats: `docs/TOOLCHAIN.md`.
- **Near misses studied (2026-11-16):** `docs/TOOLCHAIN.md` "Near-miss study". 117/172 match counting
  intra-TU call targets; no sign of a wrong flag set. Found: ctor/dtor mislabels in `verified_matches.csv`
  (2nd address of a duplicated ctor name is likely the dtor), `m_qsort` register convention in retail.
- **Ctor/dtor names:** 18 rows of `verified_matches.csv` renamed `X::~X` (`scripts/fix_dtor_names.py`,
  `tables/ctor_dtor_renames.csv`); base now 96 exact / 119 with call targets. `function_names_master.csv` not yet synced.
- **Retail-native analysis started (2026-11-16):** `work/out1000/` (analyze_binary + extract_rtti on the retail
  exe: 13,376 functions, 926 classes with vtables). `scripts/carry_names_retail.py` -> `tables/function_names_retail.csv`
  (4,329 carried names). Calibration with retail extents: base 135/199 exact (157 with call targets).
- **Retail passes done (2026-11-16):** `sh scripts/run_retail_passes.sh` runs the full naming pipeline on the retail exe
  (`work/out1000/`). 1.004 is a superset of retail: `SimGui::Control` gained 2 virtuals (145 subclasses shift), 22 classes grew,
  31 classes are 1.004-only (`tables/class_diff_retail_1004.csv`). Details: `docs/TOOLCHAIN.md`.
- **Split map stages A+B (2026-11-16):** `tables/split_map.csv` (1,675 ranges), `tables/link_order.txt`, `docs/SPLIT_MAP.md`
  (`split_text.py`, `split_gaps.py`, `split_gaps.py --eval`). `.text` 100% covered, no overlap; unknown 9.6%. Evidence tiers:
  anchored 21.9%, class-run 38.8%, class-merged 27.9%, libs 1.9%. Class-based ranges scored on anchored files: 94% pure,
  86% of file switches on a cut, 13% of files split (1.35 segments/file). They are class groupings, not file boundaries.
  Exit test (every range labelled with a TU or library) NOT met in the strict sense.
- **Data split stage A (2026-11-16):** `scripts/split_data.py` -> `tables/split_map_data.csv`: 416 per-file data cores = 61.2% of the
  initialised `.data` (zones 36.3%); layout model checked against compiled objects (7 of 8 within 30%). BSS, `.rdata`, vtables, RTL data open.
- **Harness M3 first version (2026-11-16):** `tools/ssdiff diff|status`, `tables/match_status.csv` (13,376 functions), `docs/HARNESS.md`.
  Headline now: 188 of 2,774,280 reconstructable bytes matching (0.007%, baseline Tribes `stringTable.cpp`); no recon code yet.
  Master table dtor names synced (`fix_dtor_names.py --sync-master`).
- **Linker identified (2026-11-16):** it is **ILINK32** (`tools/ilink32`), not TLINK32; the retail section names, `.idata` flags
  and TLS directory size match only ILINK32 (`TOOLCHAIN.md`). Timestamp is the only non-deterministic byte. `docs/DELINK.md` has
  the measured facts (310 imports/11 DLLs, 8 exports, 73,822 relocs) and the staged plan; no delinker yet.
- **Delink stage 1 passed (2026-11-16):** `scripts/omf.py` (OMF reader/writer, re-encodes bcc32's records byte for byte) and
  `scripts/omf_smoketest.py` (hand-written objects, incl. a 128 KB segment in the 32-bit forms, link with ILINK32 and check the PE:
  13 checks pass). Startup `_INIT_`/`_EXIT_` tables sit at the start of `.data` (`DELINK.md`).
- **TASM32 5.2 installed (2026-11-16, from the owner's MSI):** `tools/tasm32`; 38 Tribes `.asm` files assemble; **26 segments (52,552 B) are
  byte-identical to retail**, incl. whole modules `m_matf`, `rn_persp` (code+data), `p_rastdc`, `b_blit`, `ts_fast`. 22 code ranges
  (34,665 B = 1.25% of `.text`) are now `exact` rows in `split_map.csv`; `match_status.csv` marks 50 more functions matching (54 total,
  13,992 B by function; 34,665 B by whole module). First real byte matches of the project. `docs/TOOLCHAIN.md` "Assembler".
- **Delink stage 2 PASSED (2026-11-16):** `scripts/delink.py` delinks one TU (code, data, BSS, startup entry) out of a linked exe; relinked with the other
  object and the libs it equals the original except 77 bytes ILINK32 leaves uninitialised (mask = 130 bytes, 0.22%; control-verified).
  `.venv/bin/python scripts/delink_test/run_stage2.py`. Findings (`DELINK.md`): type descriptors live in `.text` after the TU's code, `.reloc`
  order = fixup order, export dir stores the output name, import-table junk bytes. ILINK32 needs a response file.
- **M2 core PROVEN (2026-11-17): retail relinks from a delinked game object + the original libraries.** `.venv/bin/python scripts/delink_retail.py`
  builds one 3.56 MB object (game code/data/BSS, synthesised startup segments, game publics incl. its own `_malloc` family, communals), links it with
  `c0w32.obj` + `import32.lib cw32mt.lib` + a rebuilt `.res` as `xrBStarsiege.exe`: same size as retail, 0 bytes different outside the documented uninitialised set
  (540 bytes, 0.016%) and `.reloc` (identical 73,434 entries, different order = object processing order). Details and the 8 problems solved: `docs/DELINK.md` stage 3.
  New: `scripts/libsyms.py` (library module placement, symbols, communals), `scripts/rsrc_to_res.py`, `scripts/delink_retail.py`.
- **Next step:** stage 4: split the giant object into per-TU objects (the `.reloc` order gives the objects' processing order = file boundaries) so TUs can be swapped; the
  strict "runs" check needs a retail install (ask the owner). Also: ssdiff on assembly/Tribes TUs against the split; compile coverage; finish data split; 846 unpaired names.
- **Older open problems** (analysis, not matching): `HANDOFF.md` §6.


## 2026-11-17: STATUS.md as it stood at the end of the session (M2 run, M4 met, M5 started), moved here verbatim


- **Milestones** (plan: `MATCHING_BUILD_PLAN.md` §7): M0 toolchain **met**. M1 split map **partly**: 100% of `.text` covered, only 23.8% evidence-backed file ranges (`SPLIT_MAP.md`).
  M2 shim rebuild **core proven** (2026-11-17): the retail exe relinks from ONE delinked game object + the original BC5 libraries, same size, 0 bytes different outside
  540 documented uninitialised bytes and the order of `.reloc` entries (`DELINK.md` stage 3). M3 harness **first version** (`tools/ssdiff`, `HARNESS.md`). M4 **met** (see below). M5+ not started.
- **Target:** retail 1.000 (`data/builds/Starsiege_1000_retail.exe`, sha256 `42569d34…`). **Toolchain:** BC5.02 `bcc32` with the Tribes makefile flags, **TASM32 5.2**, linker **ILINK32** (not TLINK32),
  all under Wine in `~/.wine-bc5` (`docs/TOOLCHAIN.md`). **Verify the state:** `tools/check_state --full` (about 1 minute).
- **Headline numbers:** 135 of 199 sampled Tribes functions compile to identical bytes (157 with call targets forgiven); 26 assembly segments (52,552 B) identical, 22 code ranges = 1.25% of `.text`
  are exact file ranges; 54 functions / 13,992 B counted `matching` in `tables/match_status.csv` (no reconstruction code exists yet; these are original Tribes sources).
- **Review handoff for a second model: `docs/HANDOFF_REVIEW.md` (claims, caveats, how to reproduce).** **Next step (revised 2026-11-17): M4 first** (3-object cut around `m_matf`, swap in the TASM object), see `HANDOFF_MATCHING.md` §6; the per-file split follows as files match. Stage 4 history:
  **Step 1 result (2026-11-17, `scripts/reloc_runs.py`, `tables/reloc_cuts.csv`):** the simple rule "objects are processed in address order, so a cut is allowed only if no later-processed entry on a page lies below an earlier one" is FALSE: only 706 of 1,712 split_map cuts pass, including 73 of 155 anchored ones. Within a page the `.reloc` order is neither ascending nor reverse (retail page 0x401000: runs start at 0xe10, 0xa91, 0x8b0, 0x2d5, ...). So the processing order is not the address order. Control experiment (`work/reloc_ctl/`, 5 objects of different sizes linked 1-2-3-4-5 and 3-1-5-2-4, sources `o1..o5.cpp`): `.reloc` is NOT object-sequential either. Per page it comes out as several ascending runs, objects split into 2+ blocks, RTL entries first and c0w32 in the middle; the order differs between the two link orders only in the user objects. Conclusion: `.reloc` order is a weak, unexplained oracle; do not build stage 4 on it until its rule is understood (open question: does ILINK32 emit fixups per 'segment chunk' rather than per object?). **Startup anchors (`scripts/startup_anchors.py`, `tables/startup_anchors.csv`, 289 rows):** the 159 INIT + 130 EXIT game records are address-increasing in code AND their first BSS reference is monotone (0 inversions in 91 INIT and 79 EXIT entries), so link order = address order for code, data and BSS. Each record gives a code point (the file's static init/dtor stub, in 96 / 82 split-map units) and the BSS/data address of the static it touches: these seed the per-file BSS partition. They do not by themselves give file boundaries (one file can hold several records). **Two-object trial (`delink_retail.py --cut N`, `startup_refs.py`):** the giant object split in two (code cut at INIT record N's stub, data/BSS cuts at the lowest address it touches, own `_INIT_`/`_EXIT_` per object, `anc_<addr>` anchor publics every 0x2000 for cross-object references) relinks with ILINK32: 0 messages, 0 unresolved, same size, same 73,434 relocations, 0 bytes different outside the mask and `.reloc` for cut 20 and cut 80 (cut 80 shows 1 byte at 0x6b376b, the leaked byte after the thunk block: add it to the mask if it recurs). So the per-file mechanics work for arbitrary aligned cuts; byte identity cannot validate a cut. `.reloc` byte agreement with retail (position-wise): giant 22.13%, cut 80 20.98%, cut 20 20.20%: arbitrary cuts do not improve it (weak signal). Next: per-file cuts at many boundaries at once (N objects from split-map tiers), then M4 swap. Alternatives for boundaries: startup-table (INIT/EXIT) order is per object in link order; first-reference order of BSS/data; anchored Tribes file ranges; per-file delink + relink checks.
  Then M4: swap one exact assembly module (`m_matf.asm`) in and stay byte-identical. Full plan and traps: **`docs/HANDOFF_MATCHING.md`**.
- **M4 met (2026-11-17):** `delink_retail.py --swap work/m4/m_matf.obj 64d6b0 64dbe5` relinks retail from 3 objects (delinked / TASM-assembled `m_matf` / delinked): same size, 0 bytes outside the mask and `.reloc` order, 0 unresolved (in `tools/check_state --full`). Finding: the Tribes `m_matf.asm` has an unused `FLOAT_2PI DD` in `_DATA` that retail 1.000 lacks (its only 2pi dword is `types.asm`'s at 0x6e9958); the reconstruction `recon/ml/m_matf.asm` (private repo, first file) drops it. TASM `/zi` debug segments are harmless (no debug section in the exe). Next: one all-`EXACT` C++ TU the same way, then compile coverage (plan §9).
- **First C++ swap (2026-11-17):** the Tribes `Sim/code/WinTools.cpp`, unchanged (copy in `recon/sim/`), compiled by `scripts/recon_build.py` (calibrated flags), replaces retail code [0x5797b4, 0x579cdc) AND data [0x6ebc84, 0x6ebee4): `delink_retail.py --swap work/m4/WinTools.obj _TEXT=5797b4 _DATA=6ebc84` relinks identical outside the mask and `.reloc` order. Its 14 externals are read from retail at its fixup sites (`scripts/obj_externs.py`); game ones (`@avar$qpxce` 0x55b368) become real-name publics. Mask grew to 541 B: the last import thunk's 2nd spare byte (0x6b376b) also leaks. Whole-file finder: of the 12 compiling Tribes TUs, code+data appear whole in retail for DNet, WinTools, console, eval, g_pal, loopnet (consoleInternal, resManager, streamio, stringTable, tagDictionary, filwstrm: code or data differs). Swap limits: no _BSS/_INIT_/_EXIT_ or communals yet.
- **More C++ swaps (2026-11-17):** `g_pal.cpp` (Dgfx; keeps one inline function `BitVector::set` after its code) and `loopnet.cpp` (DNet; vtables, type descriptors and inline functions after its code/data) also swap in identically, unchanged from Tribes. Borland mechanics learned (in `obj_externs.py`/`delink_retail.py --swap`): inline functions, template members, vtables and type descriptors are COMDEF (0xB0) *virtual segments*, segment index 0x4000+n and also an external index; the first object that defines one keeps it, placed right after its `_TEXT` (code) or `_DATA` (vtables, `$xt` descriptors); later definers' copies are dropped, so the delinked neighbours must define those names as publics. OMF fixups add the stored bytes (a vptr is vtable+4).
- **BSS and startup entries (2026-11-17):** `eval.cpp` (2 KB BSS), `DNet.cpp` (INIT/EXIT records) and `console.cpp` (BSS + INIT/EXIT + 1 KB of communals) swap in identically too, unchanged from Tribes. Now 7 files: `m_matf.asm` + 6 C++ files listed in `tools/swaps.txt` (one loop in `tools/check_state --full`). How: `_BSS` base = where the object's own `_BSS` fixups point in retail; startup records come from the object (the delinked parts drop the ones in its range); a communal of the object found AFTER its code/data was kept by it (an earlier definer would have placed it before), no gap limit; communals it keeps but never calls itself (e.g. `Vector<AliasDictionary::Entry>::~Vector`, called by a later file) are found by bytes, only where they continue or fill the object's own chain and only if the object does not reference them (identical template bodies elsewhere).
- **Compile coverage (2026-11-17): 65 of the 72 most-populated Tribes TUs compile** (was 12). Causes found: the `-Dpowf(a,b)=...` shim had no effect (bcc32 ignores function-like `-D`; 57 TUs failed on `powf`): replaced by `tools/shim_inc/math.h` first on the include path; the generated `*.strings.h` headers (Dynamix `tag2bin`, absent) are regenerated from `*.strings.cs` by `scripts/gen_strings_h.py` into `work/gen_inc/` (checked: identical defines to the one shipped header). Remaining 7: DirectInput 8 / later Win32 symbols, a missing `gD3DSfc.h`, a missing file (post-1999 code). `scripts/compile_coverage.py` -> `tables/compile_coverage.csv`; `scripts/find_whole.py work/cov/cov` lists objects whose code and data appear whole in retail: 21 (6 already swapped).
- **25 files swap in (2026-11-17)**, all in `tools/swaps.txt` (24 C++ unchanged from Tribes + `m_matf.asm`), each identical outside the mask and `.reloc` order. `find_whole.py` found 21 whole candidates among the 65 compiling TUs (all 21 pass, `simGuiBase` once its kept vtable `SimGui::Responder` was given as its `_DATA` anchor); 3 more with unique code and ambiguous small data pass with `_DATA` placed from the object's own fixups (`g_bitmap`, `simShapeGroupRep`, `netEventManager`). **Integration passes:** `delink_retail.py --swaps FILE` relinks with ALL 25 objects swapped in at once (26 delinked chunks between them): 0 unresolved, identical outside the mask and `.reloc` order. **Coverage: 104,096 B = 3.75% of game code, 9,168 B = 2.19% of game data now come from compiled/assembled source.** `check_state --full` now does this one relink (`--each` adds the per-file runs). the other ~40 compiling TUs differ from retail (code or data) and need back-porting to the 1999 version.
- **Work queue (2026-11-17): `scripts/tu_report.py`** ranks the 65 compiling Tribes files by bytes still to fix and shows the first difference per function (`--file NAME`); validated on the 24 swapped files (all 100%). Overall 1,713 of 1,979 functions exact (70.9% of compiled bytes). Closest next: `filwstrm`, `gwDeviceManager` (code exact, data differs), `simGuiTextWrap` 35 B, `tagDictionary` 52 B, `streamio` 72 B, `stringTable` 95 B (`docs/HARNESS.md`).
- **First back-ported files (2026-11-17):** `filwstrm`, `gwDeviceManager`, `tagDictionary`, `stringTable` now swap in (29 files, all at once; 108,290 B = 3.90% of game code, 9,532 B = 2.28% of game data from source). Findings: (1) Dynamix compiled every library from its own folder as `code\\<file>.cpp`: `__FILE__` (asserts) lands in `_DATA` and retail's 6 such strings are all `code\\<file>.cpp`; `calibrate.compile_at` now does the same and `recon/` mirrors it (`recon/<library>/code/<file>`). (2) `gwDeviceManager`: the `gfxDll` pointer and `"rbdgfx.dll"` are absent from retail; the reconstruction puts them under `#ifdef GFX_DLL` (where their only use is). (3) `m_qsort` was not `__cdecl` in 1999: `recon/include/m_qsort.h` (new: private 1999-version headers, searched before the Tribes ones) -> `tagDictionary` exact. (4) `~DataChunker` and `~StringTable` had no heap check in 1999 (5 bytes each) -> `stringTable` exact; the old note 'StringTable::resize 149 B in retail' is wrong, resize matches. (5) ILINK32 TRAP: it misorders objects once the object file names add up past some limit (28 swaps named `swap_<name>.obj`); delink_retail now uses `g00.obj`/`s00.obj`. Parked: `simGuiTextWrap` (member offset 0x25c vs 0x26c: a 1999 class layout, needs headers), `streamio` (retail has other code where `writeString(const char*,int)` is).
- **Retail install files (2026-11-17):** `data/install1000/` = all 753 files of disc 1 `SETUP/DATA1.CAB` (unshield 1.5.1 unpacked from its .deb into `data/tools_deb/root`, no root needed); `Buddy_CD_Files/Starsiege.exe` has the target sha256. 
- **Plan revised (2026-11-17):** `MATCHING_BUILD_PLAN.md` §9 (order: M4, run the exe, compile coverage + headers, scaling tools, split follows matches, weekly bytes metric) and §9a (value tiers V1-V4).
- **Run test (2026-11-17, owner's go-ahead):** relinked `xrBStarsiege.exe` (in `data/install1000/Buddy_CD_Files/`) starts under Wine 9.0 (32-bit prefix `~/.wine-ss`) and reaches the main menu with the intro movie, like retail `Starsiege.exe`; Wine logs identical (7 fixme lines). Depth: main menu only. Trap: the game sets the X display to 640x480 and a killed run leaves it there: use `wine explorer /desktop=ss,640x480 <exe>` or `xrandr --output HDMI-A-1 --mode 1920x1200`. Disk nearly full (~1.3 GB); `data/cd1/` deleted (image still in the zip in `~/claude/`).
- **Pending owner questions:** whether to commit/push (nothing is pushed; `recon/` and `tribes/` must stay private).
- **History:** `docs/PROGRESS_LOG.md`. **Older analysis problems** (names, formats, not matching): `HANDOFF.md` §6.
- **More back-ports and the first 1999 class layouts (2026-11-17, second session).** Swapped in: `simShape`, `simPreLoadManager`, `simTrigger`,
  `simVolume`, `resManager` (34 files), then `ts_shape`, `netGhostManager`, `consoleInternal`. New tools: `tu_report.py --disp/--disp-all`
  (table of member offsets/immediates that differ, compiled -> retail), `scripts/objdis.py` (disassemble one function of an OMF object),
  `scripts/sizeof_probe.py` (sizeof/member offsets as compiled now vs retail RTTI). 1999 differences (each from retail 1.000 bytes; the
  reconstruction's headers are in private `recon/include/`, names of new members are guesses):
  - `fxRenderImage` had one more float between `camDist` and `transform` (+0x3c; RTTI 144 B, Tribes 140): the inline ctor sets it to 1.0
    first, `render` (0x5a5fb0) calls `shape->setAlphaAlways(true, it)` when it is not 1.0. Gives `SimExplosion` its retail 700 B.
  - `TS::Material` had two renderer pointers (+4 setup routine, +8 per-face routine; `resolveRender` 0x60b0ec stores a pair per type;
    RTTI 76 B, Tribes 72 with one `fnRender`).
  - `StreamIO::writeString` and `BitStream::writeString` took the string only: retail clamps to 255 inside (0x5623f8; BitStream 0x55bed4
    calls the Huffman writer with two arguments). Tribes added `maxLen`. Tribes `streamio.cpp` no longer compiles against this header
    (expected until it is back-ported).
  - `Persistent::convertClassName` was not `__cdecl` (all 294 retail calls of 0x5649a4 pass eax/edx), like `m_qsort`.
  - `ResourceManager::purge(bool)` made one pass over the timeout list (retail 0x561440); Tribes repeats until nothing is freed.
  - `SimVolume::onAdd` error text was "Could not load Volume: %s"; Tribes reworded it with a download hint.
  - `Dictionary::~Dictionary` (console) tested `hashTable`, deleted it and cleared it (0x5d5808); Tribes deletes only.
  - `SimGui::Canvas` (RTTI 832 B, Tribes 812): `oldUpdateRects` had 3 entries (ctor 0x5b2f2c builds RectI[3]); one more `Control*` after
    `leftMouseLast` holding the control of the last left mouse-down (a double click needed the same control, 0x5b3d79); one more bool
    after `willCaptureAllInputs` that makes `onSimInputEvent` ignore input (0x5b392f). This is the 16-byte shift seen by `simGuiTextWrap`.
  - `SimGui::Control` (51 virtual slots, 1.004 53): two scroll virtuals returning `hLineScroll`/`vLineScroll` (0x5baf30/38), no page
    variants; both amounts 10 in the ctor (Tribes 5); `setCanvas` (0x5ba864) called `root->invalidateControl(this)` when the canvas went
    away. Explains the 8-byte vtable shift in `simGuiSimpleText` and other SimGui controls.
  - `UDPTransport` had no static `STgetStringFromAddress`/`STgetAddressFromString` helpers (bodies in the virtuals, 0x669504/0x6695f0)
    and accepted `IP:` addresses only (no `IPX:`/`LOOPBACK:` test, length checked with the prefix on).
  - `SimPath::onAdd` failed for an empty path (0x5a7fcc; Tribes: "allow for an empty path"); `onSimEditEvent` did not forward the
    edit event to the markers (0x5a85e0).
  - `Net::PacketStream::handlePacket` did not `return` after reporting a connection error (0x66e270); `disconnect` did not clear
    `connection->userData` (0x66e8f4).
  - `GridBlock` had no cover bitmap (RTTI 268 B, 1.004 272; `materialList` at +0xe8): `m_pCoverBitmap`, `buildCoverBitmap`,
    `getCoverBitmap` came later (recon header keeps them under `GRD_COVER_BITMAP`).
  - `GWCanvas::surfaceChanged` was out of line with a body (0x569954, re-applies the canvas size), not an empty inline; `SimCanvas`
    created its window with `WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN` only (0x02cf0000; Tribes adds `WS_POPUP | WS_CLIPSIBLINGS`).
  - `TS::Material::write` wrote all 64 bytes of `Params`; the default-props getters index with `fType & 0xff`; `MaterialList::version()`
    returned 4 (Tribes returns 3 on purpose for the old show tool). Open: 1999 `resolveRender` pairs and `prepareRender` (caches three
    surface values in new statics 0x75db04..0x75db0d).
  - **`TS::Camera`** (solved in the fourth session, see below) (RTTI 444 B, Tribes 400): `fTCW` +0x70 as Tribes; +0xa4 a plain object-to-world `TMat3F`; `fTOC` is a
    stack at +0x10c (Tribes 0xcc) pushed through a small object with a vtable at +0x11c; a flag byte at +0x132 is cleared by
    `pushTransform` and the derived matrices are recomputed lazily (`getTOW()` = `fTOC.last() * fTCW`, seen inline in
    `ITRInstance::startRender` 0x5f6528 and `fxRenderImage::render`); `fVisibility` and everything after +44. Blocks `itrinstance`,
    `ts_PointArray`, `ts_camera` and likely most TS rendering files.
  - **Parked, `simGuiTextWrap`:** code exact, but retail has no `_DATA` for it: the `".sae"` literal (an unreferenced default argument in
    `simAction.h`, reached via `simCanvas.h`) starts most SimGui files' data in retail, yet TextWrap, Slider and ComboBox have none
    (one copy between ScrollCtrl's and TestCheck's data, at 0x6f98f0, owned by TextList). Untested idea: those files were built with a
    precompiled header. Its vtable is at 0x6f9a68 (give that as `_DATA` once the literal is gone).
  - Tooling: `check_state` matched "124130 of them outside .reloc" as a pass (fixed: `, 0 of them`); `delink_retail.py` picked the wrong
    one of two byte-identical communals for MissionSelect (fixed: nearest in the object's communal order).
- **End of second session (2026-11-17):** 46 files swap in at once (`check_state --full` passes; `swap_coverage.py`: 218,790 B = 7.89%
  of game code, 16,492 B = 3.94% of game data from source; session start 29 files / 3.90%). Last batch: `simCanvas`, `grdBlock`, `grdFile`
  with `recon/include/gwCanvas.h` and `grdBlock.h`.
- **Third session (2026-11-17):** back-port tooling (`port_file.py`, `funcdiff.py`, `check_state --m4`, backport skill, edit-guard hook). **`.reloc` order solved in practice (2026-11-17, `scripts/reloc_pages.py`, `scripts/reloc_sim.py`):** every page that lies fully inside swapped-in recon files has retail's order exactly (17 of 17); fully delinked pages mostly do not (77 of 669). ILINK32 is deterministic and rebuilds retail's order from the real compiler objects, so the order difference is a property of the delinked stand-ins and shrinks as files swap in (the integration relink already differs in 4,870 fewer `.reloc` bytes than the plain relink: 115,143 vs 120,013). Partial model of the rule, from the delinked objects (holds exactly on 397 of 656 fully known pages): within a page, entries are grouped by fixup target (external symbols first, then segment targets in ascending SEGDEF index), input order inside a group; the order of the external groups and the extra splits of a group (e.g. page 0x403000: segment 1 in two blocks, no OMF field differs, split points not evenly spaced) are not explained. Consequences: no `.reloc` rewrite is needed for files from source; the delinked remainder can get a documented post-link `.reloc` rewrite (the entry set is identical); and a fully covered page whose order differs flags a recon file whose fixup targets differ from the 1999 object.
- **ts_material swapped in (2026-11-17, third session; 47 files).** 1999 differences, each from retail 1.000:
  - `MaterialList::version` returns 4 (0x60b6e4). Tribes has `//   return 4;` commented out and returns 3 "to be old version so old show
    tool can work with newly exported shapes", so the downgrade happened after Starsiege. `Material::write` (0x60b394) writes all 0x40 bytes
    of `Params` (version 4, with `fUseDefaultProps`); Tribes writes 0x3c.
  - `getElasticity`/`getFriction` index the default-props table with `fParams.fType & 0xff` (`and edx,0xff`; a `UInt8` cast compiles differently).
  - `resolveRender` (0x60b0ec) sets two routines per material type: +4 (first block 0x60bd38-0x60d25c) and +8 (second block 0x60d364-0x60e19c),
    same case order as Tribes; Tribes merged each pair into one `matrenderXYZ`. Second-set names `matrenderXYZFace` are guesses (0.2).
  - `prepareRender` (0x60b23c) also saves the surface's haze state (function table +0xc4 `fnGetHazeSource`, +0xc8 `fnGetConstantHaze`),
    a flag `!(getCaps() & GFX_DEVCAP_SUPPORTS_CONST_ALPHA)` (vtable +0x30; tests the mask, not Tribes' `testCap`) and clears a
    haze-changed flag, into 4 new statics in BSS after `origin` (0x75db04-0x75db0d). A new public function at 0x60b2e8 (called from
    TS::CelAnimMesh at 0x6064c3) restores haze source and, for `GFX_HAZE_CONSTANT` (16), the constant haze, when the flag is set; the flag is
    set at 0x60d11a (translucent renderer, second set). Tribes saves/restores haze locally inside `matrenderNTU`. Inferred: in 1999 the
    haze save/restore was hoisted out of the per-face renderer into the per-mesh prepare/finish pair. Names (`hazeSource`, `constantHaze`,
    `noConstAlpha`, `hazeChanged`, `finishRender`) are guesses (0.2-0.3).
- **simTreeView swapped in (48 files).** Retail 1.000 names objects with `typeid(*obj).name()` (RTL 0x6a91a0 typeid lookup + 0x6a918f
  `type_info::name`) in all four places where Tribes calls `obj->getClassName()`; the re-entry guard in `handleGetBitmapIndex(HTREEITEM)` is a
  dword (`static BOOL`, 0x6eb190), Tribes `static bool`. Inferred: `getClassName()` (or its use here) came after Starsiege.
- **gwCanvas swapped in (49 files).** `surfaceChanged` out of line (0x569954): if the device is not fullscreen, `GWWindow::setClientSize(sizeLocked ?
  sizeLockDim : getClientSize())`; `free` frees the devices without `disable()`; `paint` does not test `current`; no `onWindowPosChanged`
  override (removed from `recon/include/gwCanvas.h`; Tribes' is a pass-through); `onSysCommand` `SC_MAXIMIZE` breaks to `Parent::onSysCommand`
  where Tribes returns; `create(...)` does not set `ignoreSizeMessages` (the member exists: layout 0x150 = RTTI).

- **ircClient swapped in (50 files; 22.9 KB).** One 1999 difference: `onSimFrameEndNotifyEvent`, state `IDIRC_CONNECTING_DONE` (retail 0x6653fd),
  has no auto-join (no `Console->getVariable("IRC::room")` / `send("/join %s")`), so its two strings are absent from `_DATA` too; Tribes added it later.
- **simBase (exact, 107/107).** 1999 differences, all from retail 1.000:
  - Deferred deletion: `SimManager::deleteObject` (0x580ad0) queues the object with `deleteList.pushBack(obj)` (the line Tribes keeps
    commented out) instead of `unregisterObject` + `delete`; `SimSet::onAdd` (0x57fe04) has no local deletion list and deletes failed
    objects inside the loop (safe because the delete is queued).
  - `SimEventQueue::setCurrentTime` (0x57edb8; callers: the SimManager ctor and Starsiege's `ESBasePlugin::consoleCallback`) moves every
    queued event to the new time base (`time - currentTime + ctime`) under the queue lock. No `SimEventQueue::subtractTime` and no
    `SimManager::resetTime` (findObject 0x580b94 is followed by advanceToTime 0x580ba4). Tribes split the rebase into subtractTime/resetTime.
  - The SimManager ctor starts at `SimGame::get()->getTime()` (frameStart, double at +0x1c0), not 0.
  - `unregisterObject` (0x5809e3) calls `onDeleteNotify` before `clearNotifyList.remove`; Tribes the other way round.
  - `addObject` and `SimSet::onAdd` name classes with `typeid(...).name()` (as in simTreeView).
- **gOGLDev (exact, 22/22).** 1999 OpenGL device, from retail 1.000:
  - `refreshResList` accepts modes up to 800x600 (0x645ce2/0x645d01); Tribes up to 1600x1200.
  - `enumerateModes` (0x645bfb) refuses the software renderer with `stricmp(g_pRendererName, "GDI Generic") == 0`, the check Tribes keeps
    commented out (without its MGAICD.DLL exception); there is no `g_oglDisabled` global.
  - `initRendererName` (0x64604c) does not append the desktop depth (" @%d Bits").
  - `setResolution(Point2I&)` (0x645df0) does not carry the old surface's gamma over.
  - The ctor (0x645ab0) has an empty body (no copy of `sm_resVector`). It is missing from `work/out1000/functions.csv`: it starts inside
    the constant pool of the routine before it (0x645988, a Gaussian random function from another file), so its first bytes decode as data.
- **ts_CelAnimMesh (not done; needs the 1999 TS::Camera).** 21 of 25 functions already exact (all collision code, read/write, ctor/dtor).
  Open: `render` = 0x605ea8 (1,616 B vs Tribes 1,140; calls `Material::finishRender` at 0x6064c3, reads `noConstAlpha` at 0x606467),
  `faceVisibility` (not yet located; **correction:** 0x605ddc, 0x605d44 and 0x605d78 are `OrthographicCamera::getViewconeBox`,
  `projectionDistance` and `transformProjectRadius`, vtable 0x6f9274, part of ts_camera, see the fourth session), and `setCommonScale` (0x608c4c,
  33 B vs 37: same dynamic_cast, no ebx save).

- **End of third session (2026-11-17):** 52 files swap in at once (`check_state --full` passes; `swap_coverage.py`: 269,188 B = 9.70% of game
  code, 22,684 B = 5.42% of game data; session start 46 files / 7.89%).

- **Fourth session (2026-11-17): the 1999 `TS::Camera`; `ts_camera` swaps in** (24/24 functions exact, `_TEXT` whole at 0x6044d4; no own
  `_DATA`: the vtables 0x6d8ae8 (Perspective) and 0x6f9274 (Orthographic) are emitted by the files that construct cameras).
  Evidence (retail 1.000 addresses; layout header `recon/include/ts_camera.h`):
  - Retail RTTI (`work/out1000/classes.csv`): Camera 444 B, `TransformStack` 20 B (vptr after its `Vector<TMat3F>`); there is no
    `TS::PointStack`. 0..0xa4 as Tribes (vptr, type, fTCS, fTWC, fTCW); then a plain `TMat3F` at +0xa4 (object-to-world), a plain `TMat3F`
    at +0xd8 (object-to-screen), the TOC `TransformStack` at +0x10c, `fVisibility` +0x120, `fLocked` +0x130, `fWVPChanged` +0x131, a new
    flag byte +0x132; everything after is Tribes +44 (function pointers at +0x1b4/+0x1b8).
  - `lock` (0x6044d4) pushes only `fTWC` on the TOC stack and clears +0x132; `unlock` (0x604630) pops it. Inline `pushTransform` /
    `popTransform` push/pop the TOC stack and clear +0x132 (e.g. 0x439107 / 0x439129). No TOW/TOS stacks and no camera-centre stack.
  - `getTOW()` recomputes `fTOC.last() * fTCW` into +0xa4 on every call (ITRInstance::startRender 0x5f6528); `getTOS()` recomputes
    `fTOC.last() * fTCS` into +0xd8 only while +0x132 is clear, then sets it (Camera::transformProject 0x6054fc). So 1999 Darkstar
    kept one transform stack and derived the others lazily; Tribes later replaced that with three parallel stacks plus `fCC`.
  - Inferred names: `fTOW`, `fTOS` reused from Tribes; `fTOSValid` is a guess. The spelling `Bool &valid = (Bool &)fTOSValid;
    (Bool &)fTOSValid = true;` reproduces retail's temp-then-direct-store (0x6057b5); what the developers wrote is unknown.
  - `getCC()` has no backing member in 1999; how retail callers get the camera centre is open (look at itrinstance / grdRender).
  - `testVisibility(Box3F, float)`: the orthographic branch is only `return ClipAllVis;` (0x604afa). Tribes keeps an unreachable
    viewport/near/far test after that return.
  - Retail order, for the split map: ts_BoundingBox ends at 0x6044d4 (its `render` is 0x604114), ts_camera is 0x6044d4..0x605ea8,
    ts_CelAnimMesh starts at 0x605ea8. `tables/split_map.csv` (generated) still labels 0x603398..0x605144 "TS::BoundingBox".
  - Lesson: `functions.csv` had merged 6 of the camera functions into neighbours (`transformProject2Inverse(TransformedVertex*)`
    0x604694 after a float constant, `castRay` = one `ret` at 0x605a8c, ...). They were all there; see HANDOFF_MATCHING §8 trap 15.
- **Fourth session, continued: `ts_PointArray` and `itrinstance` swap in** (55 files, `check_state --full` passes; `swap_coverage.py`:
  300,050 B = 10.81% of game code, 22,904 B = 5.47% of game data; all 26 `.reloc` pages fully inside recon files in retail order).
  - `ts_PointArray` (18/18, `_TEXT` 0x60e1d4, no `_DATA`): no `gPointArrayHack` / `gPointArrayHackCoords` (globals and the four uses
    in `drawPoly`, retail 0x60eec8). Tribes added them for Terrain2, which Starsiege does not have.
  - `itrinstance` (46/46, `_TEXT` 0x5f64f0, `_DATA` 0x6ffff8): no source change; it needed the 1999 Camera and a 1999 `ITRCollision`
    without `hitSolidNode` (RTTI 156 B, Tribes 160: ctor 0x5fe430 puts `geometry` at +0x8c right after `stepHeight` +0x88;
    `collide(Box3F)` 0x5ff42a never sets such a flag). `recon/include/itrcollision.h`. `getTOW()` uses the same reference-local
    spelling as `getTOS()` (`ITRInstance::startRender` 0x5f6528).
- **Fourth session, continued: `ts_CelAnimMesh` swaps in** (24/24, `_TEXT` 0x605ea0, `_DATA` 0x700320). 1999 differences (retail evidence):
  - `faceVisibility` is inline: retail `render` (0x605ea8) has the face test in its loop; `validateFace` stays out of line (empty in
    release: 8 bytes at 0x605ea0, `push ebp/mov ebp,esp/pop ebp/ret 4`). First tried as inline too: the relink then shifted by -8 B.
  - `render`: no `fMaterial != -1` test; remembers the previous face's material and calls the material's +4 renderer (`render`) for a
    change or when `Material::noConstAlpha` (0x75db0c) is set, else the +8 renderer (new inline `Material::renderNext`, name a guess);
    calls `Material::finishRender()` (0x60b2e8) after the face loop. This settles which `Material` renderer pointer is which.
  - `setCommonScale` (0x608c4c): the `dynamic_cast` result is not kept (a bare cast expression matches; found with try_variants).
  - Correction to the third-session note: 0x605d44 / 0x605d78 / 0x605ddc are OrthographicCamera functions (ts_camera), not CelAnimMesh.
  - `_DATA` (16 B: two pointers + the header string `"%8d %s\n"`) occurs 291 times; 0x700320 is the hit whose second pointer
    (0x4649cc, CelAnimMesh's type descriptor) is also used by its code. `port_file.py` now does this choice itself (place_data).
- **Fourth session, continued: widened coverage to 150 TUs; 18 more files swap in unchanged** (74 files, `check_state --full` passes;
  `swap_coverage.py`: 360,884 B = 13.01% of game code, 33,692 B = 8.04% of game data). `compile_coverage.py 150` (now skips `.h`
  entries, which the ranking credits with inline code): 91 of 150 compile; `tu_report.py`: 1,868 of 2,054 functions exact. Tribes
  copies that are already byte-identical to 1999 (code and data whole): MissionPlugin, VCProtocol, base, esfPlugin, gfxRes, grdcollision,
  ircPlugin, movPlayPlugin, p_funcs, redbookPlugin, simConsoleEvent, simGuiBitmapBox, simGuiBitmapCtrl, simGuiPaletteCtrl, simNetObject,
  simShapePlugin, simTagDictionary, soundFXBuffer.
  - `getCC()` (open in the Camera notes): retail SimInteriorShape (0x679d79) copies `fTOC.last()` after `pushTransform` and inverts it
    inline, so the 1999 getter computed the camera centre on demand (likely `TMat3F temp = fTOC; temp.inverse(); return temp.p;`).
    Not yet in the header; verify with simInteriorShape / simInterior.
- **Fourth session, continued: three one-function fixes and two command-set changes** (retail evidence):
  - `simGuiActiveCtrl::onMouseUp` (0x5bcd40): after `root->mouseUnlock()` it calls `root->rootMouseMove(event)` (0x5b425c: locked
    control, else hit test and leave/enter), and `setUpdate()` comes after the `stateDepressed` block. Swaps in.
  - `GFXDDSurface::~GFXDDSurface` (0x6376c4): `isPrimary == true` (dec/jne), not a truth test. g_ddraw swaps in.
  - `simGuiArrayCtrl`: no `getScrollDimensions` (getSelectedCell ends 0x5bd1c2, scrollSelectionVisible starts 0x5bd1c4). Code exact but
    its `_DATA` is only the `".sae"` literal, which retail does not have for it (as simGuiTextWrap): parked.
  - `NetPlugin` (init 0x59afe0): no `timeDemo` command (ids 0-7 without it), and 1999 `Net::CSDelegate` has no `timeDemo` virtual
    (`simConnect` through slot +0x80, Tribes +0x84; `recon/include/netCSDelegate.h`). Swaps in.
  - `ShellOpenPlugin` (init 0x5995c0): no `Notepad` command (no string in retail). Exact, but parked: swapping it isolates the dead
    simWinConsolePlugin block, which ILINK32 then drops (HANDOFF_MATCHING §8 trap 17; `delink_retail.py` now detects dropped objects).
  - Tools: `port_file.py` place_data also counts the file's code references into each candidate and accepts the only hit between the
    neighbours; `work/mndiff.py` (scratch) aligned capstone mnemonics where funcdiff lost sync after a jump table.
- **Retail disc 2 examined (2026-11-18):** `data/cd_images/` holds both CD images (copied from the old Linux PC; sizes match). Disc 2 =
  `STARSIEGE2 - English.bin/.cue`: track 1 (MODE1/2352, 230 MB ISO via a 2352->2048 conversion) has 89 Smacker movies (`data/movies`:
  campaign briefings, unit clips, credits), 36 mission sound volumes (`data/sounds/*.vol`) and `autorun.exe` (Microsoft Visual C++, no
  engine code); tracks 2-13 are CD audio (music). Nothing in it bears on matching the exe. Disc 1 was already unpacked (`data/install1000`).
