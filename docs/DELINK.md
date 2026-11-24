# Delink / shim rebuild (plan §3): design and measured facts — 2026-11-16

**Status: stages 1, 2 and 3 (giant object) PASSED; stage 4 (per-TU objects, which also fixes the `.reloc` order) open.**

Goal of M2: turn the retail exe back into relinkable objects and relink them with ILINK32 into the same bytes (except the
timestamp, `TOOLCHAIN.md`), so a compiled TU can later replace its delinked original. **No delinker exists yet.** This
file records what was measured and the staged way to retire the risk.

## What the retail exe contains that the *linker* produces (a delinked object must not contain it)
- **Imports:** 11 DLLs, 310 imports (KERNEL32 96, USER32 124, GDI32 27, WSOCK32 25, WINMM 12, COMCTL32 11, ADVAPI32 8,
  OLE32 3, COMDLG32 2, SHELL32 1, DSOUND 1). Their code thunks (`jmp [IAT]`) are `IMPORT32.LIB` modules at 0x6b301c-0x6b3764 (305
  found; 301 map to an import name through the IAT, 4 do not; 5 imports have no thunk). The IAT and the import directory
  come from the library's IMPDEF records: reference the thunk symbols, do not embed them.
- **Exports (8):** `__GetExceptDLLinfo`, `__DebuggerHookData`, `___CPPdebugHook`, `@__lockDebuggerData$qv`,
  `@__unlockDebuggerData$qv` (RTL) and `_m_Point3F_len`, `_m_Point3F_lenf`, `_m_Point3F_normalizef` (0x64d6b0-0x64d6ff: game
  code, an object with `EXPDEF` records; the hand-written maths module the plan suspected). The export directory is built by
  the linker from those records.
- **TLS directory** (data dir 9, 0x18 bytes in `.rdata`) and the `.tls` section: from the startup object and RTL.
- **`.reloc`** (73,822 entries) is *output* of the linker: each absolute pointer in the image gets one. It is also the best
  input for the delinker: it says where every absolute address sits, so every such location can become a fixup.
- **`.rsrc`** (0x4400 bytes): from the resource file; keep the original `.res` (extract it from the exe).
- **Not in `.reloc`:** rel32 calls/jumps. A delinker must find those itself (disassembly; `calls.csv` has 48,975 call edges
  from `analyze_binary.py`) wherever the target lies in another object.

## Layout assumptions to verify
- Per object, `_DATA` = variables then string pool (checked, `SPLIT_MAP.md`); objects in link order.
- Startup `C0W32.OBJ` first, RTL `CW32MT.LIB` modules and `IMPORT32.LIB` thunks last (checked by byte match).
- Borland OMF: `-pr` register convention does not matter at link level; segments `_TEXT` (class CODE), `_DATA` (DATA),
  `_BSS` (BSS), `_INIT_`/`_EXIT_` (startup/exit tables); `GRPDEF DGROUP`.

## Staged plan (each step has a pass/fail)
1. **OMF writer faithful?** (PASSED 2026-11-16, see below) Parse a bcc32 object (`calibrate.parse_omf_bytes`), write it back with a new OMF writer
   (THEADR, COMENT, SEGDEF, GRPDEF, PUBDEF, EXTDEF, LEDATA, FIXUPP, MODEND), link both with ILINK32: outputs must be
   identical. (pass = writer correct for what ILINK32 needs)
2. **Delink a toolchain-built exe whose objects we have.** Link a small program ourselves, delink the result (bytes +
   `.reloc` + the thunk list) into one object, relink with only `IMPORT32.LIB` added: identical except the timestamp. Ground
   truth is known, so every mismatch is a delinker bug. (pass = round trip on a known exe)
3. **Same on retail with one object:** everything except import thunks, `.rsrc`, TLS: identical except the timestamp.
4. **Per-TU objects** from `split_map.csv` / `split_map_data.csv` (rel32 targets across objects become external symbols,
   `sub_ADDR`/`data_ADDR` names or master-table names); library ranges from the original `.lib`; link order from
   `link_order.txt`. Boundary errors in the split map show up here as mismatches, which is the best check of the map.
5. Swap one TU for a compiled reconstruction (M4).

