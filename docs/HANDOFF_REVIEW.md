# Review handoff (2026-11-17): re-evaluate the plan and check the work

You are a second model. Do not trust the claims below; reproduce them. Read `CLAUDE.md` and `docs/STATUS.md` first, then `docs/HANDOFF_MATCHING.md` (the plan and state before this session).
Everything here is uncommitted in the working tree (`git status`); nothing is pushed. Rules in `CLAUDE.md` apply (Tribes sources and `recon/` private, never run `work/bin/*.codeonly.exe`).

## 1. What this session did (stage 4, "per-file objects")
Goal was `HANDOFF_MATCHING.md` §6 step 1: read object boundaries out of retail's `.reloc` order. Four experiments, in order:

| # | experiment | claim | how to reproduce | confidence |
|---|---|---|---|---|
| A | `scripts/reloc_runs.py`: assume objects are processed in address order, so a cut c is allowed only if on every page no later entry lies below an earlier one | only 706 of 1,712 `split_map.csv` cuts pass (73 of 155 anchored ones), so the assumption is false | `.venv/bin/python scripts/reloc_runs.py` | high that the numbers are right; the assumption it tests is the one under question |
| B | control: 5 small objects of different sizes, linked 1-2-3-4-5 and 3-1-5-2-4 (`scripts/reloc_ctl/`) | `.reloc` order is not object-sequential: per page several ascending runs, an object's entries in 2+ blocks, library entries first, c0w32 in the middle | `sh scripts/reloc_ctl/build.sh`, then `runs.py` / `by_object.py` | **medium-low**: my object attribution in `by_object.py` uses a rough end-of-code estimate (`last start + n*0x28 + 0x30`), and I did not find the rule |
| C | `scripts/startup_anchors.py` -> `tables/startup_anchors.csv` | the 159 game INIT and 130 EXIT records are address-increasing, and the first BSS address each touches is monotone (0 inversions in 91 / 79) | script prints counts; the monotone check was an ad-hoc `python3 -I` snippet (not saved): redo it from the CSV | medium-high |
| D | `delink_retail.py --cut N` (+ `scripts/startup_refs.py`): giant object cut in two | relink OK for N = 20, 80, 140: 0 ilink32 messages, same size, same 73,434 relocations, 0 bytes different outside mask and `.reloc` (cut 80: 1 stray byte at VA 0x6b376b) | `.venv/bin/python scripts/delink_retail.py --cut 80 > log; grep -E 'VERDICT|RELOC-AGR' log` (about 55 s each) | high for "links"; see caveats |

Conclusions I drew (challenge them): (1) `.reloc` is a weak oracle for file boundaries and stage 4 should not rest on it; (2) link order = address order for code, data and BSS; (3) per-file delink mechanics work for arbitrary aligned cuts, but byte identity cannot validate a cut; (4) next = many-cuts run from split-map tiers, then M4 swap of `m_matf`.

