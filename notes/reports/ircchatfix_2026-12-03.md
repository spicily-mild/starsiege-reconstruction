# ircchatfix 2026-12-03: dlgIRCChat onDialogPop (0x52bebc)

port_file.py: 13 of 14 functions EXACT, onDialogPop DIFF 78.3% (port_file.py); try_func.py -S 99.9%, strict 95.1% (try_func.py).
Only difference under -S: one extra `mov edi,eax` after the first InviteChannel string call (ours 1377 B, retail 1375 B)
plus register assignment of port/nick/channel locals (blockers.csv row, earlier run ircchat 2026-11-24: 24 declaration orders,
11 spellings, permuter 651 candidates). Register-choice only (C117 class). Not functional by the strict rule (an extra mov remains),
so left DIFF at the stop rule. No new part written, nothing swapped.

Lab proposals: none

```records
log
  session: ircchatfix 2026-12-03
  text: dlgIRCChat onDialogPop re-checked, register-only (extra mov edi,eax, -S 99.9%); no new variants, at stop rule
```
