# scripts/quirk_triggers.py (2026-12-06, round 2 of 2)

What it does: names the BORLAND_QUIRKS.md C-ids that a retail function's instructions (listing triggers) or a draft's strict diff (hunk triggers) point to; per hit the C-id, the retail address, a "try:" line and the first 160 characters of the row (read from the .md at run time).
Usage: `quirk_triggers.py 0xADDR [SIZE]`; `--diff OBJ SYMBOL 0xADDR`; `--rules`; `--gate`; `quirks_for(addr, size=None, obj=None, sym=None)` -> (cid, kind, retail_addr, try_line, row_text).
Rules: 25 (15 listing: C8 C13 C18 C31 C37 C38 C40 C41 C49 C51 C54 C63 C69 C70 C71; 10 hunk: C15 C25 C28 C137 C27 C9 C46 C50 C124 C40), all enabled.

## Gate
Truth: each listing rule's evidence function (resolved from names/addresses in the rows or the recon file the row cites; the list is in the file, RULES). Command: `SS_WORK=work/t190/quirk_triggers .venv/bin/python -I scripts/quirk_triggers.py --gate` (log: work/t190/quirk_triggers/gate_final.log).
- Recall listing: 15 of 15 fire on their evidence. Recall hunk: 3 of 3 testable (C15 PlayerAddEvent::pack 0x421928 with `manager; ps;`; C137 applyList 0x495794 without the block-local; C40 Tank::read 0x4369f0 with `if (v == 1)`; exact spellings give no hit; `work/t190/quirk_triggers/recall_hunk.py c15 c137 c40`). 7 not testable (C25 C28 C9 C27 C46 C50 C124: no losing spelling at hand); C9 and C28 fired on 0 of 20 drafts, so they are unverified.
- Precision listing: 20 swapped functions (tu_report EXACT, >= 200 B, 850 rows, every 42nd; all lie at 0x55b388-0x698c8c, i.e. library code): median 0 quirks, max 3, no rule above 3/20. Same on 20 exact game-code functions (function_names_recon, every 32nd): median 0, max 1.
- Precision hunk: 20 draft_diff rows of open_ranges_survey2 (every 5th; 3 rows skipped, no symbol/rows): median 1 quirk per draft, no rule above 6/20 (C25 6, C50 6, C27 2, rest <= 1). Round 1: C27 8/20 and C9 8/20 (at the limit): tightened in round 2.
- Rounds: 2 (round 1 fixed evidence addresses, `fld xword` spelling, C51/C70 shapes; round 2 tightened C27/C9/C15).

## Leaves out
116 of 140 C-ids have no rule; 0 rules disabled; one hit per rule per function; `--diff` prints the number of listing hits outside hunks it dropped. Hunk rules need funcdiff to compile and place the symbol (3 of 23 draft rows gave none). Listing rules look at retail rows only.

## Findings (our records)
- C51 row writes "mov ecx,1 / xor ecx,ecx / test ecx,ecx": retail has `xor R,R / jmp / mov R,1 / test R,R` (full-register test; C70 is the same with `test al,al`). Evidence: `scripts/retdis.py 0x46eed0 0x1dc` and the pattern in quirk_triggers C51.
- C40 names Tank::read: its retail code has a lone `dec al` (an empty switch), so the listing rule (a dec/sub + je chain) does NOT fire on 0x4369f0 (`quirk_triggers.py 0x4369f0` prints no C40); the hunk rule does fire under the losing spelling. The listing rule's evidence is Tank::onSimActionEvent 0x42ff44.
- C71 evidence 0x45afc8 is the communal inline `f`; the caller that fires is ActionCoordinator::mapActions 0x45a5e8.

## Friction
- No retail address in most C rows (C31, C63, C69, C13): evidence was found by running the rules over function_names_recon rows of the cited file.
- funcdiff's symbol argument needs the mangled form for constructors (`@Class@$bctr`); the gate derives it from the name.
- `pkill -f` / `pgrep -f` on a script name kills or matches the calling shell; use `ps | grep [s]cript`.