## Stage 1 result (2026-11-16): the OMF writer works with ILINK32
`scripts/omf.py` reads and writes OMF; `python3 -I scripts/omf.py <obj>...` re-encodes every record of bcc32's objects from its
parsed fields. Over the 13 objects compiled for calibration plus a test object it reproduces **all** `THEADR`, `COMENT`, `MODEND`,
`EXTDEF`, `LNAMES`, `SEGDEF`, `GRPDEF`, `PUBDEF`, `LEDATA` and `FIXUPP` records byte for byte (about 2,400 records); `LIDATA` (6)
and `COMDEF` (630, common variables) are not handled and not needed for a delink. What bcc32 emits, and so what the delinker
should emit: 16-bit-offset record types (`0x98 0x90 0xA0`) with 32-bit fixups (`0x9D`), segments `_TEXT`/CODE, `_DATA`/DATA, `_BSS`/BSS,
`DGROUP`, attribute `0xA9` (dword aligned, public, use32); every fixup is explicit: segment-relative (M=1) or self-relative (M=0),
location type 9 (32-bit offset), frame method 5 (frame = target), target by segment index (T0) or external index (T2), **no
displacement in the fixup**: the addend lives in the data bytes.
`python3 -I scripts/omf_smoketest.py` writes two objects from scratch, links them with ILINK32 and checks the PE (13 checks, all pass):
- ILINK32 accepts both the 16-bit and the 32-bit record forms (`0x99 0x91 0xA1 0x9D`); a **128 KB code segment** written with the 32-bit
  forms links (the retail code segment is 2.8 MB), with data at an offset of 0x10000 correct;
- the entry point comes from the `MODEND` start address; an absolute pointer to `_DATA` gets the right address in the code and exactly
  one HIGHLOW `.reloc` entry (so `.reloc` is derived output, as assumed); section names and header fields are the retail ones.
Facts the delinker must respect:
- With no `_INIT_`/`_EXIT_` segments the first 8 bytes of `.data` are a copy of the first 8 relocated bytes of `.text` (linker
  behaviour, not our data). Retail's `.data` instead starts with the **startup tables**: 6-byte records (call type, priority,
  function address) from every object's `_INIT_`/`_EXIT_` segments, concatenated in link order. They end before the first file's
  data core (0x6b4818 in `split_map_data.csv`). A delinked TU needs its entries put back in its own `_INIT_`/`_EXIT_` segment:
  find them by the function address each entry points to.
- Unresolved `__setargv__` / `__turboFloat` messages are linker defaults; they disappear when `C0W32.OBJ` and `CW32MT.LIB` are given.

## Stage 2 setup (2026-11-16): a two-file test program with known ground truth
`sh scripts/delink_test/build.sh` builds `tmain.cpp` (WinMain, a global, a string, an RTL call, a Win32 import) and `tbody.cpp` (virtual
functions and vtable, a static constructor, a global, a string, a BSS buffer, `wsprintf`/`lstrlen` imports) with the project flags and links them
with ILINK32 into `work/delink2/t.exe` + `t.map`. We know both objects, so every delinker mistake is checkable (delink `tbody` out of
`t.exe`, relink with `tmain.obj`, `c0w32.obj` and the libs, compare with `t.exe`: identical except the timestamp).
**Linking correction:** ILINK32 must be driven by a **response file**, as `BORLAND.MAK` does. On the command line the object right after
`c0w32.obj+` is silently dropped ("Unresolved external WinMain"). (The header comparison in `TOOLCHAIN.md` was re-done with a proper
two-object link: same result, ILINK32 = retail section names/flags, TLINK32 = `CODE`/`DATA`/`.debug`.) The map file lists publics only
(`Publics by Name/Value`, segment:offset) and no per-module contributions, so module ranges come from the layout rules below.
**Layout rules measured on `t.exe`:**
- Objects are placed in link order, each segment contribution dword-aligned (attribute `0xA9`): `c0w32` code 0x401000-0x401108, then `tmain` code (85 B) at
  0x401108, `tbody` code (212 B) at 0x401160 (0x40115D rounded up); `_DATA`: `tmain` 11 B at 0x40c128, `tbody` 24 B at 0x40c134.
