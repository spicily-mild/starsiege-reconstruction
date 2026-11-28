# tc_dataorder 2026-11-28 (toolchain): p13 + p14 data order. NOT SOLVED; the ILINK32 crash is narrowed to one trigger. About 38 requests.

## Setup (reusable)
`work/tcdata/root` = private repo copy (symlinks; own tools/ copy, recon/{include,program/code} dirs of symlinks), SS_WORK=work/tcdata
(seeded from work/m4 caches: a run is 30 s). The beam9 variants (p14, p17, header) are copied into its recon dirs; copies of the variant
files: work/tcdata/variant_files. The committed tree is untouched. Quick relink loop: `cd work/tcdata/relink; ../../../tools/ilink32 @x.rsp`
(5 s; replace s229.obj = the p13 object). Test script: recon/notes/variants/tc_dataorder/tryd.py (needs .venv python for strip), p13_o3.obj.

## Findings
1. Layout in retail (measured): p17 data 0x6c7538-0x6c7568, p14 data 0x6c7568-0x6c7658, tables to 0x6c766c, then the ESBeam vtable
   (@ESBeam@3, 0x6c766c-0x6c7728). @$xt$6ESBeam is NOT in that block: its public is in _TEXT of a delinked piece (0x49414c). So the block
   is the vtable only. In the 1999 link the TU's communals follow the TU's whole _DATA; our split makes p13 (code first) its first definer.
2. p14.obj does not define @ESBeam@3 (it only references ESBeam ctor/dtor; it does define @$xt$6ESBeam and TaggedClass<ESBeam> things), so
   the trap-18 drop (give the block to p14, drop from p13) has no definer to fall back on. Making p14 emit the vtable needs a ctor/dtor body
   in p14 (code retail lacks) or a delinker transplant of the COMDEF (not written).
3. Pin `@ESBeam@3 6c766c` (p13 line without _DATA): placement passes, ILINK32 asserts (IMPORT.CPP 1565). Reproduced WITHOUT p14 (committed
   files, p13 line `4913a8` only + the pin), so p14 is not involved.
4. Isolated by relinking with edited s229.obj (p13): dropping @ESBeam@3 from the RAW p13 object links cleanly (no crash, 0 unresolved);
   dropping any other of the 11 communals the delinker drops is fine. The crash needs BOTH the O3 strip (strip_unreferenced_data: _DATA
   SEGDEF length 0, the 16 B ".dtb.dtf.sae" literal removed) AND the vtable drop (drop_communals): vtable only + strip = crash;
   all other data communals dropped + strip, vtable kept = no crash; vtable + all data communals dropped = crash. Not the fixups (removing
   every fixup that targets the vtable external still crashes), not GRPDEF (removing _DATA from it still crashes). Restoring the _DATA
   SEGDEF length to 0x10 with no LEDATA (T5) removes the crash, but that puts 16 zero bytes into the layout.
   So the trigger is: an object with a zero-length _DATA whose largest data communal (the vtable's virtual segment, 192 B with fixups
   to the object's own code) is turned into an external. Cause inside ILINK32 unknown.
## Ways forward (not done)
- (A) Delinker rule "transplant": move the vtable COMDEF (+ its LEDATA/FIXUPP) from p13.obj into p14.obj (p14 has data, no zero _DATA),
  drop it from p13 (the existing drop then never sees the strip case). Needs an add-communal function beside omf_communal.drop_communals
  (new externals for the vtable's fixup targets in p14: ESBeam methods in other parts, SimObject etc.). Est. 15-20 requests.
- (B) Avoid the strip+drop combination: for a swap whose O3 strip applies AND which drops a communal that has data, keep the
  _DATA SEGDEF at length 0x10 but compensate the layout by starting that part's data 16 B lower -- not possible here (p17 data ends at
  the same address as the vtable's predecessors), so (B) does not fit this case.
- (C) A smaller probe worth 3-4 requests first: give the stripped object a 4-byte-aligned zero-length _DATA via a different SEGDEF form
  (e.g. attribute/alignment byte, or move the vtable drop to produce an uninitialised-but-zero-length COMDEF as the placeholder instead of
  length 0 with type 0x61/0x62) and rerun the loop above: the trigger is narrow, so the ILINK32 assert may have a one-byte cure.
- (D) Whole TU in one object (the lead's idea) remains the sure route for p13+p14 but costs the file split.
Rows/quirks for docs: BORLAND_QUIRKS L2 gains "vtable communals follow the TU's whole _DATA (retail 0x6c766c after p14's data), so a part
whose code comes first but whose data comes last cannot carry them unless another part defines the vtable"; no tool change made, gate untouched.

## Round 2 (lead's go): SOLVED by a one-line cure (probe C), no transplant needed. About 17 more requests (about 55 in all)
Gate in the private root (`work/tcdata/root`, SS_WORK=work/tcdata): `tools/check_state --full` = ALL CHECKS PASSED, 882 files;
BYTES matching 1,681,840 of 2,774,280 = **60.623%** (was 60.616%; `ssdiff status --from-relink work/tcdata/all.log` run against a COPY of tables/,
the shared table untouched). M4+ verdict 54,535 differing bytes, 0 outside .reloc, same relocation set.

Cause and cure (measured with the 5 s relink loop): the crash is the zero-SIZE placeholder that `drop_communals` leaves for the dropped
vtable COMDEF, in an object whose _DATA is empty (O3 strip). A placeholder size of 1, 4 or the real size (0xbc) links; 0 asserts.
(Other things tried and rejected: USE16 attribute on the empty _DATA = "Unsupported 16-bit segment"; byte alignment / BSS class still crash;
removing the _DATA SEGDEF still crashes; a separate vt.obj carrying the vtable still crashes, so the transplant (A) would not have helped.)
The 1-byte placeholder is a COMDEF without data, so it adds no bytes to the exe (gate above).

### Exact changes to apply
1. `scripts/omf_communal.py`: apply `recon/notes/variants/tc_dataorder/omf_communal.diff` (new `_is_vtable(nm)`: name ends `@3`, not `@$xt$`;
   in `drop_communals` the placeholder size byte is `\x01` for a vtable, else as before). The docstring line is in the diff (`_is_vtable`).
   Gate: all 881 current swaps still pass (the run above had 882 with both beam lines; the rule only changes vtable drops).
2. `tools/communal_pins.txt`: add `@ESBeam@3 6c766c   # ESBeam vtable block 0x6c766c-0x6c7728, retail lays it after p14's data (tc_dataorder 2026-11-28)`.
3. `tools/swaps.txt`: change `recon/program/code/esBeamRenderImage_p13.cpp 4913a8 6c766c` to `recon/program/code/esBeamRenderImage_p13.cpp 4913a8`
   and add `recon/program/code/esBeamRenderImage_p14.cpp 494040 6c7568 _BSS=720098`.
4. recon files taking the beam9 variant (copy from recon/notes/variants/beam9_p14/): `recon/program/code/esBeamRenderImage_p14.cpp`,
   `recon/program/code/esBeamRenderImage_p17.cpp`, `recon/include/esBeamRenderImage_p.h` (all three together).
5. Docs: BORLAND_QUIRKS L2 note: "vtable communals follow the TU's whole _DATA (retail 0x6c766c after p14's data); a part whose code comes first but whose
   data comes last drops them and a pin supplies them; a dropped vtable placeholder needs size >= 1 (ILINK32 IMPORT.CPP 1565 otherwise)".
Verified: `diff tools/communal_pins.txt work/tcdata/root/tools/communal_pins.txt` differs only by the `@ESBeam@3 6c766c` line.
