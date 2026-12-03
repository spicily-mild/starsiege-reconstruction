# 154th pass C: lead rows of the 152nd requests triage (lead_c; nothing committed, nothing in recon/include touched)

Last check: ALL CHECKS PASSED, 1271 files, 67.507% (1872828 of 2774280), log work/lead_c_final.log.

## R13 vcc q1/q2/q3: tried one at a time, all three parked again
Each unpark failed check_state's M4+ placement check (prep only, no relink):
`SWAP FAILED vehCustController_p8c.obj: data at 0x6d9098 overlaps or precedes vehCustController_qN.obj (data ends 0x6d9170 / 0x6d9298 / 0x6d9304)`.
Cause: p8c (code 0x4f1004) owns the 84-B initialiser of `text` at 0x6d9098, a file-scope datum that Borland lays at the file's
data start, while q1 (0x4eed6c), q2 (0x4f0824) and q3 (0x4f0f54) come BEFORE p8c in code but their literals (0x6d9163 "Dlg::Status",
0x6d928a, 0x6d9302) come after 0x6d9098. Link order cannot put one object's data before another's whose code it follows.
Fix (not done; one try each later): move the `text` definition out of p8c into the earliest vcc part with code before 0x4eed6c that
can own data (p1 0x4eea24 or p2 0x4eebb8 have no _DATA today), or use the two-piece _DATA device (docs/DELINK.md: "Not covered:
a part whose WHOLE _DATA lies out of code order (vehCustController_p4b after p8c's ...)" is the same case). Park reasons are in
tools/swaps.txt lines 1257-1259 (154th).

## R47 staticShape_q2 0x457518 (101 B): not swapped, preflight fails
- q2 alone (457518 6ba164): FAIL, 11 of 176 B of _DATA differ at 0x6ba204: the object ends in `.sae\0%8d %s\n` (header literal, then
  the TaggedClass<StaticShape>::dump literal), retail has floats there; retail's "%8d %s\n" is at 0x6ba491 after "true" "false" (p3e).
- Merge p3e + p3c + q2 into one part 0x457074-0x45757d (test copy work/lead_c/code/staticShape_p3e.cpp, list work/lead_c/swaps.txt
  without the p3e/p3c lines): strict 7 of 7 functions exact (1289 B), but placement FAIL `cannot place _DATA from the fixups`: the
  code fixups imply THREE bases (0x6ba164 t, 0x6ba1d0, 0x6ba3d3 = literals "true" at object offset 179 -> 0x6ba486). The two-piece
  device handles two. Not applied. Next: a three-piece DATAHEAD (friction item, not built), or -Jgx-style external template
  instances so q2 emits no dump literal (untried, no evidence in BORLAND_QUIRKS).

## Docs rows
- R9: tables/function_names_recon.csv already had VehicleCollisionImage::setup 0x46d460 and setupCapsule 0x46d630 (and ctor/dtor/collide);
  0x46d630 already in tables/function_starts_extra.csv. `apply_recon_names.py` applied them (2894 of 2894; 105 rows of
  tables/function_names_retail.csv changed, all pending recon names). names_export_retail.csv not regenerated (names_export.py).
- R31: docs/BORLAND_QUIRKS.md C127 (helper of another part declared static -> raw call bytes differ; extern matches) and C128 (comma
  expression loads the Console global earlier), from recon/notes/reports/we_escs_2026-12-03.md.
- R51: tables/workarounds.csv W-067 (open): the five herc_qa stand-ins sub_471854, sub_475b18, sub_49ded4, sub_465e34, sub_489c3c with
  their guess confidences; resolution = R49 header declarations. PROGRESS_LOG wording left to the lead's session heading.