- Absolute pointers = `.reloc` entries (1,241 in this exe: 3 in `tmain`'s code, 11 in `tbody`'s). Relative calls are not in `.reloc`.
- The startup table at the start of `.data` holds 6-byte records `00 <priority> <function address>`; `tbody`'s static constructor is the
  first (`00 20 24 12 40 00`: priority 0x20, address 0x401224 inside `tbody`'s code).
- `_BSS` has no bytes in the file; a TU's BSS range follows from link order and the SEGDEF lengths (for retail, from references).
**C++ communal data (found 2026-11-16).** bcc32 does not put vtables and type information in `_DATA`. `tbody.obj` has four `COMDEF`
records (`@Shape@`, `@Sq@` = vtables, `@$xt$5Shape`, `@$xt$2Sq` = type descriptors, 20-76 bytes each) and `LEDATA` for pseudo-segment indices
0x4001-0x4004 that fill them. The linker merges communals across objects (one copy per program) and places them **inside the data area of
the object that first defines them, right after that object's `_DATA`**: in `t.exe`, `tbody`'s `_DATA` is 0x40c134-0x40c14c and the vtable slots (relocations pointing
into `tbody`'s code) are at 0x40c158-0x40c170. Consequence for the delinker: treat a TU's whole data area (`_DATA` + padding + the communals the
linker placed there) as one `_DATA` segment with fixups, and give the vtable/typeinfo symbols as PUBDEFs at their offsets in it; a class used by
several TUs then has one defining TU and the others reference it as externals. This matches the owned-data model of `split_map_data.csv` (a TU's
core = variables, vtables, strings). The retail exe's vtable addresses come from RTTI (`class_vtables.csv`), which identifies the defining TU.
**Delinker algorithm for one TU (to implement):** segment contributions (SEGDEF name/class/attribute from the split maps and link order) ->
LEDATA from the exe bytes; every `.reloc` entry inside a segment becomes a segment-relative fixup (target inside the same TU: own segment,
addend in the bytes) or an external reference (target in another object: its symbol name, addend in the bytes); relative calls/jumps whose
target is outside the TU (found by disassembly, capstone is in `.venv`) become self-relative external fixups with a zero addend; PUBDEFs for
the TU's symbols that others reference; startup-table entries pointing into the TU move into its own `_INIT_`/`_EXIT_` segment.

## Stage 2 result (2026-11-16): PASS: a TU delinked out of a linked exe relinks byte-identically
`.venv/bin/python scripts/delink_test/run_stage2.py` delinks `tbody` (code, data, BSS, startup entry) out of `work/delink2/t.exe` with
`scripts/delink.py`, relinks it with the real `tmain.obj`, `c0w32.obj` and the libraries, and compares with `t.exe`. **PASS: identical
except 77 bytes that ILINK32 leaves uninitialised, none outside that set.** `.text`, `.data`, `.tls`, `.rdata`, `.edata`, `.idata` (names,
order, hints), `.reloc` and every header field are identical. The mask (`PE.uninitialised_fields`, 130 bytes = 0.22% of the file) was derived
from a control: relinking the *original* objects in a fresh directory differs from the first link only inside it (15 bytes, 0 outside).
The uninitialised bytes are leaked linker memory (ASCII fragments such as "ilab", "requ"): the PE timestamp (4), the
PointerToRelocations/Linenumbers/Number fields of every section header (12 each), TimeDateStamp + ForwarderChain of every
import descriptor (8 each), and the pad byte after every odd-length import/DLL name. They depend on what the linker had read
before, so they cannot be reproduced from the objects; a last step may copy them from the target exe.
What `delink.py` does, and what the stage taught:
- Segments (`_TEXT`, `_DATA`, `_BSS`, `_INIT_`) are written with bcc32's names, attributes, group (`DGROUP`: `_BSS`, `_DATA`) and record forms;
  data bytes come from the exe; fixups follow the algorithm above. It needs capstone (`.venv/bin/python`).
- **Type descriptors (`__tpdsc__`) are in the code segment**, right after the TU's functions (t.map: `__tpdsc__[Sq]` at 0001:0234), not in
  data; vtables are in data after `_DATA` (`Sq` 0002:014C, `Shape` 0002:0160). So a TU's `.text` range ends with its type descriptors
  (data inside code: pass them as `nodis` so the disassembler skips them; retail: their addresses come from the RTTI `tpid` fields).
- **Fixup order matters:** the linker writes `.reloc` entries in the order it processes fixups (bcc32's order, not address order). The exe's
  own `.reloc` table keeps that order, so the delinker emits absolute fixups in table order (`PE.relocs_in`). Sorted by address, 3 `.reloc` bytes differed.
- The export directory stores the **output file name**: relink under the same name (`t.exe`), in its own directory, or `.edata` and
  some header fields shift.
- External index space: `COMDEF` names come before `EXTDEF` names; external reference order follows first use.
- The sanity check (every `.reloc` entry in code must sit on a decoded operand) found no stray entries for this TU.
Not exercised yet (stage 3, retail): the TU's symbol names for externals (here taken from the original object: retail needs the
library scans plus the name tables), import thunk order, BSS ranges (here from the SEGDEF length; retail: from references and link
order), large TUs (LEDATA chunking, 64 KB+ segments in the 32-bit record forms: stage 1 showed the linker accepts them), TUs with
exception tables or `_EXIT_` entries, several TUs at once (shared vtables defined by exactly one TU), the original startup-table order across TUs.

## Stage 3 reconnaissance on retail (2026-11-16, `.venv/bin/python scripts/retail_recon.py`)
Goal of stage 3: delink the retail exe's game part and relink everything with c0w32 + the BC5 libraries. The cheapest first form is **one giant
object** (all game code, data and BSS) instead of 1,600 TUs: it needs no split-map accuracy, only the boundaries between game and library parts.
Measured:
- **Startup table** = 316 records of 6 bytes at 0x6b4000-0x6b4768: two groups, as the objects' `_INIT_` (class INITDATA) then `_EXIT_` (class
  EXITDATA) segments are concatenated in link order, the library's entries at the end of each group: records 0-158 game INIT (priority 32, strictly
  increasing function addresses), 159-177 RTL INIT, 178-307 game EXIT (priority 34), 308-315 RTL EXIT. Checked: a priority-32 target stores constants
  into globals (static initializer), a priority-34 target is `mov eax,<obj>; mov edx,2; call <dtor>; ret` (static destructor). So the call type byte is 0
  for both and the group is the segment class. A delinked object needs one `_INIT_` segment (159 entries) and one `_EXIT_` segment (130), each
  synthesised from the table (record bytes + a fixup to the function), not a byte range.