## 2. Things I am unsure about / check these first
1. **Experiment B is under-analysed.** I never established ILINK32's real fixup ordering rule. Possibly `.reloc` is ordered per segment-contribution chunk, or sorted by something else. Better attribution (use real object ranges from OBJ segdefs, mark RTL by map symbols) could still reveal a usable rule. If a rule exists, `HANDOFF_MATCHING.md` §6 step 1 may still be viable. Do not assume my negative result is final.
2. **`tables/reloc_cuts.csv` is derived from the false assumption in A. Treat as invalid** (delete it or ignore it). `STATUS.md` says "provisional".
3. **Cut tests D use arbitrary cuts** (INIT stub start; data/BSS cut = lowest address that stub touches, rounded to 4). They are not true file boundaries, and no vtable/communal straddling was checked. So D proves mechanics only. Check: are any vtables, type descriptors, or communals cut in half in the three runs? (The giant object marks type descriptors `nodis`; the split does not re-derive them, `delink_retail.py` relies on `sweep` from `work/out1000/functions.csv`.)
4. **Anchor symbols `anc_<addr>`** become public names in the objects; cross-object references are `anc+addend`. Fine for bytes, but it means no real names; check that nothing in the link depends on a library module seeing a specific name defined in the *second* object.
5. **The `.reloc` agreement metric is position-wise byte equality** (22.13% giant, 20.98% cut 80, 20.20% cut 20, 22.23% cut 140). It is crude (a shift of one entry makes everything after it differ). Do not read the differences as signal.
6. **The 1-byte difference at 0x6b376b (cut 80)** I called "leaked byte after the thunk block" from reading one hexdump; the mask already covers 0x6b376a. Verify it also appears in a control relink of the original objects before adding it to the mask. Also the `--cut` run ends with 0 "outside .reloc" bytes only after the mask; recompute the mask yourself.
7. `delink_retail.py` was edited in place (the `--cut` path, a clipped `sweep`, the rsp built from the object list, the metric at the end). The no-`--cut` path should be unchanged: `tools/check_state --full` must still print `ALL CHECKS PASSED` (I ran only the delink script, not `check_state`).
8. `STATUS.md` was edited three times in one long paragraph; it is getting long. Shorten it.
9. I wrote a few temporary analysis scripts to `/tmp/x/`; the useful ones are copied to `scripts/reloc_ctl/`. `work/reloc_ctl/` and `work/retail_relink/` are git-ignored outputs.

## 3. Re-evaluating the plan (questions for you)
- Is **stage 4 (per-file objects) the right next step**? Alternative orders: (a) M4 proof swap with `m_matf` first (needs only one split-out object, 1,333 B, no relocations); (b) skip delinking, start `recon/` with Tribes-identical files and compare with `tools/ssdiff` against the giant object; (c) improve the naming/RTTI work first.
- Is the **definition of done** ("relink identical including `.reloc` order, from per-file objects") achievable? Experiment B suggests `.reloc` order may depend on linker internals that per-file objects with the right order reproduce *only if the boundaries are right*; if so the `.reloc` order is the final test of a boundary set, not a way to find one. Decide whether to keep it as a requirement.
- Is **"link order = address order"** safe to rely on? It rests on C; also the library modules are pulled on demand and placed after the game's objects.
- Boundary sources ranked by trust: anchored Tribes file ranges (155 + 22 exact), startup-table order, RTTI/vtable order, string-pool order in `_DATA`, `.reloc` (weak). Which of these have not been tried? `_DATA` string pools per object ("variables then string pool") and vtable-after-`_DATA` placement could mark data boundaries.
- Cost/benefit vs the owner's stated goal (get as close to the original source as possible, recover names): is more delink infrastructure worth it before any reconstruction exists (`recon/` is empty)?

## 4. Suggested review order
1. `git status`, `git diff --stat`; run `tools/check_state --full`.
2. Reproduce D for one cut (`--cut 20`), then re-derive the mask independently.
3. Rework B's attribution with real OBJ segment ranges; try to find the rule (e.g. is each page's order = order of LEDATA records across objects by segment index?). Look at `omf.py` for reading the OBJ fixups.
4. Re-run A with whatever rule results; compare with `split_map.csv` tiers.
5. Write findings to `docs/PROGRESS_LOG.md` and update `STATUS.md` (a few lines).

## 5. Files added or changed this session
Added: `scripts/reloc_runs.py`, `scripts/startup_anchors.py`, `scripts/startup_refs.py`, `scripts/reloc_ctl/` (sources, `build.sh`, `runs.py`, `by_object.py`), `tables/reloc_cuts.csv` (**invalid, see §2.2**), `tables/startup_anchors.csv`, this file.
Changed: `scripts/delink_retail.py` (`--cut`, metric), `docs/STATUS.md`. Already uncommitted before this session: `docs/HANDOFF_MATCHING.md`, `docs/PROGRESS_LOG.md`, `tools/check_state`, plus staged changes listed in the first `git status`.