- **`.data` layout:** startup table 0x6b4000-0x6b4768, then `c0ntw` data (115 B at 0x6b4770), then the game data (code references span 0x6b47e4-0x71d3fc, 23,318
  references), the RTL's data at the end (library `_DATA` segments found uniquely: 65, 10.4 KB, e.g. `TZSET.C`, `UTIME.C`, `XXV.CPP` near 0x71abfc-0x71d384; a
  44-byte `TREE.CPP` hit at 0x6c4a3c is probably a coincidence). RTL code refers into `.data` from 0x6b512c; the exact start of the RTL data block is still to be fixed.
- **BSS** (no bytes in the file; `.data` file-backed part ends at 0x71d400): game code refers to 0x71d400-0x845f58 (5,602 references), RTL code to 0x845f5c-0x849458 (215),
  the startup code to 0x849464 (1): so game BSS = [0x71d400, 0x845f5c), then RTL BSS, then c0w32's BSS last (as in the test exe, where `tbody` is first).
- **Imports:** 309 thunks at 0x6b301c-0x6b3764, all 309 named from the IAT (1 IAT slot has no thunk); game code reaches 321 distinct thunks (2,151 rel32 references).
- **Runtime library calls from game code:** 65 distinct rel32 targets in the RTL block (5,534 references), 50 of them inside a uniquely found module (so a public name
  is available), 15 not yet; 2 absolute references into RTL/startup; no rel32 into the startup code. 848,350 instructions in game code swept function by function.
Needs before a retail relink: names for the 15 RTL targets and for symbols the library modules need from game code (`WinMain` for c0w32: its call target), the
RTL data/BSS boundaries, data-in-code (type descriptors, switch tables) so the sweep does not invent calls, synthetic `_INIT_`/`_EXIT_` segments in `delink.py`,
the thunk order, and a decision on LEDATA chunking for a 2.8 MB segment (stage 1: the linker accepts the 32-bit record forms).

## Stage 3 result (2026-11-17): retail relinks from ONE delinked game object + the original libraries
`.venv/bin/python scripts/delink_retail.py` (about 1 minute; needs BC5 and the venv) writes `work/retail_relink/game.obj`, links it with
`c0w32.obj` and `import32.lib cw32mt.lib` plus a `.res` rebuilt from the exe (`scripts/rsrc_to_res.py`) under the name `xrBStarsiege.exe`,
and compares with retail. **VERDICT: file size equal (3,442,688 bytes); 0 bytes differ outside the documented uninitialised set (540 bytes,
0.016%) and the `.reloc` section; `.reloc` holds the identical 73,434 entries, only their order inside pages differs.** ILINK32 reports 0 messages
and 0 unresolved externals. `.text`, `.data`, `.tls`, `.rdata`, `.idata`, `.edata`, `.rsrc` and all header fields match.
The object (3.56 MB) holds only what the game objects contributed: `_TEXT` [0x401108, 0x6a6684), `_DATA` [0x6b47e4, 0x71abfc), `_BSS` [0x71d394, 0x845f5c)
(1.2 MB, no bytes), a synthesised `_INIT_` (159 records) and `_EXIT_` (130), 10 public symbols and 3 exports. c0w32, the 237 library modules and the import
thunks come from the original libraries. What had to be solved, in the order found (each one matters for the per-TU split):
1. **Library symbols** (`scripts/libsyms.py`): each BC5 library module is located in the exe by its bytes with relocation holes, uncovered `LEDATA` gaps
   (the linker leaves them uninitialised) and threaded fixup targets wildcarded; matches must lie in the library's own block (short segments also
   match by chance elsewhere, e.g. `STXALC.CPP` inside game code); ambiguous modules (identical code, different externals) are resolved by the
   external addresses of other modules, by free space, and by reference counts (`PUREERR.CPP`: 115 vtable slots point at it); regex matches must be
   *overlapping* (`finditer` hides matches inside zero runs). A module's externals give the addresses of the symbols it needs.
2. **The game overrides the heap:** `_malloc`, `_free`, `_calloc`, `_realloc`, `operator new[]`, `operator delete`, `operator delete[]` (0x4484b8-0x448664) and `WinMain` are
   game code that library modules refer to; they are public symbols of the object. Missing `_realloc` made the linker pull `REALLOC.C` (491 B), shifting everything.
3. **Imports are generated by the linker:** `IMPORT32.LIB` only holds import definitions (IMPDEF records); ILINK32 creates the `jmp [IAT]` thunks (310, 8-byte spaced in
   places) for every internal import name referenced. Each import is referenced by its internal name; thunk order and the whole import table come out identical.
4. **Communals** (vtables, type descriptors that library modules declare): the game's objects defined them first, so the object must define them as publics at the
   game's copy (`@$xt$8typeinfo` in code at 0x408038, vtable `@typeinfo@3` at 0x6b5120, found by data with the expected pointer values) or the linker allocates a second copy.
5. **Startup table:** INIT group then EXIT group; the linker adds 2 to the priority of exit entries (object holds 32, exe shows 34).
6. **BSS starts right after the last initialised-data contribution** (0x71d394), not at the file-backed end of `.data` (0x71d400, zero padding).
7. **Sweep:** capstone's `disasm` stops at an undecodable byte; resync by skipping a byte. Decoding data as code is harmless: only calls whose target is a known symbol get a fixup.
8. **The export directory stores the output file name**; the exe was linked as `xrBStarsiege.exe`.
**Uninitialised bytes** (mask, 540 bytes here): PE timestamp, section-header pointer fields, import descriptor timestamp/forwarder and name pad bytes, resource directory
timestamps (4 bytes x 39 directories), thunk padding (2 bytes in 8-byte thunks + the byte after the last), the 8 bytes between the startup tables and `c0ntw`'s data, and
`LEDATA`-gap bytes inside library modules (retail has junk where the library has zeros).
**`.reloc` order:** a single object cannot reproduce retail's order inside pages. The stage 3 hypothesis (the table lists fixups object by object, so runs inside a
page are objects and give file boundaries) was **disproved on 2026-11-17**: only 706 of 1,712 split-map cuts are consistent with it, and a control link of 5 known objects
(`work/reloc_ctl/`) splits each object into 2+ blocks per page (`STATUS.md`, `HANDOFF_MATCHING.md` §6). The rule is open; `.reloc` order is a weak signal only.
**`.reloc` order solved in practice (2026-11-17, `scripts/reloc_pages.py`, `scripts/reloc_sim.py`):** every page that lies fully inside swapped-in recon files has retail's order exactly (17 of 17); fully delinked pages mostly do not (77 of 669). ILINK32 is deterministic and rebuilds retail's order from the real compiler objects, so the order difference is a property of the delinked stand-ins and shrinks as files swap in (the integration relink already differs in 4,870 fewer `.reloc` bytes than the plain relink: 115,143 vs 120,013). Partial model of the rule, from the delinked objects (holds exactly on 397 of 656 fully known pages): within a page, entries are grouped by fixup target (external symbols first, then segment targets in ascending SEGDEF index), input order inside a group; the order of the external groups and the extra splits of a group (e.g. page 0x403000: segment 1 in two blocks, no OMF field differs, split points not evenly spaced) are not explained. Consequences: no `.reloc` rewrite is needed for files from source; the delinked remainder can get a documented post-link `.reloc` rewrite (the entry set is identical); and a fully covered page whose order differs flags a recon file whose fixup targets differ from the 1999 object.
Run test: the relinked exe reaches the main menu under Wine like retail (2026-11-17, `STATUS.md`). Not yet done: per-TU objects (stage 4), the original `.res` ordering/flags (the rebuilt `.rsrc` matches).

## Exported-communal rule and the "BSS -376" artefact (2026-11-23, simCameraOrbit_p7)
- **"BSS -376 at 0x71d394" was a triage artefact.** `scripts/relink_triage.py` and `scripts/anchor_shift.py` turned map offsets of section
  0003 into addresses with a fixed base 0x71d21c, 376 B below the real `.bss` start 0x71d394 (the map header). Every failing relink showed
  every BSS anchor "at -376"; passing relinks are not triaged, so it was never seen to be constant. Both now read the section starts from
  the map header; triage also follows `SS_WORK` for the relink folder as `tools/check_state` does (it read `work/retail_relink/` before).
  The joinDelegate blocker and the earlier InputConfig note quoting the same -376 should be re-triaged.
- **p7's real failure: two communal/naming causes, +52 B each.** (1) p7 (`findObject<SimContainer>`, 50 B) defines `~SimNetObject`
  without keeping or calling it; the delinked part after it exports that name (retail 0x407a2c), but ILINK32 lays out the swapped
  object's copy anyway (the map shows both publics) and code after 0x4078e0 moved +52. (2) p7 named the function
  `sub_407854(SimManager*, int, SimContainer*)`; 18 swapped objects reference retail 0x407854 as `@findObject$qqrp10SimManageruip12SimContainer`
  (Tribes `simTemplates.cpp`: `template SimContainer* findObject(SimManager*, SimObjectId, SimContainer*);`). With 0x407854 inside a swap
  nobody exports that name, so staticShape_p1e/p1g's own copy was laid out at 0x451adc (+52). Recon fix: the function is `findObject`.
- **Exported-communal rule (`delink_retail.py`, after the pins block):** drop from a swap each communal it is the first swap to define,
  neither keeps nor references, and whose name a delinked part LATER in link order exports outside every swapped range. 2 drops on the
  537-swap list, 3 with p7. `SS_NO_LOOSE=1` turns it off. Tried and rejected: every unkept, unreferenced communal other swaps name (3,607
  drops) and every exported name (3,982): ILINK32 crashes (`Assertion failed: lsegs [seg] at "IMPORT.CPP", line 1565`); without "later"
  (79 drops) tank_p3e's kept descriptor of `TaggedClass<Tank>` came out empty (-104 B; cause not known).

## Two-piece _DATA (2026-11-24, lane A: netCSDelegate_p2, optionsDelegate_p1/p2, staticShape_p3e)
A partial file's `_DATA` can open with a piece that retail keeps apart from the rest: Borland lays a file's initialised data (file
and function-local statics, `t` objects) first and its literal pool after, so a part cut out of the middle of a 1999 file owns a few
statics near the file's data start and literals deep in the pool, with other parts' statics or literals in between. ILINK32 lays one
object's `_DATA` out as one contribution, so such a part could not swap ("_DATA not a multiple of 4" or "externals resolve to no or
several").
Device (`delink_retail.py`, before the mid-dword device; `omf_communal.split_data_head`): when the object's own code fixups into
`_DATA` imply exactly TWO bases, the swaps line gives one (A, the implied base of the rest, as for any part), and every offset read
with the other base (B) lies below the first offset read with A, the piece [0, P) is cut out: its bytes are linked from retail (the
delinked neighbour) and the object refers to them through a new external `$dh$<part>` that the delinked part defines at B. P is the
first offset after the piece's last reference and fixup site from which the object's bytes equal retail's at A + P (on a dword when
one fits); when the rest opens with header literals (`.sae` ...) that retail lacks there, they are left out as in O3b. Refused
(SWAP FAILED, seconds in `--prep-only`) unless the piece equals retail at B outside its fixup sites and retail relocates exactly its
fixup dwords. `_DATA` becomes A + P (+ the header literals), and the mid-dword device then widens it when it starts or ends mid-dword.
The log line is `DATAHEAD:`.
Gate (2026-11-24): fired on none of the 618 swapped lines (the 619-line relink printed one `DATAHEAD`, netCSDelegate_p2's); with
netCSDelegate_p2 (piece 8 B at 0x713dd8, rest 0x714087), optionsDelegate_p1 (0x538474-0x5399a4; 44 B of tag arrays at 0x6e3d10,
rest 0x6e3d7c), optionsDelegate_p2 (0x539c88-0x53a068; 64 B at 0x6e3d3c, `.sae` left out, rest 0x6e464a) and staticShape_p3e
(0x457074-0x4570f0; ssVersion at 0x6ba1fc, `.sae` left out, rest 0x6ba486): 622 files, ALL CHECKS PASSED, +9,644 B. The pointer
array of optionsDelegate_p2's piece points into the part's own literals: the delinked piece's relocations resolve to them.
Not covered: a part whose WHOLE `_DATA` lies out of code order (vehCustController_p4b after p8c's, glidesfc 0x626600's after p11's):
one base only; the same cut with P = L would serve. Two parts whose literals share one dword cannot be two objects (simCameraOrbit
onAdd + onSimActionEvent around the swapped p2); merged with p2 into one part 0x404fd0-0x4053d4 the relink moved by +456 at 0x404dec
(cause not found, one try).

## O3b trailing cut and a vtable pin (2026-11-24, FearDynamicDataPlugin_p1/p2)
- **O3b trailing cut** (`omf_communal.strip_leading_literals`): an object's dword padding counts from its own start, so after the header
  literals are stripped the run can end past retail's. FearDynamicDataPlugin_p2: 724 B, 15 stripped, 709 left of which the last byte is the
  object's old padding; padded to 712 it ran onto 0x6e82e0 (the class's vtable block, a relocated dword) and the relink lost that pointer
  (relocation entries 73433 vs 73434). Rule: cut whole dwords off the end while they hold only the object's own padding (at most its last 3
  bytes, all zero, no public, no fixup) and retail's bytes there are not zero. Gate: relink of the other 644 lines unchanged; p2 708 B, ALL
  CHECKS PASSED (646 files).
- **A vtable that lies past a part's range:** retail keeps a file's vtable block (RTTI pointer, two zero dwords, the vtable) after ALL its
  literals, so when the part with the constructor (p1) ends before another part's literals, the delinker drops its `@Class@3` ("retail has
  it outside") and nobody exports it: `Unresolved external 'DynamicDataPlugin::'`. A communal pin of the block's start
  (`@DynamicDataPlugin@3 6e82e0` in `tools/communal_pins.txt`) makes the delinked data export it. This lifts the GuiFancyList-type blocker
  ("the vtables follow all literals") whenever the literals themselves can be cut.

## Open questions
- Do the library modules link in the same order when only their symbols are referenced (the linker pulls modules by
  unresolved externals)? If not, the libs must be given as explicit object lists.
- `ILINK32` is the *incremental* linker (`.ilc/.ild/.ilf/.ils` files; use a clean directory each time).
- Where exactly do `_INIT_`/`_EXIT_` entries and the TLS template come from in the image (they sit inside `.text`/`.data`).
